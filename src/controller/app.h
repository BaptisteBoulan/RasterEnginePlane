#pragma once
#include "../config.h"
#include "../model/scene.h"
#include "../view/renderer.h"

class App {
public:
    App() : App(800,600,"My Renderer !") {}
    App(const char* title) : App(800,600,title) {}
    App(int width, int height) : App(width,height,"My Renderer !") {}
    App(int width, int height, const char* title);
    ~App();
    void run();
private:
    bool handle_input(float dt);
    bool handle_camera_input(float dt);
    bool handle_plane_input(float dt);
    void set_up_glfw();

    int windowWidth;
    int windowHeight;
    const char* windowTitle;

    Scene* scene;
    Renderer* renderer;
    GLFWwindow* window;
};