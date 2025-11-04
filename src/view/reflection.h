#include "../config.h"

class Reflection {
public:
    Reflection() {}
    void setUpReflection(unsigned int waterShader, unsigned int &reflectionMapFBO, unsigned int &refectionMap, const int REFLECTION_WIDTH, const int REFLECTION_HEIGHT);
    void reflectionPass(unsigned int &waterModelLocation, glm::mat4 cameraSpaceMatrix);
    void scenePass(unsigned int shader, glm::mat4 lightSpaceMatrix);
private:
    unsigned int waterShader;

    unsigned int reflectionMapFBO;
    unsigned int reflectionMap;
    int REFLECTION_WIDTH;
    int REFLECTION_HEIGHT;
};