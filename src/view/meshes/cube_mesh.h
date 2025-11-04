#include "../../config.h"
#include "../mesh.h"

class CubeMesh : public Mesh{
    public:
        CubeMesh() : CubeMesh(1.0f) {}
        CubeMesh(float s) : CubeMesh(s, s, s) {}
        CubeMesh(float w, float h, float d);
        
        void draw() const override ;
        ~CubeMesh() = default;
    };