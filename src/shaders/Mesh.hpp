#pragma once

#include <glad/glad.h>
#include <glm/glm.hpp>
#include "../shader/Shader.hpp"

#include <array>
#include <cstddef>
#include <string>
#include <utility>
#include <vector>

constexpr int MAX_BONE_INFLUENCE = 4;

struct Vertex {
    glm::vec3 Position{};
    glm::vec3 Normal{};
    glm::vec2 TexCoords{};
    glm::vec3 Tangent{};
    glm::vec3 Bitangent{};
    std::array<int, MAX_BONE_INFLUENCE> m_BoneIDs{-1, -1, -1, -1};
    std::array<float, MAX_BONE_INFLUENCE> m_Weights{0.0f, 0.0f, 0.0f, 0.0f};
};

struct Texture {
    unsigned int id = 0;
    std::string type;
    std::string path;
};

class Mesh {
public:
    std::vector<Vertex>       vertices;
    std::vector<unsigned int> indices;
    std::vector<Texture>      textures;
    unsigned int VAO = 0;

    Mesh(std::vector<Vertex> vertices, std::vector<unsigned int> indices, std::vector<Texture> textures)
        : vertices(std::move(vertices)), indices(std::move(indices)), textures(std::move(textures))
    {
        setupMesh();
    }

    ~Mesh() { cleanup(); }

    // Prevent accidental copying of GPU buffer handles
    Mesh(const Mesh&) = delete;
    Mesh& operator=(const Mesh&) = delete;

    // Move semantics for fast std::vector storage
    Mesh(Mesh&& other) noexcept
        : vertices(std::move(other.vertices)),
          indices(std::move(other.indices)),
          textures(std::move(other.textures)),
          VAO(std::exchange(other.VAO, 0)),
          VBO(std::exchange(other.VBO, 0)),
          EBO(std::exchange(other.EBO, 0)) {}

    Mesh& operator=(Mesh&& other) noexcept {
        if (this != &other) {
            cleanup();
            vertices = std::move(other.vertices);
            indices  = std::move(other.indices);
            textures = std::move(other.textures);
            VAO = std::exchange(other.VAO, 0);
            VBO = std::exchange(other.VBO, 0);
            EBO = std::exchange(other.EBO, 0);
        }
        return *this;
    }

    void Draw(const Shader& shader) const
    {
        unsigned int diffuseNr  = 1;
        unsigned int specularNr = 1;
        unsigned int normalNr   = 1;
        unsigned int heightNr   = 1;

        for (unsigned int i = 0; i < textures.size(); ++i)
        {
            const std::string& name = textures[i].type;
            std::string number;

            if (name == "texture_diffuse")       number = std::to_string(diffuseNr++);
            else if (name == "texture_specular") number = std::to_string(specularNr++);
            else if (name == "texture_normal")   number = std::to_string(normalNr++);
            else if (name == "texture_height")   number = std::to_string(heightNr++);

            shader.setInt(name + number, static_cast<int>(i));
            glBindTextureUnit(i, textures[i].id); // OpenGL 4.5+ DSA (no glActiveTexture needed)
        }

        glBindVertexArray(VAO);
        glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(indices.size()), GL_UNSIGNED_INT, nullptr);
        glBindVertexArray(0);
    }

private:
    unsigned int VBO = 0, EBO = 0;

    void cleanup() noexcept {
        if (EBO) glDeleteBuffers(1, &EBO);
        if (VBO) glDeleteBuffers(1, &VBO);
        if (VAO) glDeleteVertexArrays(1, &VAO);
    }

    void setupMesh()
    {
        glCreateVertexArrays(1, &VAO);
        glCreateBuffers(1, &VBO);
        glCreateBuffers(1, &EBO);

        glNamedBufferStorage(VBO, vertices.size() * sizeof(Vertex), vertices.data(), 0);
        glNamedBufferStorage(EBO, indices.size() * sizeof(unsigned int), indices.data(), 0);

        glVertexArrayVertexBuffer(VAO, 0, VBO, 0, sizeof(Vertex));
        glVertexArrayElementBuffer(VAO, EBO);

        // 0: Position
        glEnableVertexArrayAttrib(VAO, 0);
        glVertexArrayAttribFormat(VAO, 0, 3, GL_FLOAT, GL_FALSE, offsetof(Vertex, Position));
        glVertexArrayAttribBinding(VAO, 0, 0);

        // 1: Normal
        glEnableVertexArrayAttrib(VAO, 1);
        glVertexArrayAttribFormat(VAO, 1, 3, GL_FLOAT, GL_FALSE, offsetof(Vertex, Normal));
        glVertexArrayAttribBinding(VAO, 1, 0);

        // 2: TexCoords
        glEnableVertexArrayAttrib(VAO, 2);
        glVertexArrayAttribFormat(VAO, 2, 2, GL_FLOAT, GL_FALSE, offsetof(Vertex, TexCoords));
        glVertexArrayAttribBinding(VAO, 2, 0);

        // 3: Tangent
        glEnableVertexArrayAttrib(VAO, 3);
        glVertexArrayAttribFormat(VAO, 3, 3, GL_FLOAT, GL_FALSE, offsetof(Vertex, Tangent));
        glVertexArrayAttribBinding(VAO, 3, 0);

        // 4: Bitangent
        glEnableVertexArrayAttrib(VAO, 4);
        glVertexArrayAttribFormat(VAO, 4, 3, GL_FLOAT, GL_FALSE, offsetof(Vertex, Bitangent));
        glVertexArrayAttribBinding(VAO, 4, 0);

        // 5: BoneIDs (integer attribute)
        glEnableVertexArrayAttrib(VAO, 5);
        glVertexArrayAttribIFormat(VAO, 5, 4, GL_INT, offsetof(Vertex, m_BoneIDs));
        glVertexArrayAttribBinding(VAO, 5, 0);

        // 6: Weights
        glEnableVertexArrayAttrib(VAO, 6);
        glVertexArrayAttribFormat(VAO, 6, 4, GL_FLOAT, GL_FALSE, offsetof(Vertex, m_Weights));
        glVertexArrayAttribBinding(VAO, 6, 0);
    }
};
