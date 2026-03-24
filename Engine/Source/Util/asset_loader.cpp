//
// Created by flode on 13/03/2023.
//

#include "asset_loader.h"

#include <iostream>


::mesh* load_model(const char* path)
{
	auto* importer = new Assimp::Importer();
	const aiScene* scene = importer->ReadFile(path, aiProcess_FlipUVs | aiProcess_JoinIdenticalVertices | aiProcess_CalcTangentSpace);
	if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode)
	{
		std::cout << "ERROR::ASSIMdP::" << importer->GetErrorString() << std::endl;
		return nullptr;
	}
	auto mesh = new ::mesh();
	process_node(scene->mRootNode, scene, mesh);
	return mesh;
}

void process_node(aiNode* node, const aiScene* scene, ::mesh* mesh)
{
	for (int i = 0; i < node->mNumMeshes; ++i)
	{
		aiMesh* aimesh = scene->mMeshes[node->mMeshes[i]];
		process_mesh(aimesh, scene, mesh);
	}

	for (int i = 0; i < node->mNumChildren; ++i)
	{
		process_node(node->mChildren[i], scene, mesh);
	}
}

//TODO: apparently assimp creates vertices for every face, may have a look into avoiding that
void process_mesh(aiMesh* aimesh, const aiScene* scene, ::mesh* mesh)
{
	auto* vertices = new std::vector<vertex>;
	vertex vertex{};

	for (int i = 0; i < aimesh->mNumVertices; ++i)
	{
		vertex = {};
		vertex.position.x = aimesh->mVertices[i].x;
		vertex.position.y = aimesh->mVertices[i].y;
		vertex.position.z = aimesh->mVertices[i].z;

		vertex.normal.x = aimesh->mNormals[i].x;
		vertex.normal.y = aimesh->mNormals[i].y;
		vertex.normal.z = aimesh->mNormals[i].z;
		
		vertex.tangent.x = aimesh->mTangents[i].x;
		vertex.tangent.y = aimesh->mTangents[i].y;
		vertex.tangent.z = aimesh->mTangents[i].z;
		
		vertex.bitangent.x = aimesh->mBitangents[i].x;
		vertex.bitangent.y = aimesh->mBitangents[i].y;
		vertex.bitangent.z = aimesh->mBitangents[i].z;

		vertex.tex_coords.x = aimesh->mTextureCoords[0][i].x;
		vertex.tex_coords.y = aimesh->mTextureCoords[0][i].y;

		vertices->push_back(vertex);
	}

	auto* indices = new std::vector<unsigned int>;
	for (unsigned int i = 0; i < aimesh->mNumFaces; i++)
	{
		aiFace face = aimesh->mFaces[i];
		for (unsigned int j = 0; j < face.mNumIndices; j++)
			indices->push_back(face.mIndices[j]);
	}

	auto* v = new vertex_array(vertices, indices);
	mesh->vertexArrays.push_back(v);
}
