#include "cube_mesh.h"
#include <glad/glad.h>
#include <iostream>

CubeMesh::CubeMesh(float w, float h, float d) {
    std::vector<float> positions = {
        // Top Face
         w,  h,  d,
        -w,  h,  d,
        -w,  h, -d,
         w,  h, -d,

         // Bottom Face
         w, -h, -d,
        -w, -h, -d,
        -w, -h,  d,
         w, -h,  d,

         
         // Front Face
         w,  h,  d,
        -w,  h,  d,
        -w, -h,  d,
         w, -h,  d,

         // Back Face
         w,  h, -d,
        -w,  h, -d,
        -w, -h, -d,
         w, -h, -d,

         
         // Left Face
         w,  h,  d,
         w,  h, -d,
         w, -h, -d,
         w, -h,  d,

         // Right Face
        -w,  h,  d,
        -w,  h, -d,
        -w, -h, -d,
        -w, -h,  d,
    };

    std::vector<float> colors = {
        // Top Face
        1.0f, 1.0f, 1.0f,
        1.0f, 1.0f, 1.0f,
        1.0f, 1.0f, 1.0f,
        1.0f, 1.0f, 1.0f,

         // Bottom Face
        1.0f, 1.0f, 0.0f,
        1.0f, 1.0f, 0.0f,
        1.0f, 1.0f, 0.0f,
        1.0f, 1.0f, 0.0f,

         
         // Front Face
         1.0f, 0.0f, 0.0f,
         1.0f, 0.0f, 0.0f,
         1.0f, 0.0f, 0.0f,
         1.0f, 0.0f, 0.0f,

         // Back Face
         1.0f, 0.5f, 0.0f,
         1.0f, 0.5f, 0.0f,
         1.0f, 0.5f, 0.0f,
         1.0f, 0.5f, 0.0f,
         
         // Left Face
         0.0f, 1.0f, 0.0f,
         0.0f, 1.0f, 0.0f,
         0.0f, 1.0f, 0.0f,
         0.0f, 1.0f, 0.0f,

         // Right Face
         0.0f, 0.0f, 1.0f,
         0.0f, 0.0f, 1.0f,
         0.0f, 0.0f, 1.0f,
         0.0f, 0.0f, 1.0f,
    };

    std::vector<unsigned int> elements_indices = {
        // Top face
        0, 3, 1,
        1, 3, 2,

        // Bottom face
        7, 6, 4,
        4, 6, 5,

        // Front face
        8, 10, 11,
        8, 9, 10,

        // Front face
        15, 14, 12,
        12, 14, 13,

        // Left face
        19, 18, 16,
        18, 17, 16,

        // Right face
        20, 22, 23,
        20, 21, 22,
    };

    std::vector<float> normals = { };

    bindBuffers(positions, colors, elements_indices, normals);
    index_count = elements_indices.size();
}

void CubeMesh::draw() const {
    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, index_count, GL_UNSIGNED_INT, 0);
}