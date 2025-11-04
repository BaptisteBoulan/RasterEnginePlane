#include "../../config.h"
#include "../mesh.h"

class PlaneMesh : public Mesh {
    public:
        PlaneMesh() : PlaneMesh(1, glm::vec3(1,1,1)) {}
        PlaneMesh(float size) : PlaneMesh(size, glm::vec3(1,1,1)) {}
        PlaneMesh(glm::vec3 color) : PlaneMesh(1, color) {}
        PlaneMesh(float size, glm::vec3 color);
        void draw() const override;
        ~PlaneMesh() = default;

    };