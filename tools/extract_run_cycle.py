#!/usr/bin/env python3
"""Extrai o ciclo de corrida da KayKit (CC0) para as juntas do nosso personagem.

Uso (na raiz do repositório):
    python tools/extract_run_cycle.py           # gera data/kaykit/run_cycle.txt,
                                                # jump_air.txt, jump_land.txt,
                                                # dodge_left.txt, dodge_right.txt e death.txt
    python tools/extract_run_cycle.py --info    # mostra animações, ossos e orientação

Entrada: data/kaykit/character-animations/Rig_Medium_MovementBasic.glb
(KayKit Character Animations 1.1, Kay Lousberg, licença CC0; ver License.txt na
mesma pasta). São usadas a corrida (CLIP) e trechos do pulo (JUMP_*); de
Rig_Medium_MovementAdvanced.glb, o desvio para os lados (DODGE_*); de Rig_Medium_General.glb, a queda do game over
(DEATH_*).

O jogo NÃO usa animação esquelética: o personagem (data/procedural/player.obj)
é feito de partes rígidas articuladas (tronco, cabeça, braço, antebraço, coxa e
canela). Este script lê o glTF (JSON + buffer binário, só biblioteca padrão),
calcula a pose global de cada osso em N_FRAMES instantes do ciclo e converte
cada parte para uma rotação RELATIVA à parte-mãe, no referencial do nosso
modelo (+Y para cima, frente em +Z, esquerda do personagem em +X):

  - membros (braço, antebraço, coxa, canela): a rotação mínima que leva a
    direção de repouso da nossa parte (para baixo, -Y) à direção do osso na
    animação (da junta até a junta filha). Assim a pose de repouso do glTF
    (braços abertos em "T") não importa;
  - tronco e cabeça: a rotação do osso na animação em relação ao seu repouso
    (os dois ficam em pé no repouso, como no nosso modelo).

A rotação local de cada parte é R_local = R_global(mãe)^-1 * R_global(parte)
e é gravada como ângulos (x, y, z) em radianos com R = Rz(z) * Ry(y) * Rx(x),
o mesmo produto de Matrix_Rotate_Z/Y/X que DrawPlayer() (main.cpp) monta. Os
ângulos de cada canal são "desenrolados" (sem saltos de 2*pi) para a
interpolação linear do jogo funcionar. Também sai a variação de altura do
quadril (sobe e desce da passada), em metros do nosso modelo.

Saída (texto, uma linha por quadro, ciclo fechado: o quadro N_FRAMES seria o 0):
    run_cycle <N_FRAMES> <N_PARTES>
    <nomes das partes, na ordem>
    <dy_quadril> <x y z da parte 0> <x y z da parte 1> ...
"""

import json
import math
import os
import struct
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
GLB = os.path.join(ROOT, "data", "kaykit", "character-animations", "Rig_Medium_MovementBasic.glb")
OUT = os.path.join(ROOT, "data", "kaykit", "run_cycle.txt")

CLIP = "Running_A"
N_FRAMES = 32

# Pulo (mesmo arquivo GLB, mesmo esqueleto). Os clipes da KayKit são um pulo
# parado: Jump_Start (agacha 0-0.25 s e sai do chão), Jump_Idle (voo, as
# pernas descem devagar) e Jump_Land (estica as pernas, toca o chão em ~0.2 s
# e amortece). No jogo o pulo sai na hora da tecla (sem agachar antes), então:
#   - jump_air.txt: o voo inteiro, com o quadro k na fase u = k/(N-1) do voo
#     (u vem da velocidade vertical, veja JumpAirPhase em animation.h), feito
#     de trechos dos três clipes (clipe, t0, t1, fração de u);
#   - jump_land.txt: o amortecimento depois de tocar o chão (trecho de
#     Jump_Land), tocado pelo tempo desde o pouso.
JUMP_AIR_FILE = os.path.join(ROOT, "data", "kaykit", "jump_air.txt")
JUMP_AIR_FRAMES = 32
JUMP_AIR_SEGMENTS = [("Jump_Start", 0.25, 0.50, 0.30),  # impulso: estica e encolhe as pernas
                     ("Jump_Idle", 0.00, 0.55, 0.45),   # voo
                     ("Jump_Land", 0.00, 0.15, 0.25)]   # estica as pernas para o chão
