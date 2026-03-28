#include "Cylinder.h"
#include <cmath>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

Cylinder::Cylinder(float r, float h, int segments) {

    radius = r;
	height = h;

    generateVertices(radius, height, segments);
    generateIndices(segments);
    setupBuffers();
}

Cylinder::~Cylinder() {
    vao->Delete();
    vbo->Delete();
    ebo->Delete();
    delete vao;
    delete vbo;
    delete ebo;
}

void Cylinder::regenerate(int newSegments) {
	//Usuwamy stare bufory i dane
    vao->Delete();
    vbo->Delete();
    ebo->Delete();
    delete vao;
    delete vbo;
    delete ebo;

    //Czyœcimy dane w wektorach
    vertices.clear();
    indices.clear();

	// Generujemy walec z nowymi danymi
    generateVertices(radius, height, newSegments);
    generateIndices(newSegments);

    //Wysy³amy nowe dane do karty graficznej
    setupBuffers();
}

// Wersja dla Grafu Sceny 
void Cylinder::Draw(Shader& shader) {
    vao->Bind();
    glDrawElements(GL_TRIANGLES, (GLsizei)indices.size(), GL_UNSIGNED_INT, 0);
    vao->Unbind();
}

// Wersja Samodzielna
void Cylinder::Draw(Shader& shader, glm::vec3 position, glm::vec3 rotation, glm::vec3 scale) {
    shader.Activate();

    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, position);
    model = glm::rotate(model, glm::radians(rotation.x), glm::vec3(1.0f, 0.0f, 0.0f));
    model = glm::rotate(model, glm::radians(rotation.y), glm::vec3(0.0f, 1.0f, 0.0f));
    model = glm::rotate(model, glm::radians(rotation.z), glm::vec3(0.0f, 0.0f, 1.0f));
    model = glm::scale(model, scale);

    glUniformMatrix4fv(glGetUniformLocation(shader.ID, "model"), 1, GL_FALSE, glm::value_ptr(model));

    Draw(shader); // Wywo³ujemy wersjê powy¿ej
}

void Cylinder::generateVertices(float radius, float height, int segments) {
    //Górna podstawa
    // Œrodek: (0, h/2, 0). UV: (0.5, 0.5)
    vertices.push_back(0.0f); vertices.push_back(height / 2.0f); vertices.push_back(0.0f);
    vertices.push_back(0.5f); vertices.push_back(0.5f); // UV

    for (int i = 0; i <= segments; i++) {
        float angle = 2.0f * M_PI * i / segments;
        float x = radius * cos(angle);
        float z = radius * sin(angle);

        vertices.push_back(x); vertices.push_back(height / 2.0f); vertices.push_back(z);
        
        vertices.push_back((x / radius + 1) * 0.5f); vertices.push_back((z / radius + 1) * 0.5f);
    }

	//Dolna podstawa
    vertices.push_back(0.0f); vertices.push_back(-height / 2.0f); vertices.push_back(0.0f);
    vertices.push_back(0.5f); vertices.push_back(0.5f);

    for (int i = 0; i <= segments; i++) {
        float angle = 2.0f * M_PI * i / segments;
        float x = radius * cos(angle);
        float z = radius * sin(angle);

        vertices.push_back(x); vertices.push_back(-height / 2.0f); vertices.push_back(z);
        vertices.push_back((x / radius + 1) * 0.5f); vertices.push_back((z / radius + 1) * 0.5f);
    }

    //BOK
    for (int i = 0; i <= segments; i++) {
        float angle = 2.0f * M_PI * i / segments;
        float x = radius * cos(angle);
        float z = radius * sin(angle);
        float u = (float)i / segments; // Tekstura zawija siê wokó³


        // Górny punkt
        vertices.push_back(x); vertices.push_back(height / 2.0f); vertices.push_back(z);
        vertices.push_back(u); vertices.push_back(1.0f); // UV góra

        // Dolny punkt
        vertices.push_back(x); vertices.push_back(-height / 2.0f); vertices.push_back(z);
        vertices.push_back(u); vertices.push_back(0.0f); // UV dó³
    }
}

void Cylinder::generateIndices(int segments) {
    int topCenter = 0;
    int topRim = 1;
    int bottomCenter = topRim + segments + 1;
    int bottomRim = bottomCenter + 1;
    int sideStart = bottomRim + segments + 1;

    //Góra
    for (int i = 0; i < segments; i++) {
        indices.push_back(topCenter);
        indices.push_back(topRim + i);
        indices.push_back(topRim + i + 1);
    }

    //Dó³
    for (int i = 0; i < segments; i++) {
        indices.push_back(bottomCenter);
        indices.push_back(bottomRim + i + 1);
        indices.push_back(bottomRim + i);
    }

    //Bok
    for (int i = 0; i < segments; i++) {
        int currentTop = sideStart + (i * 2);
        int currentBottom = sideStart + (i * 2) + 1;
        int nextTop = sideStart + (i * 2) + 2;
        int nextBottom = sideStart + (i * 2) + 3;

        indices.push_back(currentTop);
        indices.push_back(currentBottom);
        indices.push_back(nextTop);

        indices.push_back(currentBottom);
        indices.push_back(nextBottom);
        indices.push_back(nextTop);
    }
}

void Cylinder::setupBuffers() {
    vao = new VAO();
    vao->Bind();
    vbo = new VBO(vertices.data(), vertices.size() * sizeof(float));
    ebo = new EBO(indices.data(), indices.size() * sizeof(unsigned int));

    // Layout: 0=Pos(3), 1=Tex(2) -> Stride = 5
    vao->LinkAttrib(*vbo, 0, 3, GL_FLOAT, 5 * sizeof(float), (void*)0);
    vao->LinkAttrib(*vbo, 1, 2, GL_FLOAT, 5 * sizeof(float), (void*)(3 * sizeof(float)));

    vao->Unbind();
    vbo->Unbind();
    ebo->Unbind();
}