#pragma once
#include "../config.h"
#include "shadow_map.h"
#include "shader.h"
#include "meshes/cube_mesh.h"
#include "meshes/obj_mesh.h"
#include "material.h"
#include "../model/scene.h"

class Renderer {
public:
    Renderer(GLFWwindow* window);
    void render(Scene* scene);
    ~Renderer();
private:
    void set_up_opengl(GLFWwindow* window);
    void make_assets();

    void renderPlayer(Scene* scene);
    void renderSunShadows(Scene* scene, const glm::vec3& playerPos);
    void renderSpotlightShadows(Scene* scene);
    void prepareMainPass(Scene* scene, const glm::vec3& playerPos);

    void beginShadowPass(int index, const glm::mat4& lightSpaceMatrix, unsigned int& depthModelLocation);
    void endShadowPass(int index, const glm::mat4& lightSpaceMatrix);
    void renderDepthScene(Scene* scene, unsigned int depthModelLocation);

    void setCameraUniforms(Scene* scene, const glm::vec3& playerPos);
    void setLightUniforms(Scene* scene);
    void setSunUniforms(Scene* scene);

    void renderObjects(Scene* scene);
    void renderTerrain(Scene* scene);
    void setMaterialUniforms(const Mat& mat);
    void finishFrame();

    GLFWwindow* window;
    GLint shader, modelLocation, viewLocation, cameraPosLocation;

    // Camera
    float CAMERA_NEAR = 0.1f;
    float CAMERA_FAR = 300.0f;

    unsigned int depthShader;

    // Shadow Map Variables
    static const int MAX_LIGHTS_COUNT = 4;
    unsigned int depthMapFBO;
    unsigned int depthMap;
    unsigned int depthMapFBOs[MAX_LIGHTS_COUNT];
    unsigned int depthMaps[MAX_LIGHTS_COUNT];
    const unsigned int SHADOW_WIDTH = 8192;
    const unsigned int SHADOW_HEIGHT = 8192;

    // Keep track of how many are actually used
    int activeShadowMaps = 0; 
    
    ShadowMap shadowMaps[MAX_LIGHTS_COUNT];

    // Function to initialize FBO and Depth Texture
    void setupDepthMaps();
};