JUMP_LAND_FILE = os.path.join(ROOT, "data", "kaykit", "jump_land.txt")
JUMP_LAND_FRAMES = 12
JUMP_LAND_SEGMENT = ("Jump_Land", 0.15, 0.45)

# Troca de faixa: Dodge_Left/Dodge_Right (Rig_Medium_MovementAdvanced.glb, mesmo
# esqueleto) são um salto de lado de 0.4 s que não volta à pose inicial: agacha,
# inclina para a frente e tomba para o lado do movimento (já completo em ~0.2 s).
# Sai o trecho DODGE_T0..DODGE_T1, de repouso até o desvio completo; o jogo o
# amostra pela intensidade da inclinação (0 = corrida, 1 = desvio completo).
# O deslocamento lateral do quadril no clipe não é usado (o x do jogador faz isso).
GLB_ADVANCED = os.path.join(ROOT, "data", "kaykit", "character-animations", "Rig_Medium_MovementAdvanced.glb")
DODGE_FRAMES = 9
DODGE_T0, DODGE_T1 = 0.0, 0.2
DODGE_FILES = [("Dodge_Left", os.path.join(ROOT, "data", "kaykit", "dodge_left.txt")),
               ("Dodge_Right", os.path.join(ROOT, "data", "kaykit", "dodge_right.txt"))]

# Game over: Death_A (Rig_Medium_General.glb, mesmo esqueleto), 0.8 s: o
# boneco é jogado para trás, cai de costas e fica deitado (parado depois de
# ~0.5 s). Sai o trecho 0..DEATH_T1 com o deslocamento do quadril (para baixo e
# para trás), que aqui É usado: o corpo inteiro cai.
GLB_GENERAL = os.path.join(ROOT, "data", "kaykit", "character-animations", "Rig_Medium_General.glb")
DEATH_CLIP = "Death_A"
DEATH_FILE = os.path.join(ROOT, "data", "kaykit", "death.txt")
DEATH_FRAMES = 16
DEATH_T1 = 0.6
PLAYER_HIP_Y = 0.75  # altura do quadril no nosso modelo (tools/gen_models.py)

# Partes do nosso personagem: (nome em player.obj, osso, osso filho que dá a
# direção do membro ou None para tronco/cabeça, parte-mãe).
PARTS = [
    ("torso", "chest", None, None),
    ("head", "head", None, "torso"),
    ("arm-left", "upperarm.l", "lowerarm.l", "torso"),
    ("arm-right", "upperarm.r", "lowerarm.r", "torso"),
    ("forearm-left", "lowerarm.l", "wrist.l", "arm-left"),
    ("forearm-right", "lowerarm.r", "wrist.r", "arm-right"),
    ("leg-left", "upperleg.l", "lowerleg.l", "torso"),
    ("leg-right", "upperleg.r", "lowerleg.r", "torso"),
    ("shin-left", "lowerleg.l", "foot.l", "leg-left"),
    ("shin-right", "lowerleg.r", "foot.r", "leg-right"),
]
REST_DIR = (0.0, -1.0, 0.0)  # direção de repouso dos membros no nosso modelo

