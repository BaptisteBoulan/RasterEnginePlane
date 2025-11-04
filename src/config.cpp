#include "config.h"
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"


std::vector<std::string> split(std::string line, std::string delimiter) {

    std::vector<std::string> splitLine;

    size_t pos = 0;
    std::string token;

    while ((pos = line.find(delimiter)) != std::string::npos) {
        token = line.substr(0,pos);
        splitLine.push_back(token);
        line.erase(0, pos + delimiter.size());
    }
    splitLine.push_back(line);
    
    return splitLine;
}

float random() {return static_cast<float>(rand()) / RAND_MAX; }

void printMatrix(const glm::mat4& matrix) {
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            std::cout << matrix[j][i] << "  ";
        }
        std::cout << std::endl;
    }
}
