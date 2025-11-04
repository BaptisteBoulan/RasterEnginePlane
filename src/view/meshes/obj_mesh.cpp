#include "obj_mesh.h"
#include <unordered_map>

struct VertexKey {
    int posIdx;
    int texIdx;
    int normIdx;

    bool operator==(const VertexKey& other) const {
        return posIdx == other.posIdx &&
                texIdx == other.texIdx &&
                normIdx == other.normIdx;
    }
};

struct VertexKeyHash {
    std::size_t operator()(const VertexKey& k) const {
        return (std::hash<int>()(k.posIdx) ^
                (std::hash<int>()(k.texIdx) << 1) ^
                (std::hash<int>()(k.normIdx) << 2));
    }
};

// --- New Data Structure to hold Face Groups by Material ---

struct FaceGroup {
    std::string materialName;
    std::vector<std::vector<std::string>> faceTokens;
};

// --- buildVertexData modified to use the material color ---
static void buildVertexData(
    const std::vector<glm::vec3>& rawPositions,
    const std::vector<glm::vec3>& rawNormals,
    const std::vector<FaceGroup>& faceGroups,
    const std::unordered_map<std::string, glm::vec3>& materials, 
    std::vector<float>& finalPositions,
    std::vector<float>& finalNormals,
    std::vector<float>& finalColors,
    std::vector<unsigned int>& finalIndices
) {
    std::unordered_map<VertexKey, int, VertexKeyHash> vertexMap;
    int nextIndex = 0;
    
    // Default color if material isn't found or defined
    glm::vec3 defaultColor = glm::vec3(1.0f, 1.0f, 1.0f);

    for (const auto& group : faceGroups) {
        // Determine the color for the current group
        glm::vec3 faceColor = defaultColor;
        auto it = materials.find(group.materialName);
        if (it != materials.end()) {
            faceColor = it->second;
        }

        for (const auto& face : group.faceTokens) {
            for (const std::string& vertexDef : face) {
                std::vector<std::string> vertexTokens = split(vertexDef, "/");
                if (vertexTokens.empty()) continue;

                int posIdx = std::stoi(vertexTokens[0]) - 1;
                int texIdx = (vertexTokens.size() >= 2 && !vertexTokens[1].empty()) ? std::stoi(vertexTokens[1]) - 1 : -1;
                int normIdx = (vertexTokens.size() >= 3 && !vertexTokens[2].empty()) ? std::stoi(vertexTokens[2]) - 1 : -1;

                VertexKey key{posIdx, texIdx, normIdx};

                if (vertexMap.find(key) == vertexMap.end()) {
                    vertexMap[key] = nextIndex++;

                    // position
                    glm::vec3 p = rawPositions[posIdx];
                    finalPositions.insert(finalPositions.end(), {p.x, p.y, p.z});

                    // normal
                    if (normIdx >= 0 && normIdx < (int)rawNormals.size()) {
                        glm::vec3 n = rawNormals[normIdx];
                        finalNormals.insert(finalNormals.end(), {n.x, n.y, n.z});
                    } else {
                        finalNormals.insert(finalNormals.end(), {0.0f, 0.0f, 1.0f});
                    }

                    // *** Vertex Color (using the material's Kd) ***
                    finalColors.insert(finalColors.end(), {faceColor.x, faceColor.y, faceColor.z});
                }

                finalIndices.push_back(vertexMap[key]);
            }
        }
    }
}

// --- New function to load MTL data ---
void ObjMesh::loadMaterials(const std::string& mtlFilename) {
    std::ifstream file(mtlFilename);
    if (!file.is_open()) {
        std::cerr << "Warning: Failed to open MTL file: " << mtlFilename << std::endl;
        // Keep using the default white color
        return;
    }

    std::string line;
    std::string currentMaterialName;

    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;

        // Trim leading/trailing whitespace
        line.erase(0, line.find_first_not_of(" \t\r\n"));
        line.erase(line.find_last_not_of(" \t\r\n") + 1);
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::string token;
        ss >> token;

        if (token == "newmtl") {
            ss >> currentMaterialName;
            materialColors[currentMaterialName] = glm::vec3(); // Create new material
        } else if (token == "Kd" && !currentMaterialName.empty()) {
            // Kd is the Diffuse color (R G B)
            float r, g, b;
            if (ss >> r >> g >> b) {
                materialColors[currentMaterialName] = glm::vec3(r, g, b);
            }
        }
        // Other material properties (Ka, Ks, Ns, d, map_Kd, etc.) are ignored as per requirement
    }
    file.close();
}


// --- ObjMesh Constructor adapted ---
ObjMesh::ObjMesh(std::string filename) {
    std::vector<glm::vec3> rawPositions;
    std::vector<glm::vec3> rawNormals;
    std::vector<glm::vec2> rawTexcoords;
    
    // Store faces grouped by the material they use
    std::vector<FaceGroup> faceGroups;
    std::string currentMaterial = ""; // Default material name or empty

    // --- OBJ File Parsing ---
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Failed to open OBJ file: " << filename << std::endl;
        return;
    }

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;

        // Trim leading/trailing whitespace before splitting
        line.erase(0, line.find_first_not_of(" \t\r\n"));
        line.erase(line.find_last_not_of(" \t\r\n") + 1);
        if (line.empty()) continue;

        std::vector<std::string> tokens = split(line, " ");
        if (tokens.empty()) continue;

        if (tokens[0] == "v") {
            rawPositions.push_back(glm::vec3(
                std::stof(tokens[1]), std::stof(tokens[2]), std::stof(tokens[3])
            ));
        } else if (tokens[0] == "vn") {
            rawNormals.push_back(glm::vec3(
                std::stof(tokens[1]), std::stof(tokens[2]), std::stof(tokens[3])
            ));
        } else if (tokens[0] == "vt") {
            rawTexcoords.push_back(glm::vec2(
                std::stof(tokens[1]), std::stof(tokens[2])
            ));
        } else if (tokens[0] == "mtllib") {
            // Load the material library
            if (tokens.size() > 1) {
                // Assuming MTL file is in the same directory as OBJ
                size_t last_slash = filename.find_last_of("/\\");
                std::string path = (last_slash == std::string::npos) ? "" : filename.substr(0, last_slash + 1);
                loadMaterials(path + tokens[1]);
            }
        } else if (tokens[0] == "usemtl") {
            // Change the current material
            if (tokens.size() > 1) {
                currentMaterial = tokens[1];
            }
        } else if (tokens[0] == "f") {
            // Start a new FaceGroup if this is the first face, or if the material has changed.
            if (faceGroups.empty() || faceGroups.back().materialName != currentMaterial) {
                faceGroups.emplace_back(FaceGroup{currentMaterial, {}});
            }

            // Add the face to the current FaceGroup
            std::vector<std::string> face(tokens.begin() + 1, tokens.end());
            faceGroups.back().faceTokens.push_back(face);
        }
    }
    file.close();

    // --- Vertex Data Generation ---
    std::vector<float> positions, normals, colors, texcoords;
    std::vector<unsigned int> indices;

    // Pass faceGroups and materials to buildVertexData
    buildVertexData(rawPositions, rawNormals, faceGroups, materialColors,
                    positions, normals, colors, indices);

    // --- Binding and Cleanup (Unchanged) ---
    bindBuffers(positions, colors, indices, normals);
    index_count = indices.size();
}


void ObjMesh::draw() const {
    // ... (unchanged) ...
    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, index_count, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}