# Ajustes de proporção: os bonecos da KayKit são largos e correm com os braços
# bem afastados do corpo (abdução de ~0.7-1.0 rad); o nosso tronco é estreito,
# então o braço é trazido para junto do corpo (ângulo z do braço reduzido de
# ARM_CLOSE rad, para dentro) e o antebraço desfaz um pouco da dobra para
# dentro (FOREARM_OPEN rad). Valores escolhidos testando os vértices de
# player.obj contra a superfície do tronco em todo o ciclo: braço e mão ficam
# rentes ao moletom (como na pose em pé) sem entrar nele. HIP_BOB_SCALE reduz o
# sobe e desce do quadril (a passada da KayKit é bem saltada).
ARM_CLOSE = 0.85
FOREARM_OPEN = 0.1
HIP_BOB_SCALE = 0.6
# Sinal "para fora" do ângulo z de cada lado (esquerda do personagem em +X).
OUTWARD = {"arm-left": 1.0, "arm-right": -1.0, "forearm-left": 1.0, "forearm-right": -1.0}


# ---------------------------------------------------------------------------
# Álgebra (quaternions (w, x, y, z) e matrizes 3x3 como listas de linhas)
# ---------------------------------------------------------------------------

def q_mul(a, b):
    aw, ax, ay, az = a
    bw, bx, by, bz = b
    return (aw * bw - ax * bx - ay * by - az * bz,
            aw * bx + ax * bw + ay * bz - az * by,
            aw * by - ax * bz + ay * bw + az * bx,
            aw * bz + ax * by - ay * bx + az * bw)


def q_conj(q):
    return (q[0], -q[1], -q[2], -q[3])


def q_norm(q):
    n = math.sqrt(sum(c * c for c in q))
    return tuple(c / n for c in q)


def q_rotate(q, v):
    p = q_mul(q_mul(q, (0.0, v[0], v[1], v[2])), q_conj(q))
    return (p[1], p[2], p[3])


def q_slerp(a, b, t):
    d = sum(a[i] * b[i] for i in range(4))
    if d < 0.0:
        b = tuple(-c for c in b)
        d = -d
    if d > 0.9995:
        return q_norm(tuple(a[i] + (b[i] - a[i]) * t for i in range(4)))
    th = math.acos(d)
    s = math.sin(th)
    wa, wb = math.sin((1 - t) * th) / s, math.sin(t * th) / s
    return tuple(wa * a[i] + wb * b[i] for i in range(4))


def q_from_to(u, v):
    """Rotação mínima que leva o vetor unitário u ao vetor unitário v."""
    d = u[0] * v[0] + u[1] * v[1] + u[2] * v[2]
    c = (u[1] * v[2] - u[2] * v[1], u[2] * v[0] - u[0] * v[2], u[0] * v[1] - u[1] * v[0])
    if d < -0.999999:
        # Oposto: meia-volta em torno de um eixo perpendicular qualquer.
        axis = (1.0, 0.0, 0.0) if abs(u[0]) < 0.9 else (0.0, 0.0, 1.0)
        c = (u[1] * axis[2] - u[2] * axis[1], u[2] * axis[0] - u[0] * axis[2], u[0] * axis[1] - u[1] * axis[0])
        return q_norm((0.0,) + c)
    return q_norm((1.0 + d,) + c)


def q_to_mat(q):
    w, x, y, z = q
    return [[1 - 2 * (y * y + z * z), 2 * (x * y - w * z), 2 * (x * z + w * y)],
            [2 * (x * y + w * z), 1 - 2 * (x * x + z * z), 2 * (y * z - w * x)],
            [2 * (x * z - w * y), 2 * (y * z + w * x), 1 - 2 * (x * x + y * y)]]


def mat_to_euler_zyx(m):
    """Ângulos (x, y, z) com m = Rz(z) * Ry(y) * Rx(x)."""
    sy = max(-1.0, min(1.0, -m[2][0]))
    y = math.asin(sy)
    if abs(sy) < 0.99999:
        x = math.atan2(m[2][1], m[2][2])
        z = math.atan2(m[1][0], m[0][0])
    else:  # trava de cardan: z = 0
        x = math.atan2(-m[1][2], m[1][1])
        z = 0.0
    return (x, y, z)


