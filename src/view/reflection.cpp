#include "reflection.h"

void Reflection::setUpReflection(unsigned int waterShader, unsigned int &reflectionMapFBO, unsigned int &reflectionMap, const int REFLECTION_WIDTH, const int REFLECTION_HEIGHT) {
    // 1. Create FBO for the reflection map
    glGenFramebuffers(1, &reflectionMapFBO);

    // 2. Create reflection Texture (color texture)
    glGenTextures(1, &reflectionMap);
    glBindTexture(GL_TEXTURE_2D, reflectionMap);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB,
                 REFLECTION_WIDTH, REFLECTION_HEIGHT, 0, GL_RGB, GL_UNSIGNED_BYTE, NULL);

    // Texture parameters for reflection sampling
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    // Clamp to edge to avoid artifacts at the edges
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    // 3. Attach texture to FBO as color attachment
    glBindFramebuffer(GL_FRAMEBUFFER, reflectionMapFBO);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, reflectionMap, 0);

    // Optionally, create a depth buffer for the FBO
    unsigned int rboDepth;
    glGenRenderbuffers(1, &rboDepth);
    glBindRenderbuffer(GL_RENDERBUFFER, rboDepth);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT, REFLECTION_WIDTH, REFLECTION_HEIGHT);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, rboDepth);

    // Check status
    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
        std::cerr << "ERROR::FRAMEBUFFER:: Reflection Map FBO is not complete!" << std::endl;

    // Unbind
    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    // Store values
    this->waterShader = waterShader;
    this->reflectionMap = reflectionMap;
    this->reflectionMapFBO = reflectionMapFBO;
    this->REFLECTION_WIDTH = REFLECTION_WIDTH;
    this->REFLECTION_HEIGHT = REFLECTION_HEIGHT;
}


void Reflection::reflectionPass(unsigned int &depthModelLocation, glm::mat4 lightSpaceMatrix) {
    // --- 1. SHADOW MAP PASS (Depth Rendering) ---
    glUseProgram(waterShader);
    
    // Bind FBO and set viewport for depth texture resolution
    glViewport(0, 0, REFLECTION_WIDTH, REFLECTION_HEIGHT);
    glBindFramebuffer(GL_FRAMEBUFFER, reflectionMapFBO);
    glClear(GL_DEPTH_BUFFER_BIT);
	glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    
    // Pass Light Space Matrix to the depth shader
    unsigned int lightSpaceMatLocation = glGetUniformLocation(waterShader, "lightSpaceMatrix");
    depthModelLocation = glGetUniformLocation(waterShader, "model");
    glUniformMatrix4fv(lightSpaceMatLocation, 1, GL_FALSE, glm::value_ptr(lightSpaceMatrix));
}