#pragma once
#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtx/quaternion.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <fstream>
#include <sstream>
#include <string>

#include <vector>
#include <cmath>
#include <map>
#include <unordered_map>
#include <filesystem>
#include <memory>

#define M_PI 3.1415

std::vector<std::string> split(std::string line, std::string delimiter);

float random();

void printMatrix(const glm::mat4& matrix);