def v_norm(v):
    n = math.sqrt(sum(c * c for c in v))
    return tuple(c / n for c in v)


# ---------------------------------------------------------------------------
# glTF binário
# ---------------------------------------------------------------------------

def load_glb(path):
    data = open(path, "rb").read()
    magic, _version, length = struct.unpack_from("<III", data, 0)
    if magic != 0x46546C67:
        raise ValueError("não é um arquivo GLB: %s" % path)
    off, js, binary = 12, None, None
    while off < length:
        clen, ctype = struct.unpack_from("<II", data, off)
        chunk = data[off + 8:off + 8 + clen]
        if ctype == 0x4E4F534A:
            js = json.loads(chunk)
        elif ctype == 0x004E4942:
            binary = chunk
        off += 8 + clen
    return js, binary


COMPONENTS = {"SCALAR": 1, "VEC2": 2, "VEC3": 3, "VEC4": 4, "MAT4": 16}


def read_accessor(js, binary, index):
    """Lista de tuplas float (só componentType 5126 = float, sem sparse)."""
    acc = js["accessors"][index]
    if acc["componentType"] != 5126 or "sparse" in acc:
        raise ValueError("accessor %d sem suporte" % index)
    view = js["bufferViews"][acc["bufferView"]]
    n = COMPONENTS[acc["type"]]
    stride = view.get("byteStride", 4 * n)
    base = view.get("byteOffset", 0) + acc.get("byteOffset", 0)
    return [struct.unpack_from("<%df" % n, binary, base + i * stride) for i in range(acc["count"])]


class Rig:
    def __init__(self, js, binary):
        self.js, self.binary = js, binary
        self.nodes = js["nodes"]
        self.by_name = {n.get("name"): i for i, n in enumerate(self.nodes)}
        self.parent = {}
        for i, n in enumerate(self.nodes):
            for c in n.get("children", []):
                self.parent[c] = i

    def rest_trs(self):
        trs = []
        for n in self.nodes:
            t = tuple(n.get("translation", (0.0, 0.0, 0.0)))
            r = n.get("rotation", (0.0, 0.0, 0.0, 1.0))  # glTF guarda (x, y, z, w)
            q = (r[3], r[0], r[1], r[2])
            trs.append([t, q])
        return trs

    def clip(self, name):
        for a in self.js.get("animations", []):
            if a["name"] == name:
                return a
        raise KeyError("animação %r não encontrada" % name)

    def clip_duration(self, clip):
        return max(read_accessor(self.js, self.binary, s["input"])[-1][0] for s in clip["samplers"])

    def pose_at(self, clip, t):
        """TRS local de cada nó no instante t (interpolação linear/slerp)."""
        trs = self.rest_trs()
        for ch in clip["channels"]:
            path = ch["target"]["path"]
            if path not in ("translation", "rotation"):
                continue
            s = clip["samplers"][ch["sampler"]]
            times = [v[0] for v in read_accessor(self.js, self.binary, s["input"])]
            vals = read_accessor(self.js, self.binary, s["output"])
            k = 0
            while k + 1 < len(times) and times[k + 1] < t:
                k += 1
            k1 = min(k + 1, len(times) - 1)
            span = times[k1] - times[k]
            f = 0.0 if span <= 0.0 else min(1.0, max(0.0, (t - times[k]) / span))
            node = ch["target"]["node"]
            if path == "translation":
                a, b = vals[k], vals[k1]
                trs[node][0] = tuple(a[i] + (b[i] - a[i]) * f for i in range(3))
            else:
                a = (vals[k][3], vals[k][0], vals[k][1], vals[k][2])
                b = (vals[k1][3], vals[k1][0], vals[k1][1], vals[k1][2])
                trs[node][1] = q_slerp(a, b, f)
        return trs

    def globals(self, trs):
        """(posição global, rotação global) de cada nó (a escala é ignorada:
        o rig da KayKit não escala ossos)."""
        out = [None] * len(self.nodes)

        def solve(i):
            if out[i] is not None:
                return out[i]
            t, q = trs[i]
            if i in self.parent:
                pp, pq = solve(self.parent[i])
                rt = q_rotate(pq, t)
                out[i] = ((pp[0] + rt[0], pp[1] + rt[1], pp[2] + rt[2]), q_mul(pq, q))
            else:
                out[i] = (t, q)
            return out[i]

        for i in range(len(self.nodes)):
            solve(i)
        return out


