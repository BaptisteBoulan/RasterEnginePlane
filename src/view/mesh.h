#pragma once
#include "../config.h"
#include "material.h"

class Mesh {
    protected:
        unsigned int VAO, EBO;
        std::vector<unsigned int> VBOs;
        unsigned int index_count;
        Material * texture = nullptr; 

        void bindBuffers(std::vector<float> positions, std::vector<float> colors, std::vector<unsigned int> elements_indices, std::vector<float> normals);
        std::vector<float> computeNormals(std::vector<float> positions, std::vector<unsigned int> elements_indices);

    public:
        Mesh() : VAO(0), EBO(0), index_count(0) {}
        virtual ~Mesh() {
            if (VAO != 0) glDeleteVertexArrays(1, &VAO);
            if (EBO != 0) glDeleteBuffers(1, &EBO);
            if (!VBOs.empty()) glDeleteBuffers(VBOs.size(), VBOs.data());
        }

        virtual void draw() const = 0;

        Material* getTexture() { return texture; }
        void setTexture(Material* tex) { texture = tex; }
};
