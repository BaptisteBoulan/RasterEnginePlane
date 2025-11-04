#pragma once
#include "../config.h"

class Material {
    public :
        Material(const char* file_path);
        ~Material();
        void use();
    
    private:
        unsigned int texture;
};