# ---------------------------------------------------------------------------
# Conversão
# ---------------------------------------------------------------------------

def part_globals(rig, g_rest, g):
    """Rotação global (quaternion) de cada parte nossa num instante."""
    out = {}
    for name, bone, child, _parent in PARTS:
        b = rig.by_name[bone]
        if child is None:
            # Tronco/cabeça: rotação relativa ao repouso do próprio osso.
            out[name] = q_mul(g[b][1], q_conj(g_rest[b][1]))
        else:
            c = rig.by_name[child]
            d = v_norm(tuple(g[c][0][i] - g[b][0][i] for i in range(3)))
            out[name] = q_from_to(REST_DIR, d)
    return out


def unwrap(series):
    out = [series[0]]
    for a in series[1:]:
        while a - out[-1] > math.pi:
            a -= 2 * math.pi
        while a - out[-1] < -math.pi:
            a += 2 * math.pi
        out.append(a)
    return out


def info(rig):
    print("animações:", [(a["name"], round(rig.clip_duration(a), 3)) for a in rig.js["animations"]])
    g = rig.globals(rig.rest_trs())
    for bone in ("hips", "chest", "head", "upperarm.l", "lowerarm.l", "wrist.l", "upperleg.l",
                 "lowerleg.l", "foot.l", "toes.l", "upperleg.r"):
        p = g[rig.by_name[bone]][0]
        print("repouso %-11s (%.3f, %.3f, %.3f)" % (bone, p[0], p[1], p[2]))
    clip = rig.clip(CLIP)
    dur = rig.clip_duration(clip)
    for k in range(0, 8):
        t = dur * k / 8.0
        gk = rig.globals(rig.pose_at(clip, t))
        fl = gk[rig.by_name["foot.l"]][0]
        fr = gk[rig.by_name["foot.r"]][0]
        hp = gk[rig.by_name["hips"]][0]
        print("t=%.3f pé esq (%.2f %.2f %.2f) pé dir (%.2f %.2f %.2f) quadril y %.3f z %.3f" % (
            t, fl[0], fl[1], fl[2], fr[0], fr[1], fr[2], hp[1], hp[2]))


def pose_angles(rig, g_rest, clip, t):
    """Ângulos (x, y, z) de cada parte nossa no instante t do clipe."""
    g = rig.globals(rig.pose_at(clip, t))
    pg = part_globals(rig, g_rest, g)
    angles = []
    for name, _bone, _child, parent in PARTS:
        local = pg[name] if parent is None else q_mul(q_conj(pg[parent]), pg[name])
        x, y, z = mat_to_euler_zyx(q_to_mat(local))
        if name.startswith("arm-"):
            z -= OUTWARD[name] * ARM_CLOSE
        elif name.startswith("forearm-"):
            z += OUTWARD[name] * FOREARM_OPEN
        angles.append((x, y, z))
    return angles, g


def unwrap_rows(rows):
    """Desenrola cada canal de cada parte (sem saltos de 2*pi entre quadros)."""
    for p in range(len(PARTS)):
        for a in range(3):
            series = unwrap([rows[k][p][a] for k in range(len(rows))])
            for k in range(len(rows)):
                rows[k][p] = rows[k][p][:a] + (series[k],) + rows[k][p][a + 1:]


