#include "../config.h"

class Camera {
    public:
        Camera() : Camera(glm::vec3(0.0f), glm::vec3(0.0f)) {}
        Camera(glm::vec3 startPosition, glm::vec3 startEulers);

        glm::mat4 getViewMatrix();

        void move(glm::vec3 dPos);

        glm::vec3 getPosition() { return position; }
        glm::quat getRotation() { return orientation; }

        glm::vec3 getLocalPosition() { return localPosition; }

        glm::vec3 getUpDir() {return up;}
        glm::vec3 getForwardsDir() {return forwards;}
        glm::vec3 getRightDir() {return right;}

        void setPosition(glm::vec3 position) { this->position = position; }
        void setRotation(glm::quat orientation) { this->orientation = orientation; }

        void setLocalPosition(glm::vec3 position) { this->localPosition = position; }

    private:
        glm::vec3 forwards;
        glm::vec3 up;
        glm::vec3 right;

        glm::vec3 position;
        glm::quat orientation;

        
        glm::vec3 localPosition;

        float speed = 5.0f;
        float sensitivity = 1.0f;

        glm::vec3 global_up = glm::vec3(0.0f, 1.0f, 0.0f);
    };