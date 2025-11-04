#include "../config.h"
#include "../view/mesh.h"
#include "../view/material.h"

struct Mat {
    float diff;
    float spec;
    float exponent;
};

class Obj {
    public:
    Obj(float x, float y, float z, Mesh* mesh, Mat materaial);

    void update(float dt);
    glm::mat4 get_model_transform();

    Mesh* getMesh() { return mesh; }
    Mat getMat() { return material; }
    Material * getTexture() { return texture; }

    void setPosition(float x, float y, float z);
    void setRotation(glm::vec3 eulers) {this->eulers = eulers;}

    glm::vec3 getPosition() { return position; }
    glm::vec3 getRotation() { return eulers; }

    void move(glm::vec3 dPos) {position += dPos; }

    private:
        glm::vec3 position, eulers;
        Mesh* mesh;
        Mat material;
        Material * texture;
};