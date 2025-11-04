#include "../config.h"
#include "camera.h"
#include "../view/mesh.h"

class Player {
    public:
        Camera * camera;
        Mesh * playerMesh;

        Player(Mesh * playerMesh);

        glm::vec3 position = glm::vec3(0,20,0);
        glm::quat orientation = glm::quat();

        glm::vec3 forwards = glm::vec3(0,0,1);
        glm::vec3 right = glm::vec3(1, 0, 0);
        glm::vec3 up = glm::vec3(0,0,1);

        float speed = 10;
        float sensitivity = 50;

        glm::mat4 model;
        
        void update(float dt);

        glm::mat4 get_model_transform();
        void updateCamera();

        void accelerate(float amount) { speed += amount; }

    private:
        void clampEulers();

};