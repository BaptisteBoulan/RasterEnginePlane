#include "terrain_mesh.h"
#include <glad/glad.h>
#include <iostream>
#include "../../perlin.h"

TerrainMesh::TerrainMesh(float chunk_size, glm::vec2 offset, int resolution, glm::vec3 color) : resolution(resolution), size(chunk_size) {
    std::vector<float> positions;

    std::vector<float> colors;

    std::vector<unsigned int> elements_indices;

    int pseudoResolution = resolution + 2;

    // Going to resolution + 2 to handle the normals at the chunk border
    for (int i = 0; i < pseudoResolution; i ++) {
        for (int j = 0; j < pseudoResolution; j ++) {
            float x = offset.x + size * ((float) (i-1) / (resolution-1) - 0.5f);
            float z = offset.y + size * ((float) (j-1) / (resolution-1) - 0.5f);
            float y = heightMap(x, z);

            positions.push_back(x);
            positions.push_back(y);
            positions.push_back(z);

            float t = (y + 5) / 15;
            t = fmaxf(0.0f, fminf(1.0f, t));
            
            float r = color.x * (1.0f - t) + 1.0f * t;
            float g = color.y * (1.0f - t) + 1.0f * t;
            float b = color.z * (1.0f - t) + 1.0f * t;

            colors.push_back(r);
            colors.push_back(g);
            colors.push_back(b);


            if (i < pseudoResolution - 1 && j < pseudoResolution - 1) {
                unsigned int idx = pseudoResolution * i + j;
                
                elements_indices.push_back(idx);
                elements_indices.push_back(idx + 1);
                elements_indices.push_back(idx + pseudoResolution);

                elements_indices.push_back(idx + 1);
                elements_indices.push_back(idx + pseudoResolution + 1);
                elements_indices.push_back(idx + pseudoResolution);
            }
        }
    }

    std::vector<float> normals = {}; // will be computed in bind buffer

    bindBuffers(positions, colors, elements_indices, normals);
    index_count = elements_indices.size();
}

void TerrainMesh::draw() const {
    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, index_count, GL_UNSIGNED_INT, 0);
}

float TerrainMesh::heightMap(float x, float z) {
    float y = 0.0f;

    float a = 64;
    float k = 0.0125;

    for (int i = 0; i < 6; i ++) {
        y += a * perlin(k * x, k * z);
        k *= 2.0;
        a /= 2.0;
    }

    return y;
}

std::vector<glm::vec3> TerrainMesh::generateTreePositions(int n) {
    std::vector<glm::vec3> treePositions;

    for (int i = 0; i < n; i ++) {
        float x  = size * (random() - 0.5f);
        float z  = size * (random() - 0.5f);
        float y = heightMap(x, z);
        treePositions.push_back(glm::vec3(x,y,z));
    }

    return treePositions;
}
