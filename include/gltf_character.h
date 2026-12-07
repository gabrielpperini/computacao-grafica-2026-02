#ifndef _GLTF_CHARACTER_H
#define _GLTF_CHARACTER_H

#include <string>
#include <vector>

#include <glm/vec3.hpp>

#include "skeleton.h"

// Leitor de glTF/GLB (cgltf) para o personagem com skinning e seus clipes de
// animação. Sem OpenGL: devolve vetores prontos para virar VBOs.

// Malha com pesos de pele. Todos os vetores por vértice têm o mesmo número de
// vértices: positions/normals 3 floats, uvs 2, joints 4 índices de `skeleton`,
// weights 4 pesos (somam 1). As posições estão no espaço do bind (a pele do
// glTF ignora a transformação do nó da malha).
struct SkinnedMeshData {
    std::vector<float> positions, normals, uvs;
    std::vector<unsigned char> joints;
    std::vector<float> weights;
    std::vector<unsigned int> indices;
    glm::vec3 bbox_min, bbox_max;
    Skeleton skeleton;
};

// Carrega todas as malhas com pele do arquivo num buffer só. O esqueleto vem
// da skin, reordenado com o pai antes do filho (os índices de JOINTS_0 são
// remapeados). Primitivas de material chamado "glass" são puladas. Devolve
// false com uma mensagem em *error se algo estiver errado (arquivo ausente,
// nó de malha ou de armadura com transformação, esqueleto inconsistente...).
bool LoadSkinnedCharacter(const std::string& path, SkinnedMeshData* out, std::string* error);

// Carrega os clipes de `names` (nessa ordem) do arquivo de animações. Cada
// canal é ligado à junta de mesmo nome em `s`; canais de nós fora do esqueleto
// e a translação da junta "root" são descartados. Falha (false + mensagem)
// se algum clipe pedido não existir.
bool LoadClips(const std::string& path, const Skeleton& s, const std::vector<std::string>& names,
               std::vector<AnimationClip>* out, std::string* error);

#endif // _GLTF_CHARACTER_H
