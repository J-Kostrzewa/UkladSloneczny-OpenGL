#ifndef OPENGLGP_VAO_H
#define OPENGLGP_VAO_H

#include<glad/glad.h>
#include "VBO.h"

class VAO
{
    public:
        GLuint ID;
        VAO();

        void LinkAttrib(VBO& VBO, GLuint layout, GLint numComponents, GLenum type, GLsizei stride, void* offset);
        void Bind();
        void Unbind();
        void Delete();
};

#endif //OPENGLGP_VAO_H