def write_table(path, header_comments, tag, hip, rows, hip_dz=None):
    """hip_dz (opcional): deslocamento do quadril para a frente por quadro;
    com ele o cabeçalho ganha "dz" e cada quadro começa com "dy dz"."""
    lines = ["# " + c for c in header_comments]
    lines += ["%s %d %d%s" % (tag, len(rows), len(PARTS), " dz" if hip_dz is not None else ""),
              " ".join(p[0] for p in PARTS)]
    for k in range(len(rows)):
        vals = ["%.5f" % hip[k]]
        if hip_dz is not None:
            vals.append("%.5f" % hip_dz[k])
        for x, y, z in rows[k]:
            vals += ["%.5f" % x, "%.5f" % y, "%.5f" % z]
        lines.append(" ".join(vals))
    with open(path, "w", newline="\n") as f:
        f.write("\n".join(lines) + "\n")
    print("%s: %d quadros, %d partes" % (os.path.relpath(path, ROOT), len(rows), len(PARTS)))


ADJUST_NOTE = "(bracos %.2f rad mais fechados, antebracos %.2f rad mais abertos)." % (ARM_CLOSE, FOREARM_OPEN)


def extract_run(rig, g_rest):
    clip = rig.clip(CLIP)
    dur = rig.clip_duration(clip)
    hips = rig.by_name["hips"]
    rig_hip_y = g_rest[hips][0][1]
    rows, hip_y = [], []
    for k in range(N_FRAMES):
        angles, g = pose_angles(rig, g_rest, clip, dur * k / N_FRAMES)
        rows.append(angles)
        hip_y.append(g[hips][0][1])
    unwrap_rows(rows)
    mean_y = sum(hip_y) / len(hip_y)
    scale = PLAYER_HIP_Y / rig_hip_y * HIP_BOB_SCALE
    write_table(OUT, [
        "Ciclo de corrida extraido de KayKit Character Animations 1.1 (Kay Lousberg, CC0),",
        "animacao %s de Rig_Medium_MovementBasic.glb, por tools/extract_run_cycle.py" % CLIP,
        "(bracos %.2f rad mais fechados, antebracos %.2f rad mais abertos, quadril x %.2f)." % (
            ARM_CLOSE, FOREARM_OPEN, HIP_BOB_SCALE),
        "Por quadro: dy do quadril (m) e, por parte, angulos x y z (rad), R = Rz*Ry*Rx,",
        "relativos a parte-mae. Duracao original do ciclo: %.4f s." % dur],
        "run_cycle", [(y - mean_y) * scale for y in hip_y], rows)


def extract_jump(rig, g_rest):
    # Voo: o quadro k fica na fase u = k/(N-1); cada trecho ocupa a sua fração de u.
    total = sum(seg[3] for seg in JUMP_AIR_SEGMENTS)
    rows = []
    for k in range(JUMP_AIR_FRAMES):
        u = total * k / (JUMP_AIR_FRAMES - 1)
        acc = 0.0
        for name, t0, t1, frac in JUMP_AIR_SEGMENTS:
            if u <= acc + frac + 1e-9 or name == JUMP_AIR_SEGMENTS[-1][0]:
                f = min(1.0, max(0.0, (u - acc) / frac))
                rows.append(pose_angles(rig, g_rest, rig.clip(name), t0 + (t1 - t0) * f)[0])
                break
            acc += frac
    unwrap_rows(rows)
    note = ["Pulo extraido de KayKit Character Animations 1.1 (Kay Lousberg, CC0),",
            "Rig_Medium_MovementBasic.glb, por tools/extract_run_cycle.py " + ADJUST_NOTE,
            "Por quadro: dy (sempre 0: no pulo o jogo prende o pe mais baixo no chao da",
            "caixa de colisao) e, por parte, angulos x y z (rad), R = Rz*Ry*Rx, relativos",
            "a parte-mae. Clipe NAO ciclico (o ultimo quadro e o fim)."]
    segs = ", ".join("%s %.2f-%.2f s" % (n, a, b) for n, a, b, _f in JUMP_AIR_SEGMENTS)
    write_table(JUMP_AIR_FILE, note + ["Voo (quadro k na fase u = k/(N-1)): " + segs + "."],
                "clip", [0.0] * len(rows), rows)

    name, t0, t1 = JUMP_LAND_SEGMENT
    clip = rig.clip(name)
    rows = [pose_angles(rig, g_rest, clip, t0 + (t1 - t0) * k / (JUMP_LAND_FRAMES - 1))[0]
            for k in range(JUMP_LAND_FRAMES)]
    unwrap_rows(rows)
    write_table(JUMP_LAND_FILE, note + ["Pouso: %s %.2f-%.2f s." % (name, t0, t1)],
                "clip", [0.0] * len(rows), rows)


