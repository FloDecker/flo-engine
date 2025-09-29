//
// Created by flode on 13/03/2023.
//

#ifndef ENGINE_ASSETLOADER_H
#define ENGINE_ASSETLOADER_H

#include "../Content/mesh.h"
#include "assimp/scene.h"
#include "assimp/Importer.hpp"
#include "assimp/postprocess.h"

mesh* loadModel(const char* path);
void processNode(aiNode* node, const aiScene* scene, mesh* mesh);
void processMesh(aiMesh* aimesh, const aiScene* scene, mesh* mesh);
#endif //ENGINE_ASSETLOADER_H
