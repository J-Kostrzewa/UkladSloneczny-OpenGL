#pragma once

#include <glad/glad.h> 
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

#include <string>
#include <vector>
#include "ShaderClass.h"
#include "VAO.h"
#include "VBO.h"
#include "EBO.h"

// MESH - klasa pomocnicza przechowuj¹ca siatkê (jeden model moze miec wiele siatek)
class Mesh {
public:
    std::vector<float> vertices;
    std::vector<unsigned int> indices;
    VAO* vao;
    VBO* vbo;
    EBO* ebo;

    Mesh(std::vector<float>& verts, std::vector<unsigned int>& inds);
    void Draw(Shader& shader);
    void Delete();
};

// MODEL
class Model {
public:
    std::vector<Mesh*> meshes;

    // Konstruktor
    Model(std::string path);
    ~Model();

    // Rysowanie dla Grafu Sceny (macierz ustawia Node)
    void Draw(Shader& shader);

    // Rysowanie Samodzielne (ustawia macierz)
    void Draw(Shader& shader, glm::vec3 position, glm::vec3 rotation, glm::vec3 scale);

private:
    void loadModel(std::string path);
    void processNode(aiNode* node, const aiScene* scene);
    Mesh* processMesh(aiMesh* mesh, const aiScene* scene);
};