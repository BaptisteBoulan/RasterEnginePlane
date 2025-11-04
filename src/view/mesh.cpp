#include "mesh.h"
     
std::vector<float> Mesh::computeNormals(std::vector<float> positions, std::vector<unsigned int> elements_indices) {
    std::vector<float> normals(positions.size(), 0.0f);

    // Iterate over each triangle
    for (size_t i = 0; i < elements_indices.size(); i += 3)
    {
        int i0 = elements_indices[i];
        int i1 = elements_indices[i + 1];
        int i2 = elements_indices[i + 2];

        // Get vertex positions (x,y,z for each vertex)
        glm::vec3 p0(
            positions[3 * i0],
            positions[3 * i0 + 1],
            positions[3 * i0 + 2]
        );
        glm::vec3 p1(
            positions[3 * i1],
            positions[3 * i1 + 1],
            positions[3 * i1 + 2]
        );
        glm::vec3 p2(
            positions[3 * i2],
            positions[3 * i2 + 1],
            positions[3 * i2 + 2]
        );

        // Compute edges
        glm::vec3 edge1 = p1 - p0;
        glm::vec3 edge2 = p2 - p0;

        // Compute face normal (cross product)
        glm::vec3 face_normal = glm::normalize(glm::cross(edge1, edge2));

        // Accumulate to each vertex
        normals[3 * i0]     += face_normal.x;
        normals[3 * i0 + 1] += face_normal.y;
        normals[3 * i0 + 2] += face_normal.z;

        normals[3 * i1]     += face_normal.x;
        normals[3 * i1 + 1] += face_normal.y;
        normals[3 * i1 + 2] += face_normal.z;

        normals[3 * i2]     += face_normal.x;
        normals[3 * i2 + 1] += face_normal.y;
        normals[3 * i2 + 2] += face_normal.z;
    }

    // Normalize all normals
    for (size_t i = 0; i < positions.size() / 3; ++i)
    {
        glm::vec3 n(
            normals[3 * i],
            normals[3 * i + 1],
            normals[3 * i + 2]
        );
        n = glm::normalize(n);

        normals[3 * i]     = n.x;
        normals[3 * i + 1] = n.y;
        normals[3 * i + 2] = n.z;
    }

    return normals;
}


void Mesh::bindBuffers(std::vector<float> positions, std::vector<float> colors, std::vector<unsigned int> elements_indices, std::vector<float> normals) {
    if (normals.size() < positions.size())
        normals = computeNormals(positions, elements_indices);

    if (colors.size() < positions.size())
        colors = std::vector<float>(positions.size(), 0.5f);

        
    // OpenGL buffer setup
    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);

    VBOs.resize(4);
    glGenBuffers(4, VBOs.data());

    // position buffer
    glBindBuffer(GL_ARRAY_BUFFER, VBOs[0]);
    glBufferData(GL_ARRAY_BUFFER, positions.size() * sizeof(float),
                 positions.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // normal buffer
    glBindBuffer(GL_ARRAY_BUFFER, VBOs[1]);
    glBufferData(GL_ARRAY_BUFFER, normals.size() * sizeof(float),
                 normals.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(1);

    // color buffer
    glBindBuffer(GL_ARRAY_BUFFER, VBOs[2]);
    glBufferData(GL_ARRAY_BUFFER, colors.size() * sizeof(float),
                 colors.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(2);

    // element buffer
    glGenBuffers(1, &EBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, elements_indices.size() * sizeof(unsigned int),
                 elements_indices.data(), GL_STATIC_DRAW);

    
    // Un-bind the vertex array
    glBindVertexArray(0);

}

   