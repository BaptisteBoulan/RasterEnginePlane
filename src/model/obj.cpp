#include "Obj.h"


Obj::Obj(float x, float y, float z, Mesh* mesh, Mat material) : mesh(mesh), material(material), texture(mesh->getTexture()) {
    position = glm::vec3(x,y,z);
    eulers = glm::vec3(0.0f, 0.0f, 0.0f);
}

void Obj::update(float dt) {

    if (eulers.y > 360) {
        eulers.y -= 360;
    }
}


void Obj::setPosition(float x, float y, float z) {
    position.x = x;
    position.y = y;
    position.z = z;
}

glm::mat4 Obj::get_model_transform() {
    glm::mat4 model = glm::mat4(1.0f);

    // Translation
    model = glm::translate(model, position);

    // Rotations (Z → Y → X)
    model = glm::rotate(model, eulers.z, glm::vec3(0.0f, 0.0f, 1.0f)); // yaw
    model = glm::rotate(model, eulers.y, glm::vec3(0.0f, 1.0f, 0.0f)); // pitch
    model = glm::rotate(model, eulers.x, glm::vec3(1.0f, 0.0f, 0.0f)); // roll

    return model;
}