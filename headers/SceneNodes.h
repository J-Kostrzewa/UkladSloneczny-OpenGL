#pragma once
#include "Node.h"
#include "Model.h"
#include "Orbit.h"
#include "Cylinder.h"
#include <glm/gtc/type_ptr.hpp>

// Model z assimp
class ModelNode : public Node {
public:
    Model* model;
	unsigned int textureID;
    glm::vec4 tint;

    ModelNode(Model* m, unsigned int tex, glm::vec4 t = glm::vec4(1.0f)) : model(m), textureID(tex), tint(t) {}

    void draw(Shader& shader) override {
		//Wys³anie macierzy obliczonej wêz³¹ do shadera
        glUniformMatrix4fv(glGetUniformLocation(shader.ID, "model"), 1, GL_FALSE, glm::value_ptr(globalTransform));

        // Kolor
        glUniform4f(glGetUniformLocation(shader.ID, "tintColor"), tint.r, tint.g, tint.b, tint.a);

		//Bindowanie tekstury
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, textureID);

        //Rysowanie modelu
        if (model) model->Draw(shader);

        glUniform4f(glGetUniformLocation(shader.ID, "tintColor"), 1.0f, 1.0f, 1.0f, 1.0f);

        //Rysowanie dzieci
        Node::draw(shader);
    }
};

//Walec
class CylinderNode : public Node {
public:
    Cylinder* cylinder;
    unsigned int textureID;
    glm::vec4 tint;

    CylinderNode(Cylinder* c, unsigned int tex, glm::vec4 t = glm::vec4(1.0f)) : cylinder(c), textureID(tex), tint(t) {}

    void draw(Shader& shader) override {
		// Wys³anie macierzy obliczonej wêz³a do shadera
        glUniformMatrix4fv(glGetUniformLocation(shader.ID, "model"), 1, GL_FALSE, glm::value_ptr(globalTransform));

        // Kolor
        glUniform4f(glGetUniformLocation(shader.ID, "tintColor"), tint.r, tint.g, tint.b, tint.a);

		// Bindowanie tekstury
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, textureID);

        //Rysowanie cylindra
        if (cylinder) cylinder->Draw(shader);

        glUniform4f(glGetUniformLocation(shader.ID, "tintColor"), 1.0f, 1.0f, 1.0f, 1.0f);

        //Rysowanie dzieci
        Node::draw(shader);
    }
};

//Orbita
class OrbitNode : public Node {
public:
    Orbit* orbit;
    glm::vec4 color;

    OrbitNode(Orbit* o, glm::vec4 c = glm::vec4(1.0f)) : orbit(o), color(c) {}

    void draw(Shader& shader) override {
        // Wys³anie macierzy obliczonej wêz³a do shadera
        glUniformMatrix4fv(glGetUniformLocation(shader.ID, "model"), 1, GL_FALSE, glm::value_ptr(globalTransform));
		// Wys³anie koloru orbity
        glUniform4f(glGetUniformLocation(shader.ID, "overrideColor"), color.r, color.g, color.b, color.a);

		// Rysowanie orbity
        if (orbit) orbit->Draw(shader);

		//Wy³¹czenie nadpisywania koloru
        glUniform4f(glGetUniformLocation(shader.ID, "overrideColor"), 0.0f, 0.0f, 0.0f, 0.0f);

        // Ewentualne Dzieci
        Node::draw(shader);
    }
};