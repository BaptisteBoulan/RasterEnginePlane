#include "plane_mesh.h"
#include <glad/glad.h>
#include <iostream>

PlaneMesh::PlaneMesh(float size, glm::vec3 color) {
    std::vector<float> positions = {
        -size / 2.0f, 0.0f, -size / 2.0f,
         size / 2.0f, 0.0f, -size / 2.0f,
        -size / 2.0f, 0.0f,  size / 2.0f,
        size / 2.0f, 0.0f, size / 2.0f
    };

    std::vector<float> colors = {
        color.x, color.y, color.z, 
        color.x, color.y, color.z, 
        color.x, color.y, color.z, 
        color.x, color.y, color.z
    };

    std::vector<unsigned int> elements_indices = {
        3, 1, 2,
        0, 2, 1,
    };

    std::vector<float> normals = { };

    bindBuffers(positions, colors, elements_indices, normals);
    index_count = elements_indices.size();
}

void PlaneMesh::draw() const {
    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
}
