#include "renderer.h"

Renderer::Renderer(GLFWwindow* window) {
	this->window = window;
	make_assets();
	setupDepthMaps();
	set_up_opengl(window);

}

void Renderer::render(Scene* scene) {
	glm::vec3 playerPos = scene->player->position;

	renderSunShadows(scene, playerPos);
	renderSpotlightShadows(scene);

	prepareMainPass(scene, playerPos);
	renderPlayer(scene);
	renderObjects(scene);
	renderTerrain(scene);

	finishFrame();
}

// --------------------- SHADOWS ---------------------

void Renderer::renderSunShadows(Scene* scene, const glm::vec3& playerPos) {
	for (int i = 0; i < scene->suns.size(); i++) {
		glm::mat4 lightSpaceMatrix = scene->getSunSpaceMatrix(i, playerPos);
		unsigned int depthModelLocation;

		beginShadowPass(i, lightSpaceMatrix, depthModelLocation);
		renderDepthScene(scene, depthModelLocation);
		endShadowPass(i, lightSpaceMatrix);
	}
}

void Renderer::renderSpotlightShadows(Scene* scene) {
	for (int i = 0; i < scene->lights.size(); i++) {
		int idx = i + scene->suns.size();
		glm::mat4 lightSpaceMatrix = scene->getSpotSpaceMatrix(i);
		unsigned int depthModelLocation;

		beginShadowPass(idx, lightSpaceMatrix, depthModelLocation);
		renderDepthScene(scene, depthModelLocation);
		endShadowPass(idx, lightSpaceMatrix);
	}
}

void Renderer::beginShadowPass(int index, const glm::mat4& lightSpaceMatrix, unsigned int& depthModelLocation) {
	shadowMaps[index].shadowPass(depthModelLocation, lightSpaceMatrix);
}

void Renderer::endShadowPass(int index, const glm::mat4& lightSpaceMatrix) {
	glBindFramebuffer(GL_FRAMEBUFFER, 0);
	glCullFace(GL_BACK);

	int w, h;
	glfwGetFramebufferSize(window, &w, &h);
	glViewport(0, 0, w, h);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glUseProgram(shader);

	shadowMaps[index].scenePass(shader, lightSpaceMatrix);
}

void Renderer::renderDepthScene(Scene* scene, unsigned int depthModelLocation) {
	for (Obj& obj : scene->objs) {
		glm::mat4 model = obj.get_model_transform();
		glUniformMatrix4fv(depthModelLocation, 1, GL_FALSE, glm::value_ptr(model));
		obj.getMesh()->draw();
	}

	glUniformMatrix4fv(depthModelLocation, 1, GL_FALSE, glm::value_ptr(glm::mat4(1.0f)));
	for (auto& chunk : scene->getLoadedChunks()) {
		chunk.second->draw();
	}
}

// --------------------- MAIN PASS ---------------------

void Renderer::prepareMainPass(Scene* scene, const glm::vec3& playerPos) {
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glUseProgram(shader);

	setCameraUniforms(scene, playerPos);
	setLightUniforms(scene);
	setSunUniforms(scene);
}

void Renderer::setCameraUniforms(Scene* scene, const glm::vec3& playerPos) {
    glm::mat4 view = scene->player->camera->getViewMatrix();
    glUniformMatrix4fv(viewLocation, 1, GL_FALSE, glm::value_ptr(view));

    glm::vec3 camPos = scene->player->camera->getPosition();
    glUniform3f(cameraPosLocation, camPos.x, camPos.y, camPos.z);
}

void Renderer::setLightUniforms(Scene* scene) {
	int numLightsLoc = glGetUniformLocation(shader, "numLights");
	glUniform1i(numLightsLoc, (int)scene->lights.size());

	for (size_t i = 0; i < scene->lights.size(); i++) {
		std::string base = "lights[" + std::to_string(i) + "]";
		glUniform3fv(glGetUniformLocation(shader, (base + ".pos").c_str()), 1, glm::value_ptr(scene->lights[i].pos));
		glUniform3fv(glGetUniformLocation(shader, (base + ".forwards").c_str()), 1, glm::value_ptr(scene->lights[i].forwards));
		glUniform3fv(glGetUniformLocation(shader, (base + ".color").c_str()), 1, glm::value_ptr(scene->lights[i].color));
		glUniform1f(glGetUniformLocation(shader, (base + ".cosAngle").c_str()), scene->lights[i].cosAngle);
		glUniform1f(glGetUniformLocation(shader, (base + ".intensity").c_str()), scene->lights[i].intensity);
	}
}

