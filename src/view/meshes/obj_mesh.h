#include "../../config.h"
#include "../mesh.h"

class ObjMesh : public Mesh {
public:
    ObjMesh(std::string filename);
    void draw() const;

private:
    std::unordered_map<std::string, glm::vec3> materialColors;

    // Helper to load materials
    void loadMaterials(const std::string& mtlFilename);
};