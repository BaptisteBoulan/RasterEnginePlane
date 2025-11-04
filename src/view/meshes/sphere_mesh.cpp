#include "sphere_mesh.h"

SphereMesh::SphereMesh(int resolution, float r, glm::vec3 color, bool inverted_normals)
{
    if (resolution < 3) resolution = 3;

    const int sectors = resolution; // longitude
    const int stacks  = resolution; // latitude
    const float PI = 3.14159f;

    std::vector<float> positions;
    std::vector<float> colors;
    std::vector<float> normals;
    std::vector<unsigned int> elements_indices;

    const float stackStep  = PI / static_cast<float>(stacks);   // latitude step
    const float sectorStep = 2.0f * PI / static_cast<float>(sectors); // longitude step

    // Vertex generation
    for (int i = 0; i <= stacks; ++i) {
        float stackAngle = PI / 2.0f - i * stackStep;
        float xy = r * cosf(stackAngle);
        float z  = r * sinf(stackAngle);

        for (int j = 0; j <= sectors; ++j) {
            float sectorAngle = j * sectorStep;

            float x = xy * cosf(sectorAngle);
            float y = xy * sinf(sectorAngle);

            positions.push_back(x);
            positions.push_back(y);
            positions.push_back(z);

            if (r == 0.0f) {
                normals.push_back(0.0f);
                normals.push_back(0.0f);
                normals.push_back(0.0f);
            } else {
                normals.push_back(x / r);
                normals.push_back(y / r);
                normals.push_back(z / r);
            }

            // color (red)
            colors.push_back(color.x);
            colors.push_back(color.y);
            colors.push_back(color.z);
        }
    }

    // Index generation (two triangles per quad)
    for (int i = 0; i < stacks; ++i) {
        for (int j = 0; j < sectors; ++j) {
            const unsigned int first  = i * (sectors + 1) + j;
            const unsigned int second = first + sectors + 1;

            // triangle 1
            elements_indices.push_back(first);
            elements_indices.push_back(second);
            elements_indices.push_back(first + 1);

            // triangle 2
            elements_indices.push_back(second);
            elements_indices.push_back(second + 1);
            elements_indices.push_back(first + 1);
        }
    }

    // If normals are inverted, also flip triangle winding so backface culling remains correct.
    if (inverted_normals) {
        // negate normals
        for (size_t k = 0; k + 2 < normals.size(); k += 3) {
            normals[k + 0] = -normals[k + 0];
            normals[k + 1] = -normals[k + 1];
            normals[k + 2] = -normals[k + 2];
        }

        // flip winding for every triangle (swap index 1 and 2 of each triangle)
        for (size_t k = 0; k + 2 < elements_indices.size(); k += 3) {
            std::swap(elements_indices[k + 1], elements_indices[k + 2]);
        }
    }

    bindBuffers(positions, colors, elements_indices, normals);

    // make sure index_count type matches what glDrawElements expects (GLsizei / int)
    index_count = static_cast<GLsizei>(elements_indices.size());
}

void SphereMesh::draw() const
{
    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, index_count, GL_UNSIGNED_INT, 0);
}
