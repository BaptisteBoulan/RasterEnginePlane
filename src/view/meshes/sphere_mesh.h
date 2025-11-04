#include "../../config.h"
#include "../mesh.h"

class SphereMesh : public Mesh{
    public:
        SphereMesh() : SphereMesh(12) {}
        SphereMesh(int resolution) : SphereMesh(resolution, 1.0f) {}
        SphereMesh(int resolution, float r) : SphereMesh(resolution, r, glm::vec3(1.0f, 0.5f, 0.0f)) {}
        SphereMesh(int resolution, float r, glm::vec3 color) : SphereMesh(resolution, r, color, false) {}
        SphereMesh(int resolution, float r, glm::vec3 color, bool inverted_normal);
        
        void draw() const override ;
        ~SphereMesh() = default;
    };