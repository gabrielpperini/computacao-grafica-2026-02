#include "gltf_character.h"

#include <algorithm>
#include <cmath>
#include <cstring>

#include <glm/mat4x4.hpp>

#include "cgltf.h"

// Lê o glTF/GLB e carrega os buffers; devolve nullptr com mensagem se falhar.
static cgltf_data* ParseFile(const std::string& path, std::string* error)
{
    cgltf_options options;
    memset(&options, 0, sizeof(options));
    cgltf_data* data = NULL;
    if (cgltf_parse_file(&options, path.c_str(), &data) != cgltf_result_success) {
        if (error) *error = "nao foi possivel ler o glTF: " + path;
        return NULL;
    }
    if (cgltf_load_buffers(&options, data, path.c_str()) != cgltf_result_success ||
        cgltf_validate(data) != cgltf_result_success) {
        if (error) *error = "glTF invalido ou buffers ausentes: " + path;
        cgltf_free(data);
        return NULL;
    }
    return data;
}

static bool Fail(std::string* error, const std::string& msg)
{
    if (error) *error = msg;
    return false;
}

// Transformação local de um nó como TRS (padrões do glTF quando ausente).
static JointTRS NodeTRS(const cgltf_node* n)
{
    JointTRS j;
    j.t = glm::vec3(0.f);
    j.r.x = 0.f; j.r.y = 0.f; j.r.z = 0.f; j.r.w = 1.f;
    j.s = glm::vec3(1.f);
    if (n->has_translation) j.t = glm::vec3(n->translation[0], n->translation[1], n->translation[2]);
    if (n->has_rotation) { j.r.x = n->rotation[0]; j.r.y = n->rotation[1]; j.r.z = n->rotation[2]; j.r.w = n->rotation[3]; }
    if (n->has_scale) j.s = glm::vec3(n->scale[0], n->scale[1], n->scale[2]);
    return j;
}

static bool IsIdentityTRS(const JointTRS& j)
{
    const float e = 1e-5f;
    return std::fabs(j.t.x) < e && std::fabs(j.t.y) < e && std::fabs(j.t.z) < e &&
           std::fabs(j.r.x) < e && std::fabs(j.r.y) < e && std::fabs(j.r.z) < e && std::fabs(j.r.w - 1.f) < e &&
           std::fabs(j.s.x - 1.f) < e && std::fabs(j.s.y - 1.f) < e && std::fabs(j.s.z - 1.f) < e;
}

// Nós com matriz própria não são usados pelos assets; recusamos em vez de decompor.
static bool IsIdentityNode(const cgltf_node* n)
{
    return !n->has_matrix && IsIdentityTRS(NodeTRS(n));
}

// Índice (na lista da skin) do nó, ou -1.
static int SkinIndexOf(const cgltf_skin* skin, const cgltf_node* n)
{
    for (cgltf_size i = 0; i < skin->joints_count; ++i)
        if (skin->joints[i] == n) return (int)i;
    return -1;
}

// Constrói o esqueleto da skin: pai antes do filho, índices remapeados em
// *skin_to_joint (índice da skin -> índice do esqueleto).
static bool BuildSkeleton(const cgltf_skin* skin, Skeleton* sk, std::vector<int>* skin_to_joint, std::string* error)
{
    size_t n = skin->joints_count;
    if (n == 0 || n > 255) return Fail(error, "skin sem juntas ou com mais de 255 juntas");
    if (!skin->inverse_bind_matrices || skin->inverse_bind_matrices->count < n)
        return Fail(error, "skin sem inverse bind matrices");

    // Pai de cada junta (índice da skin, ou -1): o ancestral mais próximo que também é junta.
    // Nós intermediários que não são juntas (a armadura) precisam ser identidade.
    std::vector<int> par(n, -1);
    for (size_t i = 0; i < n; ++i) {
        const cgltf_node* a = skin->joints[i]->parent;
        while (a) {
            int k = SkinIndexOf(skin, a);
            if (k >= 0) { par[i] = k; break; }
            if (!IsIdentityNode(a)) return Fail(error, std::string("no da armadura com transformacao: ") + (a->name ? a->name : "?"));
            a = a->parent;
        }
    }

    skin_to_joint->assign(n, -1);
    sk->names.clear(); sk->parent.clear(); sk->rest.clear(); sk->inverse_bind.clear();
    // Emite em ordem topologica (pai antes do filho), mantendo a ordem da skin quando possível.
    size_t emitted = 0;
    while (emitted < n) {
        size_t before = emitted;
        for (size_t i = 0; i < n; ++i) {
            if ((*skin_to_joint)[i] >= 0) continue;
            if (par[i] >= 0 && (*skin_to_joint)[par[i]] < 0) continue;
            const cgltf_node* node = skin->joints[i];
            if (node->has_matrix) return Fail(error, "junta com matriz (sem TRS) nao suportada");
            (*skin_to_joint)[i] = (int)sk->names.size();
            sk->names.push_back(node->name ? node->name : "");
            sk->parent.push_back(par[i] < 0 ? -1 : (*skin_to_joint)[par[i]]);
            sk->rest.push_back(NodeTRS(node));
            float m[16];
            cgltf_accessor_read_float(skin->inverse_bind_matrices, i, m, 16);
            glm::mat4 ib;
            memcpy(&ib[0][0], m, sizeof(m));
            sk->inverse_bind.push_back(ib);
            ++emitted;
        }
        if (emitted == before) return Fail(error, "hierarquia de juntas com ciclo");
    }
    // Consistência (GlobalMatrices/SkinMatrices não checam tamanhos).
    if (sk->parent.size() != n || sk->rest.size() != n || sk->inverse_bind.size() != n)
        return Fail(error, "esqueleto inconsistente");
    for (size_t i = 0; i < n; ++i)
        if (sk->parent[i] >= (int)i) return Fail(error, "esqueleto com pai depois do filho");
    return true;
}