def extract_dodge():
    js, binary = load_glb(GLB_ADVANCED)
    rig = Rig(js, binary)
    g_rest = rig.globals(rig.rest_trs())
    for name, path in DODGE_FILES:
        clip = rig.clip(name)
        rows = [pose_angles(rig, g_rest, clip, DODGE_T0 + (DODGE_T1 - DODGE_T0) * k / (DODGE_FRAMES - 1))[0]
                for k in range(DODGE_FRAMES)]
        unwrap_rows(rows)
        write_table(path, [
            "Troca de faixa extraida de KayKit Character Animations 1.1 (Kay Lousberg, CC0),",
            "%s %.2f-%.2f s de Rig_Medium_MovementAdvanced.glb, por tools/extract_run_cycle.py" % (
                name, DODGE_T0, DODGE_T1),
            ADJUST_NOTE,
            "Por quadro: dy (sempre 0: o jogo prende o pe mais baixo no chao) e, por parte,",
            "angulos x y z (rad), R = Rz*Ry*Rx, relativos a parte-mae. Clipe NAO ciclico:",
            "o quadro 0 e o repouso e o ultimo e o desvio completo."],
            "clip", [0.0] * len(rows), rows)


def extract_death():
    js, binary = load_glb(GLB_GENERAL)
    rig = Rig(js, binary)
    g_rest = rig.globals(rig.rest_trs())
    hips = rig.by_name["hips"]
    rest = g_rest[hips][0]
    scale = PLAYER_HIP_Y / rest[1]  # metros do rig -> metros do nosso modelo
    clip = rig.clip(DEATH_CLIP)
    rows, dy, dz = [], [], []
    for k in range(DEATH_FRAMES):
        angles, g = pose_angles(rig, g_rest, clip, DEATH_T1 * k / (DEATH_FRAMES - 1))
        rows.append(angles)
        dy.append((g[hips][0][1] - rest[1]) * scale)
        dz.append((g[hips][0][2] - rest[2]) * scale)
    unwrap_rows(rows)
    write_table(DEATH_FILE, [
        "Game over extraido de KayKit Character Animations 1.1 (Kay Lousberg, CC0),",
        "%s 0-%.2f s de Rig_Medium_General.glb, por tools/extract_run_cycle.py" % (DEATH_CLIP, DEATH_T1),
        ADJUST_NOTE,
        "Por quadro: dy e dz do quadril (m do nosso modelo, em relacao ao repouso; +z = frente)",
        "e, por parte, angulos x y z (rad), R = Rz*Ry*Rx, relativos a parte-mae.",
        "Clipe NAO ciclico: o ultimo quadro e o personagem deitado."],
        "clip", dy, rows, dz)


def main():
    js, binary = load_glb(GLB)
    rig = Rig(js, binary)
    if "--info" in sys.argv:
        info(rig)
        return
    g_rest = rig.globals(rig.rest_trs())
    extract_run(rig, g_rest)
    extract_jump(rig, g_rest)
    extract_dodge()
    extract_death()


if __name__ == "__main__":
    main()
