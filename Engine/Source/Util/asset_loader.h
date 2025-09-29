//
// Created by flode on 13/03/2023.
//

#ifndef ENGINE_ASSETLOADER_H
#define ENGINE_ASSETLOADER_H

#include "../Content/mesh.h"
#include "assimp/scene.h"
#include "assimp/Importer.hpp"
#include "assimp/postprocess.h"

mesh* load_model(const char* path);
void process_node(aiNode* node, const aiScene* scene, mesh* mesh);
void process_mesh(aiMesh* aimesh, const aiScene* scene, mesh* mesh);
#endif //ENGINE_ASSETLOADER_H
