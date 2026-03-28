#ifndef OPENGLGP_SHADERCLASS_H
#define OPENGLGP_SHADERCLASS_H

#include <glad/glad.h>
#include <string>

std::string get_file_contents(const char* filename);

class Shader
{
    public:
        GLuint ID;
        Shader(const char* vertexPath, const char* fragmentPath);

        void Activate();
        void Delete();
};

#endif