static const cgltf_accessor* FindAttribute(const cgltf_primitive& p, cgltf_attribute_type type)
{
    for (cgltf_size i = 0; i < p.attributes_count; ++i)
        if (p.attributes[i].type == type && p.attributes[i].index == 0) return p.attributes[i].data;
    return NULL;
}

bool LoadSkinnedCharacter(const std::string& path, SkinnedMeshData* out, std::string* error)
{
    cgltf_data* data = ParseFile(path, error);
    if (!data) return false;

    struct Guard { cgltf_data* d; ~Guard() { cgltf_free(d); } } guard = { data };

    if (data->skins_count != 1) return Fail(error, "esperava exatamente 1 skin em " + path);
    const cgltf_skin* skin = &data->skins[0];

    SkinnedMeshData m;
    std::vector<int> skin_to_joint;
    if (!BuildSkeleton(skin, &m.skeleton, &skin_to_joint, error)) return false;

    bool any = false;
    for (cgltf_size ni = 0; ni < data->nodes_count; ++ni) {
        const cgltf_node* node = &data->nodes[ni];
        if (!node->mesh) continue;
        if (node->skin != skin) return Fail(error, "malha sem a skin do personagem: " + std::string(node->name ? node->name : "?"));
        // A pele ignora o nó da malha: exigir identidade (dele ou de um ancestral) evita surpresas.
        for (const cgltf_node* a = node; a; a = a->parent)
            if (!IsIdentityNode(a))
                return Fail(error, "no de malha/ancestral com transformacao: " + std::string(a->name ? a->name : "?"));

        for (cgltf_size pi = 0; pi < node->mesh->primitives_count; ++pi) {
            const cgltf_primitive& prim = node->mesh->primitives[pi];
            if (prim.material && prim.material->name && std::string(prim.material->name) == "glass") continue;
            if (prim.type != cgltf_primitive_type_triangles) return Fail(error, "primitiva que nao e de triangulos");
            const cgltf_accessor* pos = FindAttribute(prim, cgltf_attribute_type_position);
            const cgltf_accessor* nor = FindAttribute(prim, cgltf_attribute_type_normal);
            const cgltf_accessor* uv  = FindAttribute(prim, cgltf_attribute_type_texcoord);
            const cgltf_accessor* jnt = FindAttribute(prim, cgltf_attribute_type_joints);
            const cgltf_accessor* wgt = FindAttribute(prim, cgltf_attribute_type_weights);
            if (!pos || !nor || !uv || !jnt || !wgt)
                return Fail(error, "primitiva sem POSITION/NORMAL/TEXCOORD_0/JOINTS_0/WEIGHTS_0");
            size_t count = pos->count;
            if (nor->count != count || uv->count != count || jnt->count != count || wgt->count != count)
                return Fail(error, "atributos com contagens diferentes");

            size_t base = m.positions.size() / 3;
            for (size_t v = 0; v < count; ++v) {
                float f[4];
                cgltf_uint u[4];
                cgltf_accessor_read_float(pos, v, f, 3);
                for (int k = 0; k < 3; ++k) m.positions.push_back(f[k]);
                cgltf_accessor_read_float(nor, v, f, 3);
                for (int k = 0; k < 3; ++k) m.normals.push_back(f[k]);
                cgltf_accessor_read_float(uv, v, f, 2);
                m.uvs.push_back(f[0]); m.uvs.push_back(f[1]);

                cgltf_accessor_read_uint(jnt, v, u, 4);
                float w[4];
                cgltf_accessor_read_float(wgt, v, w, 4);
                float sum = w[0] + w[1] + w[2] + w[3];
                for (int k = 0; k < 4; ++k) {
                    if (u[k] >= skin_to_joint.size()) return Fail(error, "JOINTS_0 fora da skin");
                    m.joints.push_back((unsigned char)skin_to_joint[u[k]]);
                }
                if (sum > 1e-6f) { for (int k = 0; k < 4; ++k) w[k] /= sum; }
                else { w[0] = 1.f; w[1] = w[2] = w[3] = 0.f; }
                for (int k = 0; k < 4; ++k) m.weights.push_back(w[k]);
            }

            size_t icount = prim.indices ? prim.indices->count : count;
            if (icount % 3 != 0) return Fail(error, "numero de indices nao e multiplo de 3");
            for (size_t i = 0; i < icount; ++i) {
                size_t idx = prim.indices ? cgltf_accessor_read_index(prim.indices, i) : i;
                if (idx >= count) return Fail(error, "indice fora do intervalo de vertices");
                m.indices.push_back((unsigned int)(base + idx));
            }
            any = true;
        }
    }
    if (!any || m.indices.empty()) return Fail(error, "nenhuma malha com pele em " + path);

    m.bbox_min = glm::vec3(m.positions[0], m.positions[1], m.positions[2]);
    m.bbox_max = m.bbox_min;
    for (size_t v = 1; v < m.positions.size() / 3; ++v) {
        for (int k = 0; k < 3; ++k) {
            m.bbox_min[k] = std::min(m.bbox_min[k], m.positions[3 * v + k]);
            m.bbox_max[k] = std::max(m.bbox_max[k], m.positions[3 * v + k]);
        }
    }
    *out = m;
    return true;
}

