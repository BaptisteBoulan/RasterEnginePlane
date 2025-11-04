#include "camera.h"

// Constructor
Camera::Camera(glm::vec3 startPosition, glm::vec3 startEulers) {
    localPosition = startPosition;
}

// View Matrix (inverse of the transform matrix)
glm::mat4 Camera::getViewMatrix() {
    
    glm::mat4 model = glm::mat4_cast(orientation);

    // Extract direction vectors from the rotation matrix
    forwards = glm::normalize(glm::vec3(model * glm::vec4(0, 0, 1, 0)));
    right    = glm::normalize(glm::vec3(model * glm::vec4(-1, 0, 0, 0)));
    up       = glm::normalize(glm::cross(right, forwards)); // ensure orthogonality

    // Build and return the view matrix
    return glm::lookAt(position, position + forwards, up);
}


void Camera::move(glm::vec3 dPos) {
    position += speed * dPos.x * forwards;
    position += speed * dPos.y * right;
    position += speed * dPos.z * up;
}