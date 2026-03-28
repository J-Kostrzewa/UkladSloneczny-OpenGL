#include "Orbit.h"
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

Orbit::Orbit(int segments) {
    numVertices = segments;
    vertices.clear();

    for (int i = 0; i < segments; i++) {
        float angle = 2.0f * M_PI * i / segments;

        float x = cos(angle);
        float z = sin(angle);

        //POZYCJA (Tylko X i Z, Y=0)
        vertices.push_back(x);
        vertices.push_back(0.0f);
        vertices.push_back(z);

        //TEKSTURA (Same zera)
        vertices.push_back(0.0f); vertices.push_back(0.0f);
    }

    vao = new VAO();
    vao->Bind();
    vbo = new VBO(vertices.data(), vertices.size() * sizeof(float));

    // Stride = 5 floatów
    vao->LinkAttrib(*vbo, 0, 3, GL_FLOAT, 5 * sizeof(float), (void*)0);                   // Pos
    vao->LinkAttrib(*vbo, 1, 2, GL_FLOAT, 5 * sizeof(float), (void*)(3 * sizeof(float))); // Tex

    vao->Unbind();
    vbo->Unbind();
}

Orbit::~Orbit() {
    vao->Delete();
    vbo->Delete();
    delete vao;
    delete vbo;
}

void Orbit::Draw(Shader& shader) {
    vao->Bind();
    glDrawArrays(GL_LINE_LOOP, 0, numVertices);
    vao->Unbind();
}