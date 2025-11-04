#include "../../config.h"
#include "../mesh.h"

class TerrainMesh : public Mesh {
    public:
        TerrainMesh(float chunk_size, glm::vec2 offset, int resolution, glm::vec3 color);
        void draw() const override;
        ~TerrainMesh() = default;

        std::vector<glm::vec3> generateTreePositions(int n);

    private:
        int resolution;
        float size;

        float heightMap(float x, float z);

};