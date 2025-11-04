#include "../config.h"

class ShadowMap {

public:
    ShadowMap() : ShadowMap(0) {}
    ShadowMap(int shadow_number);
    void setupDepthMap(unsigned int depthShader, unsigned int &depthMapFBO, unsigned int &depthMap, const int SHADOW_WIDTH, const int SHADOW_HEIGHT);
    void shadowPass(unsigned int &depthModelLocation, glm::mat4 lightSpaceMatrix);
    void scenePass(unsigned int shader, glm::mat4 lightSpaceMatrix);
private:
    int shadow_number;

    unsigned int depthShader;

    unsigned int depthMapFBO;
    unsigned int depthMap;
    int SHADOW_WIDTH;
    int SHADOW_HEIGHT;
};