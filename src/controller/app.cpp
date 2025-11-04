#include "app.h"

App::App(int width, int height, const char* title)
    : windowWidth(width), windowHeight(height), windowTitle(title) 
{
    set_up_glfw();
    scene = new Scene();
    renderer = new Renderer(window);
}


App::~App() {
    delete scene;
    delete renderer;
    glfwTerminate();
}

void App::run() {

    float lastTime = 0.0f;
    float deltaTime = 0.0f;
    float timeFrameAccumulator = 0.0f;
    int frameCount = 0;
    int fps = 0;

    while (!glfwWindowShouldClose(window)) {

        // fps
        float time = (float)glfwGetTime();
        deltaTime = time - lastTime;
        lastTime = time;
        timeFrameAccumulator += deltaTime;
        frameCount += 1;
        if (timeFrameAccumulator >= 1.0f) {
            timeFrameAccumulator = 0.0f;
            fps = frameCount;
            frameCount = 0;
        }

        std::string title = "My Renderer --- " + std::to_string(fps) + " FPS";
        glfwSetWindowTitle(window, title.c_str());
        
		if (handle_input(deltaTime)) {
			break;
		}

		scene->update(deltaTime);

		renderer->render(scene);
	}
}

bool App::handle_input(float dt) {
    return handle_plane_input(dt);
}

bool App::handle_camera_input(float dt) {
    
    //Keys
    glm::vec3 dPos = glm::vec3(0.0f);
    
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) 
        dPos.x += 1;
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) 
        dPos.x -= 1;
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) 
        dPos.y -= 1;
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) 
        dPos.y += 1;
    if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS) 
        dPos.z += 1;
    if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) 
        dPos.z -= 1;
    if (glfwGetKey(window, GLFW_KEY_F) == GLFW_PRESS)
        dPos *= 5.0f;
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
        return true;
    }
    if (dPos.length() > 0.1f) {
        scene->move_player(dPos * dt);
    }

    //Mouse
    glm::vec3 dEulers = {0.0f, 0.0f, 0.0f};
    double mouse_x, mouse_y;
    glfwGetCursorPos(window, &mouse_x, &mouse_y);
    glfwSetCursorPos(window, windowWidth / 2, windowHeight / 2);
    glfwPollEvents();

    dEulers.y =   mouse_x - windowWidth / 2;
    dEulers.x = - mouse_y + windowHeight / 2;

    scene->spin_player(dEulers);

    return false;
}

bool App::handle_plane_input(float dt) {
    
    //Keys
    glm::vec2 inputs = glm::vec2(0.0f);
    
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) 
        inputs.y -= 1.5;
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) 
        inputs.y += 1.5;
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        inputs.x -= 1;
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        inputs.x += 1;
    if (glfwGetKey(window, GLFW_KEY_F) == GLFW_PRESS)
        scene->player->accelerate(10 * dt);
    if (glfwGetKey(window, GLFW_KEY_C) == GLFW_PRESS)
        scene->player->accelerate(-10 * dt);
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
        return true;
    }
    if (inputs.length() > 0.1f) {
        scene->spin_plane(inputs * dt, dt);
    }

    //Mouse
    glm::vec3 dEulers = {0.0f, 0.0f, 0.0f};
    double mouse_x, mouse_y;
    glfwGetCursorPos(window, &mouse_x, &mouse_y);
    glfwSetCursorPos(window, windowWidth / 2, windowHeight / 2);
    glfwPollEvents();

    dEulers.y = - mouse_x + windowWidth / 2;
    dEulers.x = - mouse_y + windowHeight / 2;

    scene->spin_player(0.001f * dEulers);

    return false;
}


void App::set_up_glfw() {

    glfwInit();
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);
	
    window = glfwCreateWindow(windowWidth, windowHeight, windowTitle, NULL, NULL);
    glfwSetCursorPos(window, windowWidth / 2, windowHeight / 2);
	glfwMakeContextCurrent(window);
	glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_HIDDEN);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
		std::cout << "Couldn't load opengl" << std::endl;
		glfwTerminate();
	}

}