bool LoadClips(const std::string& path, const Skeleton& s, const std::vector<std::string>& names,
               std::vector<AnimationClip>* out, std::string* error)
{
    cgltf_data* data = ParseFile(path, error);
    if (!data) return false;
    struct Guard { cgltf_data* d; ~Guard() { cgltf_free(d); } } guard = { data };

    std::vector<AnimationClip> clips;
    for (size_t ci = 0; ci < names.size(); ++ci) {
        const cgltf_animation* anim = NULL;
        for (cgltf_size i = 0; i < data->animations_count; ++i)
            if (data->animations[i].name && names[ci] == data->animations[i].name) { anim = &data->animations[i]; break; }
        if (!anim) return Fail(error, "animacao \"" + names[ci] + "\" nao existe em " + path);

        AnimationClip clip;
        clip.name = names[ci];
        clip.duration = 0.f;
        for (cgltf_size k = 0; k < anim->channels_count; ++k) {
            const cgltf_animation_channel& ch = anim->channels[k];
            const cgltf_animation_sampler* smp = ch.sampler;
            if (!smp || !smp->input || !smp->output || smp->input->count == 0) continue;
            size_t n = smp->input->count;

            Channel c;
            if (ch.target_path == cgltf_animation_path_type_translation) c.path = Channel::TRANSLATION;
            else if (ch.target_path == cgltf_animation_path_type_rotation) c.path = Channel::ROTATION;
            else if (ch.target_path == cgltf_animation_path_type_scale) c.path = Channel::SCALE;
            else continue;

            c.times.resize(n);
            for (size_t i = 0; i < n; ++i) cgltf_accessor_read_float(smp->input, i, &c.times[i], 1);
            // A duração é a do clipe todo, mesmo que o canal seja descartado abaixo.
            clip.duration = std::max(clip.duration, c.times[n - 1]);

            if (!ch.target_node || !ch.target_node->name) continue;
            c.joint = s.Find(ch.target_node->name);
            if (c.joint < 0) continue;                                   // fora do esqueleto
            if (c.path == Channel::TRANSLATION && ch.target_node->name == std::string("root")) continue;

            // CUBICSPLINE guarda (tangente de entrada, valor, tangente de saída) por chave:
            // usamos só o valor (interpolação linear).
            bool cubic = smp->interpolation == cgltf_interpolation_type_cubic_spline;
            size_t comps = c.path == Channel::ROTATION ? 4 : 3;
            c.values.resize(n);
            for (size_t i = 0; i < n; ++i) {
                float f[4] = {0.f, 0.f, 0.f, 0.f};
                cgltf_accessor_read_float(smp->output, cubic ? 3 * i + 1 : i, f, comps);
                c.values[i] = glm::vec4(f[0], f[1], f[2], f[3]);
            }
            clip.channels.push_back(c);
        }
        clips.push_back(clip);
    }
    *out = clips;
    return true;
}
