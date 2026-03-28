#pragma once

#include <vector>
#include <glm/glm.hpp>
#include "VAO.h"
#include "VBO.h"
#include "EBO.h"
#include "shaderClass.h"

class Cylinder {
public:
    // Wskaüniki na bufory
    VAO* vao;
    VBO* vbo;
    EBO* ebo;

    float radius;
    float height;

    // Dane geometryczne
    std::vector<float> vertices;
    std::vector<unsigned int> indices;

    Cylinder(float radius, float height, int segments);
    ~Cylinder();

	void regenerate(int newSegments);

    // Rysowanie dla Grafu Sceny 
    void Draw(Shader& shader);

    // Rysowanie samodzielne
    void Draw(Shader& shader, glm::vec3 position, glm::vec3 rotation, glm::vec3 scale);

private:
    void generateVertices(float radius, float height, int segments);
    void generateIndices(int segments);
    void setupBuffers();
};