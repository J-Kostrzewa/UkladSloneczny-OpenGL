#pragma once

#include <vector>
#include <glm/glm.hpp>
#include "shaderClass.h"

class Node {
public:
    // Transformacje lokalne
    glm::vec3 position;
    glm::vec3 rotation;
    glm::vec3 scale;

	bool inheritRotation = true;

    // Relacje drzewa
    Node* parent;
    std::vector<Node*> children;

    // Obliczona macierz œwiata (wynik mno¿enia macierzy rodziców)
    glm::mat4 globalTransform;

    Node();
    virtual ~Node();

    // Zarz¹dzanie drzewem
    void addChild(Node* child);

    // G³ówna logika (aktualizacja macierzy)
    // parentGlobalTransform: macierz rodzica 
    void update(const glm::mat4& parentGlobalTransform, bool dirty = false);

    // Rysowanie - bazowy Node tylko przekazuje rysowanie dzieciom
    virtual void draw(Shader& shader);
};