#include "shadow_map.h"

ShadowMap::ShadowMap(int shadow_number) : shadow_number(shadow_number) { }

void ShadowMap::setupDepthMap(unsigned int depthShader, unsigned int &depthMapFBO, unsigned int &depthMap, const int SHADOW_WIDTH, const int SHADOW_HEIGHT) {
    // 1. Create FBO for the depth map
    glGenFramebuffers(1, &depthMapFBO);

    // 2. Create Depth Texture
    glGenTextures(1, &depthMap);
    glBindTexture(GL_TEXTURE_2D, depthMap);
    // Note: GL_DEPTH_COMPONENT is the format, GL_FLOAT or GL_UNSIGNED_INT are common types
    glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT, 
                 SHADOW_WIDTH, SHADOW_HEIGHT, 0, GL_DEPTH_COMPONENT, GL_FLOAT, NULL);
    
    // Texture parameters for shadow sampling
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    // Clamp to border to prevent sampling outside the frustum from producing incorrect results
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
    float borderColor[] = { 1.0f, 1.0f, 1.0f, 1.0f }; // White border = max depth (fully lit)
    glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, borderColor);

    // 3. Attach texture to FBO
    glBindFramebuffer(GL_FRAMEBUFFER, depthMapFBO);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, depthMap, 0);
    // Tell OpenGL not to render any color data
    glDrawBuffer(GL_NONE);
    glReadBuffer(GL_NONE);

    // 4. Check status and unbind
    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
        std::cerr << "ERROR::FRAMEBUFFER:: Depth Map FBO is not complete!" << std::endl;
    
    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    this->depthShader = depthShader;
    this->depthMap = depthMap;
    this->depthMapFBO = depthMapFBO;
    this->SHADOW_HEIGHT = SHADOW_HEIGHT;
    this->SHADOW_WIDTH = SHADOW_WIDTH;
}

void ShadowMap::shadowPass(unsigned int &depthModelLocation, glm::mat4 lightSpaceMatrix) {
    // --- 1. SHADOW MAP PASS (Depth Rendering) ---
    glUseProgram(depthShader);
    
    // Bind FBO and set viewport for depth texture resolution
    glViewport(0, 0, SHADOW_WIDTH, SHADOW_HEIGHT);
    glBindFramebuffer(GL_FRAMEBUFFER, depthMapFBO);
    glClear(GL_DEPTH_BUFFER_BIT);
	glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    
    // Pass Light Space Matrix to the depth shader
    unsigned int lightSpaceMatLocation = glGetUniformLocation(depthShader, "lightSpaceMatrix");
    depthModelLocation = glGetUniformLocation(depthShader, "model");
    glUniformMatrix4fv(lightSpaceMatLocation, 1, GL_FALSE, glm::value_ptr(lightSpaceMatrix));
}

void ShadowMap::scenePass(unsigned int shader, glm::mat4 lightSpaceMatrix) {
    // Pass Light Space Matrix and Shadow Map to the main shader
    std::string matrixUniformName = "lightSpaceMatrices[" + std::to_string(shadow_number) + "]";
    int lightSpaceMatLoc = glGetUniformLocation(shader, matrixUniformName.c_str());
    glUniformMatrix4fv(lightSpaceMatLoc, 1, GL_FALSE, glm::value_ptr(lightSpaceMatrix));

    // Bind the shadow map depth texture
    glActiveTexture(GL_TEXTURE10 + shadow_number);
    glBindTexture(GL_TEXTURE_2D, depthMap);
    std::string shadowMapName = "shadowMaps[" + std::to_string(shadow_number) + "]";
    int shadowMapLoc = glGetUniformLocation(shader, shadowMapName.c_str() );
    glUniform1i(shadowMapLoc, 10 + shadow_number);
}