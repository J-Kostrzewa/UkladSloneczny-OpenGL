#include "Node.h"
#include <glm/gtc/matrix_transform.hpp>

Node::Node() {
    position = glm::vec3(0.0f);
    rotation = glm::vec3(0.0f);
    scale = glm::vec3(1.0f);
    parent = nullptr;
    globalTransform = glm::mat4(1.0f);
}

Node::~Node() {
    // Kaskadowe usuwanie dzieci.
    for (Node* child : children) {
        delete child;
    }
}

void Node::addChild(Node* child) {
    child->parent = this;
    children.push_back(child);
}

void Node::update(const glm::mat4& parentGlobalTransform, bool dirty) {
    //Obliczamy macierz lokaln¹ 
    glm::mat4 localTransform = glm::mat4(1.0f);

    //Pozycja
    localTransform = glm::translate(localTransform, position);

    //Obrót
    if (rotation.x != 0.0f) localTransform = glm::rotate(localTransform, glm::radians(rotation.x), glm::vec3(1.0f, 0.0f, 0.0f));
    if (rotation.y != 0.0f) localTransform = glm::rotate(localTransform, glm::radians(rotation.y), glm::vec3(0.0f, 1.0f, 0.0f));
    if (rotation.z != 0.0f) localTransform = glm::rotate(localTransform, glm::radians(rotation.z), glm::vec3(0.0f, 0.0f, 1.0f));

    //Skala
    localTransform = glm::scale(localTransform, scale);

    if (inheritRotation) {
        //Mno¿ymy przez macierz rodzica, aby uzyskaæ pozycjê w œwiecie
        globalTransform = parentGlobalTransform * localTransform;
    }
    else
    {
        //Wyci¹gamy pozycjê rodzica (4. kolumna)
        glm::vec3 parentPos = glm::vec3(parentGlobalTransform[3]);

        //Wyci¹gamy skalê rodzica (d³ugoœæ wektorów osi X, Y, Z)
        float sX = glm::length(glm::vec3(parentGlobalTransform[0]));
        float sY = glm::length(glm::vec3(parentGlobalTransform[1]));
        float sZ = glm::length(glm::vec3(parentGlobalTransform[2]));
        glm::vec3 parentScale = glm::vec3(sX, sY, sZ);

		//Macierz rodzica bez rotacji
        glm::mat4 parentMatrix = glm::mat4(1.0f);
        parentMatrix = glm::translate(parentMatrix, parentPos); 
        parentMatrix = glm::scale(parentMatrix, parentScale);   

        globalTransform = parentMatrix * localTransform;
    }
    

    //Aktualizujemy dzieci
    for (Node* child : children) {
        child->update(globalTransform, dirty);
    }
}

void Node::draw(Shader& shader) {
	// Bazowy Node nic nie rysuje wiec przekazuje rysowanie dzieciom
    for (Node* child : children) {
        child->draw(shader);
    }
}