void Renderer::setSunUniforms(Scene* scene) {
	int numSunsLoc = glGetUniformLocation(shader, "numSuns");
	glUniform1i(numSunsLoc, (int)scene->suns.size());

	for (size_t i = 0; i < scene->suns.size(); i++) {
		std::string base = "suns[" + std::to_string(i) + "]";
		glUniform3fv(glGetUniformLocation(shader, (base + ".pos").c_str()), 1, glm::value_ptr(scene->suns[i].pos));
		glUniform3fv(glGetUniformLocation(shader, (base + ".color").c_str()), 1, glm::value_ptr(scene->suns[i].color));
		glUniform1f(glGetUniformLocation(shader, (base + ".intensity").c_str()), scene->suns[i].intensity);
	}
}

// --------------------- SCENE OBJECTS ---------------------

void Renderer::renderPlayer(Scene* scene) {
		Player * player = scene->player;

		glUniformMatrix4fv(modelLocation, 1, GL_FALSE, glm::value_ptr(player->get_model_transform()));
		player->playerMesh->draw();
}

void Renderer::renderObjects(Scene* scene) {
	for (Obj& obj : scene->objs) {
		setMaterialUniforms(obj.getMat());
		Material* texture = obj.getTexture();
		if (texture) texture->use();

		glUniformMatrix4fv(modelLocation, 1, GL_FALSE, glm::value_ptr(obj.get_model_transform()));
		obj.getMesh()->draw();
	}
}

void Renderer::renderTerrain(Scene* scene) {
	Mat terrainMaterial = { 1, 0, 1 };
	setMaterialUniforms(terrainMaterial);
	glUniformMatrix4fv(modelLocation, 1, GL_FALSE, glm::value_ptr(glm::mat4(1.0)));

	for (auto& chunk : scene->getLoadedChunks()) {
		chunk.second->draw();
	}
}

void Renderer::setMaterialUniforms(const Mat& mat) {
	glUniform1f(glGetUniformLocation(shader, "material.diff"), mat.diff);
	glUniform1f(glGetUniformLocation(shader, "material.spec"), mat.spec);
	glUniform1f(glGetUniformLocation(shader, "material.exponent"), mat.exponent);
}

void Renderer::finishFrame() {
	glfwSwapBuffers(window);
}

// --------------------- DESTRUCTOR ---------------------

Renderer::~Renderer() {
	glDeleteProgram(shader);
	delete cubeMaterial;
}


// --------------------- SET UP --------------------------
void Renderer::set_up_opengl(GLFWwindow* window) { 
    glClearColor(0.2f, 0.4f, 0.7f, 1.0f); //Set the rendering region to the actual screen size
    int w,h; glfwGetFramebufferSize(window, &w, &h); //(left, top, width, height)
    glViewport(0,0,w,h); 

    glEnable(GL_DEPTH_TEST); 
    glDepthFunc(GL_LESS); 
    glEnable(GL_CULL_FACE); 
    glCullFace(GL_BACK); 
      
    glUseProgram(shader);
    modelLocation = glGetUniformLocation(shader, "model"); 
    viewLocation = glGetUniformLocation(shader, "view"); 
    cameraPosLocation = glGetUniformLocation(shader, "cameraPos"); 
    unsigned int projLocation = glGetUniformLocation(shader, "projection"); 

    glm::mat4 projection = glm::perspective( 45.0f, 640.0f / 480.0f, CAMERA_NEAR, CAMERA_FAR); 
    glUniformMatrix4fv(projLocation, 1, GL_FALSE, glm::value_ptr(projection)); 
} 

void Renderer::make_assets() { 
    shader = make_shader( "src/shaders/vertexShader.glsl", "src/shaders/fragmentShader.glsl"); 
    depthShader = make_shader( "src/shaders/depthVertex.glsl", "src/shaders/depthFragment.glsl"); 
} 

void Renderer::setupDepthMaps() { 
    for (int i = 0; i < MAX_LIGHTS_COUNT; i ++) { 
        shadowMaps[i] = ShadowMap(i); 
        shadowMaps[i].setupDepthMap(depthShader, depthMapFBOs[i], depthMaps[i], SHADOW_WIDTH, SHADOW_HEIGHT); 
    } 
}