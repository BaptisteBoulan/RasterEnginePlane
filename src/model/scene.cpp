#include "scene.h"
#include "../view/meshes/cube_mesh.h"
#include "../view/meshes/plane_mesh.h"
#include "../view/meshes/sphere_mesh.h"
#include "../view/meshes/obj_mesh.h"

float sunHeight = 50.0f;

Scene::Scene() : player(new Player(new ObjMesh("3dModels/plane.obj"))) {

    // WOTA
    Mesh * wota_mesh = new PlaneMesh(600, glm::vec3(0.2,0.5,1.0));
    Mat wota_material = Mat{
        1,
        1,
        16
    };
    objs.push_back(Obj(
        0, -1, 0,
        wota_mesh,
        wota_material
    ));

    add_sun(Sun{
        glm::vec3(sunHeight, sunHeight, 0),
        glm::vec3(1,1,1),
        1.0
    });
}

void Scene::update(float dt) {
    player->update(dt);
    
    glm::vec3 playerPos = player->position;

    // Moving Wota
    objs[0].setPosition(playerPos.x, -16, playerPos.z);

    // Chunk Loading
    int chunkX = floor(playerPos.x / chunkSize);
    int chunkZ = floor(playerPos.z / chunkSize);

    // Create new chunks if needs be
    for (int i = -renderDistance; i <= renderDistance; ++i) {
        for (int j = -renderDistance; j <= renderDistance; ++j) {
            std::pair<int,int> key = {chunkX + i, chunkZ + j};
            if (loadedChunks.find(key) == loadedChunks.end()) {
                glm::vec2 offset((chunkX + i) * chunkSize, (chunkZ + j) * chunkSize);
                loadedChunks[key] = new TerrainMesh(chunkSize, offset, 50, glm::vec3(0.5, 1.0, 0.2));
            }
        }
    }

    // Delete unecessary chunks
    for (auto it = loadedChunks.begin(); it != loadedChunks.end();) {
        int dx = it->first.first - chunkX;
        int dz = it->first.second - chunkZ;
        if (abs(dx) > renderDistance || abs(dz) > renderDistance) {
            delete it->second;
            it = loadedChunks.erase(it);
        } else {
            ++it;
        }
    }
}


void Scene::move_player(glm::vec3 dPos) {
    player->camera->move(dPos);
}

void Scene::spin_player(glm::vec3 dEulers) {
    // player->camera->spin(dEulers);
}


void Scene::spin_plane(glm::vec2 inputs, float dt) {
    float sensitivity = player->sensitivity;
    float inputScale = sensitivity * dt;

    float pitchInput = -inputs.y * inputScale;
    float rollInput  = inputs.x * inputScale;

    glm::quat orientation = player->orientation;

    glm::quat qRoll = glm::angleAxis(rollInput, player->forwards);
    glm::quat qPitch = glm::angleAxis(pitchInput, player->right);

    orientation = qPitch * qRoll * orientation;

    player->orientation = glm::normalize(orientation);

    player->forwards = glm::normalize(player->orientation * glm::vec3(0, 0, 1));
    player->right    = glm::normalize(player->orientation * glm::vec3(1, 0, 0));
    player->up       = glm::normalize(player->orientation * glm::vec3(0, 1, 0));
}

void Scene::add_light(Spot light) {
    lights.push_back(light);
}

void Scene::add_sun(Sun sun) {
    suns.push_back(sun);
}


glm::mat4 Scene::getSunSpaceMatrix(int i, glm::vec3 cameraPos) const {
    
    if (suns.empty()) {
        return glm::mat4(1.0f); // Just in case of
    }
    glm::vec3 sunPos = suns[i].pos;
    glm::vec3 pos = glm::vec3(cameraPos.x + sunPos.x, sunPos.y, cameraPos.z + sunPos.z);
    glm::vec3 target = glm::vec3(cameraPos.x, 0.0f, cameraPos.z);
    glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f);

    glm::mat4 lightView = glm::lookAt(pos, target, up);


    float size = SHADOW_ORTHO_SIZE;
    glm::mat4 lightProjection = glm::ortho(
        -size, size,     // left, right
        -size, size,     // bottom, top
        SHADOW_NEAR, SHADOW_FAR
    );
    
    return lightProjection * lightView;
}

glm::mat4 Scene::getSpotSpaceMatrix(int i) const {
    if (lights.empty()) {
        return glm::mat4(1.0f); // Default if no light exists
    }

    glm::vec3 pos = lights[i].pos;
    glm::vec3 target = pos + lights[i].forwards;
    glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f);

    glm::mat4 lightView = glm::lookAt(pos, target, up);

    // Perspective projection for a spotlight
    float fov = acos(lights[i].cosAngle) * 2;
    float aspect = 1.0f;
    glm::mat4 lightProjection = glm::perspective(
        fov,
        aspect,
        SHADOW_NEAR,
        SHADOW_FAR
    );

    return lightProjection * lightView;
}

