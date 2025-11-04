#include "player.h"

Player::Player(Mesh * playerMesh) : 
    camera(new Camera(glm::vec3(0,4,-8), glm::vec3(0,1.57f,0))),
    playerMesh(playerMesh) 
{
    
}


void Player::update(float dt) {
    position += forwards * speed * dt;

    glm::vec3 worldUp = glm::vec3(0, 1, 0);
    glm::vec3 currentUp = orientation * glm::vec3(0, 1, 0);

    glm::quat correction = glm::rotation(currentUp, worldUp);

    float rollSign = glm::dot(up, glm::cross(worldUp, forwards));

    float realignSpeed = 1.0f;
    float yawInfluence = 50;

    glm::quat yawTwist = glm::angleAxis(rollSign * yawInfluence * dt, worldUp);

    orientation = glm::slerp(orientation, yawTwist * correction * orientation, realignSpeed * dt);

    model = get_model_transform();
    updateCamera();
}


glm::mat4 Player::get_model_transform() {
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, position);
    model *= glm::mat4_cast(orientation);
    return model;
}


void Player::updateCamera() {
    // Local camera transform (relative to player)
    glm::vec3 localPos = camera->getLocalPosition();

    glm::vec3 globalPos = glm::vec3(model * glm::vec4(localPos, 1.0f));

    // Update camera with world-space transform
    camera->setPosition(globalPos);
    camera->setRotation(orientation);
}
