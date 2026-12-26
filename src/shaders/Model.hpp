#pragma once

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <stb_image.h>
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

#include "Mesh.hpp"
#include "../shader/Shader.hpp"

#include <filesystem>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

inline unsigned int UploadTextureData(unsigned char* data, int width, int height, int nrComponents)
{
    unsigned int textureID = 0;
    glGenTextures(1, &textureID);

    GLenum format = GL_RGB;
    if (nrComponents == 1)      format = GL_RED;
    else if (nrComponents == 3) format = GL_RGB;
    else if (nrComponents == 4) format = GL_RGBA;

    glBindTexture(GL_TEXTURE_2D, textureID);
    glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
    glGenerateMipmap(GL_TEXTURE_2D);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    return textureID;
}

inline unsigned int TextureFromFile(const std::filesystem::path& path, const std::filesystem::path& directory)
{
    std::filesystem::path fullPath = directory / path;
    int width = 0, height = 0, nrComponents = 0;
    unsigned char* data = stbi_load(fullPath.string().c_str(), &width, &height, &nrComponents, 0);

    if (!data) {
        std::cerr << "Texture failed to load at path: " << fullPath << '\n';
        return 0;
    }

    unsigned int textureID = UploadTextureData(data, width, height, nrComponents);
    stbi_image_free(data);
    return textureID;
}

inline unsigned int TextureFromEmbedded(const aiTexture* aiTex)
{
    int width = 0, height = 0, nrComponents = 0;
    unsigned char* data = nullptr;

    if (aiTex->mHeight == 0) {
        // Compressed image (PNG/JPG) embedded inside .glb / .fbx
        data = stbi_load_from_memory(
            reinterpret_cast<unsigned char*>(aiTex->pcData),
            aiTex->mWidth, &width, &height, &nrComponents, 0
        );
    } else {
        // Uncompressed raw RGBA data
        return UploadTextureData(reinterpret_cast<unsigned char*>(aiTex->pcData), aiTex->mWidth, aiTex->mHeight, 4);
    }

    if (!data) {
        std::cerr << "Failed to decode embedded texture.\n";
        return 0;
    }

    unsigned int textureID = UploadTextureData(data, width, height, nrComponents);
    stbi_image_free(data);
    return textureID;
}

class Model
{
public:
    std::unordered_map<std::string, Texture> textures_loaded;
    std::vector<Mesh> meshes;
    std::filesystem::path directory;

    explicit Model(const std::filesystem::path& path)
    {
        loadModel(path);
    }

    void Draw(const Shader& shader) const
    {
        for (const auto& mesh : meshes)
            mesh.Draw(shader);
    }

private:
    void loadModel(const std::filesystem::path& path)
    {
        Assimp::Importer importer;
        const aiScene* scene = importer.ReadFile(
            path.string(),
            aiProcess_Triangulate | aiProcess_GenSmoothNormals | aiProcess_FlipUVs | aiProcess_CalcTangentSpace
        );

        if (!scene || (scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE) || !scene->mRootNode)
        {
            std::cerr << "ERROR::ASSIMP:: " << importer.GetErrorString() << '\n';
            return;
        }

        directory = path.parent_path();
        processNode(scene->mRootNode, scene);
    }

    void processNode(aiNode* node, const aiScene* scene)
    {
        for (unsigned int i = 0; i < node->mNumMeshes; ++i)
        {
            aiMesh* mesh = scene->mMeshes[node->mMeshes[i]];
            meshes.emplace_back(processMesh(mesh, scene));
        }

        for (unsigned int i = 0; i < node->mNumChildren; ++i)
        {
            processNode(node->mChildren[i], scene);
        }
    }

    Mesh processMesh(aiMesh* mesh, const aiScene* scene)
    {
        std::vector<Vertex> vertices;
        std::vector<unsigned int> indices;
        std::vector<Texture> textures;

        vertices.reserve(mesh->mNumVertices);

        for (unsigned int i = 0; i < mesh->mNumVertices; ++i)
        {
            Vertex vertex{};
            vertex.Position = { mesh->mVertices[i].x, mesh->mVertices[i].y, mesh->mVertices[i].z };

            if (mesh->HasNormals())
                vertex.Normal = { mesh->mNormals[i].x, mesh->mNormals[i].y, mesh->mNormals[i].z };

            if (mesh->mTextureCoords[0])
            {
                vertex.TexCoords = { mesh->mTextureCoords[0][i].x, mesh->mTextureCoords[0][i].y };
                vertex.Tangent   = { mesh->mTangents[i].x, mesh->mTangents[i].y, mesh->mTangents[i].z };
                vertex.Bitangent = { mesh->mBitangents[i].x, mesh->mBitangents[i].y, mesh->mBitangents[i].z };
            }

            vertices.push_back(vertex);
        }

        for (unsigned int i = 0; i < mesh->mNumFaces; ++i)
        {
            const aiFace& face = mesh->mFaces[i];
            for (unsigned int j = 0; j < face.mNumIndices; ++j)
                indices.push_back(face.mIndices[j]);
        }

        aiMaterial* material = scene->mMaterials[mesh->mMaterialIndex];

        auto appendTextures = [&](aiTextureType type, const std::string& typeName) {
            auto maps = loadMaterialTextures(scene, material, type, typeName);
            textures.insert(textures.end(), maps.begin(), maps.end());
        };

        // 1. Diffuse / Base Color (supports both .obj/.fbx and .glb)
        appendTextures(aiTextureType_DIFFUSE,    "texture_diffuse");
        if (textures.empty())
            appendTextures(aiTextureType_BASE_COLOR, "texture_diffuse");

        // 2. Specular
        appendTextures(aiTextureType_SPECULAR,   "texture_specular");

        // 3. Normal maps (OBJ uses HEIGHT, GLB/FBX uses NORMALS)
        appendTextures(aiTextureType_HEIGHT,     "texture_normal");
        appendTextures(aiTextureType_NORMALS,    "texture_normal");

        // 4. Height / AO
        appendTextures(aiTextureType_AMBIENT,    "texture_height");

        return Mesh(std::move(vertices), std::move(indices), std::move(textures));
    }

    std::vector<Texture> loadMaterialTextures(const aiScene* scene, aiMaterial* mat, aiTextureType type, const std::string& typeName)
    {
        std::vector<Texture> textures;
        for (unsigned int i = 0; i < mat->GetTextureCount(type); ++i)
        {
            aiString str;
            mat->GetTexture(type, i, &str);
            std::string pathStr = str.C_Str();

            if (auto it = textures_loaded.find(pathStr); it != textures_loaded.end())
            {
                textures.push_back(it->second);
            }
            else
            {
                unsigned int texID = 0;
                if (const aiTexture* embedded = scene->GetEmbeddedTexture(str.C_Str()); embedded != nullptr) {
                    texID = TextureFromEmbedded(embedded);
                } else {
                    texID = TextureFromFile(pathStr, directory);
                }

                Texture texture{ texID, typeName, pathStr };
                textures.push_back(texture);
                textures_loaded.emplace(std::move(pathStr), texture);
            }
        }
        return textures;
    }
};
