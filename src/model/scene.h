#pragma once
#include "../config.h"
#include "obj.h"
#include "player.h"
#include "../view/meshes/terrain_mesh.h"

struct Sun {
    glm::vec3 pos;
    glm::vec3 color;
    float intensity;
};

struct Spot {
    glm::vec3 pos;
    glm::vec3 forwards;
    glm::vec3 color;
    float cosAngle;
    float intensity;
};

class Scene {
    public:
        Scene();
        void update(float dt);
        void move_player(glm::vec3 dPos);
        void spin_player(glm::vec3 dEulers);
        void spin_plane(glm::vec2 input, float dt);

        std::vector<Obj> objs;
        std::vector<Spot> lights;
        std::vector<Sun> suns;
        Player * player;

        std::map<std::pair<int, int>, TerrainMesh*> getLoadedChunks() { return loadedChunks; }


        
        // Calculate and return the Sun Space Matrix
        glm::mat4 getSunSpaceMatrix(int i = 0, glm::vec3 cameraPos = glm::vec3(0,0,0)) const;
        glm::mat4 getSpotSpaceMatrix(int i = 0) const;
        
        // Shadow map constants
        static constexpr float SHADOW_NEAR = 0.1f;
        static constexpr float SHADOW_FAR = 300.0f;
        static constexpr float SHADOW_ORTHO_SIZE = 500.0f; 

    private:
        void add_light(Spot light);
        void add_sun(Sun sun);
        float theta = 0.0f;

        int chunkSize = 60;
        std::map<std::pair<int,int>, TerrainMesh*> loadedChunks;
        int renderDistance = 5;
};