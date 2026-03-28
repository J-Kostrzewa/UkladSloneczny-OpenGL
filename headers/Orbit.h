#pragma once
#include <vector>
#include <glm/glm.hpp>
#include "VAO.h"
#include "VBO.h"
#include "shaderClass.h"

class Orbit {
public:
    VAO* vao;
    VBO* vbo;
    std::vector<float> vertices;

    Orbit(int segments);
    ~Orbit();

    void Draw(Shader& shader); // Wersja dla Grafu Sceny

private:
    int numVertices;
};