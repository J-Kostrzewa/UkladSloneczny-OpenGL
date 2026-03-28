#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <vector>
#include <cmath>
#include "shaderClass.h"
#include "VAO.h"
#include "VBO.h"
#include "EBO.h"
#include "stb_image.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "imgui.h"
#include "imgui_impl/imgui_impl_glfw.h"
#include "imgui_impl/imgui_impl_opengl3.h"

//Klasy Sceny
#include "Cylinder.h"
#include "Model.h"
#include "Node.h"
#include "SceneNodes.h"
#include "Orbit.h"

int windowWidth = 1920;
int windowHeight = 1080;
float aspectRatio = (float)windowWidth / (float)windowHeight;

// Startujemy z nachyleniem
float rotationX = 25.0f;
float rotationY = 0.0f;

float camDist = -500.0f;
float orbitSpeed = 0.25f;

// Funkcja ładowania tekstur
GLuint loadTexture(const char* path)
{
    GLuint textureID;
    glGenTextures(1, &textureID);

    int width, height, nrComponents;
    unsigned char* data = stbi_load(path, &width, &height, &nrComponents, 0);
    if (data)
    {
		// Określenie ilości kanałów
        GLenum format;
        if (nrComponents == 1) format = GL_RED;
        else if (nrComponents == 3) format = GL_RGB;
        else if (nrComponents == 4) format = GL_RGBA;

        glBindTexture(GL_TEXTURE_2D, textureID);
        glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);

		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT); // Powtarzanie tekstury przy wyjściu poza współrzędne
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR); // obiekt mniejszy niz tekstura (interpolacja między dwoma mipmapami)
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR); // obiekt większy niz tekstura (interpolacja liniowa)

        stbi_image_free(data);
    }
    else
    {
        std::cout << "Texture failed to load at path: " << path << std::endl;
        stbi_image_free(data);
    }
    return textureID;
}

struct CelestialBody {
    Node* pivot;      // Do kręcenia po orbicie (rok)
    Node* modelNode;  // Do kręcenia wokół własnej osi (dzień)
};

CelestialBody createPlanet(Node* parent,Node* visualObject ,Orbit* orbitRes, float axisTilt, float planetScale, float distance, float orbitInclination) {

    //Nachylenie orbity
    Node* orbitIncline = new Node();
    orbitIncline->rotation.z = orbitInclination;
    parent->addChild(orbitIncline);

	//Linia Orbity
    OrbitNode* orbitLine = new OrbitNode(orbitRes, glm::vec4(0.7f, 0.7f, 0.7f, 1.0f));
    orbitLine->scale = glm::vec3(distance);
    orbitIncline->addChild(orbitLine);

    //Pivot 
    Node* orbitPivot = new Node();
    orbitIncline->addChild(orbitPivot);

    //Węzeł Nachylenia Osi Obrotu planety
    Node* Tilt = new Node();
    Tilt->position = glm::vec3(distance, 0.0f, 0.0f); // pozycja na orbicie
    Tilt->rotation.z = axisTilt; // Stałe nachylenie osi
    orbitPivot->addChild(Tilt);

    //Planeta
    visualObject->position = glm::vec3(0.0f, 0.0f, 0.0f);
    visualObject->scale = glm::vec3(planetScale);
    Tilt->addChild(visualObject);

    return { orbitPivot, visualObject };

}

int main()
{
    // 1. Inicjalizacja
    if (!glfwInit()) return -1;
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);

    // Okno
    GLFWwindow* window = glfwCreateWindow(windowWidth, windowHeight, "Solar System", nullptr, nullptr);
    if (!window) { glfwTerminate(); return -1; }
    glfwMakeContextCurrent(window);
    gladLoadGL();
    glEnable(GL_DEPTH_TEST);
    glViewport(0, 0, windowWidth, windowHeight);

    //ImGui
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    ImGui::StyleColorsDark();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330");

    //Shadery
    Shader shaderProgram("res/shaders/basic.vert", "res/shaders/basic.frag");

    shaderProgram.Activate();
    glUniform1i(glGetUniformLocation(shaderProgram.ID, "diffTexture"), 0);
    
    //GRAF SCENY

    //ZASOBY 
    //Modele
    Model* sphereResource = new Model("res/models/earth/source/Earth/Earth.obj");
    Model* saturnResource = new Model("res/models/saturn/saturn.obj");

    //Tekstury
    unsigned int sunDiff = loadTexture("res/models/sun/source/sun.jpg");
    unsigned int mercuryDiff = loadTexture("res/models/mercury/source/enhancedcolor_over_completebasemap.jpg");
    unsigned int venusDiff = loadTexture("res/models/venus/source/venmap.jpg");
    unsigned int earthDiff = loadTexture("res/models/earth/source/Earth/Earth_Diffuse.jpg");
    unsigned int moonDiff = loadTexture("res/models/moon/source/moon.jpg");
    unsigned int marsDiff = loadTexture("res/models/mars/source/8k_mars.jpg");
    unsigned int jupiterDiff = loadTexture("res/models/jupiter/source/Jupiter.jpg");
    unsigned int saturnDiff = loadTexture("res/models/saturn/8k_saturn.jpg");
    unsigned int uranusDiff = loadTexture("res/models/uranus/source/Uranus.jpg");
    unsigned int neptuneDiff = loadTexture("res/models/neptune/source/neptune2k.jpg");

    //KORZEŃ
    Node* root = new Node();

    //--- SŁOŃCE --------------------------------------------------------------------------------------------------------------------
    ModelNode* sun = new ModelNode(sphereResource, sunDiff);
    sun->scale = glm::vec3(1.0f);
    root->addChild(sun);

    //--- MERKURY --------------------------------------------------------------------------------------------------------------------
    Orbit* mercuryOrbitResource = new Orbit(128);
    ModelNode* mercuryVisual = new ModelNode(sphereResource, mercuryDiff);
    CelestialBody mercury = createPlanet(sun, mercuryVisual, mercuryOrbitResource, 23.5f, 0.05f, 60.0f, 0.0f);
    
    //--- WENUS --------------------------------------------------------------------------------------------------------------------
    Orbit* venusOrbitResource = new Orbit(128);
    ModelNode* venusVisual = new ModelNode(sphereResource, venusDiff);
    CelestialBody venus = createPlanet(sun, venusVisual, venusOrbitResource, 30.5f, 0.08f, 140.0f, 0.0f);

    //--- WENUS KSIEZYC 1 --------------------------------------------------------------------------------------------------------------------
    Orbit* venusMoon1OrbitResource = new Orbit(128);
    ModelNode* venusMoon1Visual = new ModelNode(sphereResource, mercuryDiff, glm::vec4(0.761f, 0.761f, 0.725f, 1.0f));
    CelestialBody venusMoon1 = createPlanet(venusVisual, venusMoon1Visual, venusMoon1OrbitResource, -30.5f, 0.2f, 140.0f, 15.0f);

    //--- WENUS KSIEZYC 2 --------------------------------------------------------------------------------------------------------------------
    Orbit* venusMoon2OrbitResource = new Orbit(128);
    ModelNode* venusMoon2Visual = new ModelNode(sphereResource, mercuryDiff, glm::vec4(0.549f, 0.247f, 0.086f, 1.0f));
    CelestialBody venusMoon2 = createPlanet(venusVisual, venusMoon2Visual, venusMoon2OrbitResource, 40.5f, 0.25f, 140.0f, 10.0f);

    //--- ZIEMIA --------------------------------------------------------------------------------------------------------------------
    Cylinder* earthResource = new Cylinder(10.0f, 2.0f, 32);
    Orbit* earthOrbitResource = new Orbit(128);
    CylinderNode* earthVisual = new CylinderNode(earthResource, earthDiff);
    CelestialBody earth = createPlanet(sun, earthVisual, earthOrbitResource, 16.5f, 1.0f, 210.0f, 0.0f);

    //--- KSIĘŻYC --------------------------------------------------------------------------------------------------------------------
    Orbit* moonOrbitResource = new Orbit(128);
    ModelNode* moonVisual = new ModelNode(sphereResource, moonDiff);
    CelestialBody moon = createPlanet(earthVisual, moonVisual, moonOrbitResource, 43.5f, 0.05f, 20.0f, 15.0f);

    //--- PRAWDZIWE SLONCE --------------------------------------------------------------------------------------------------------------------
    Orbit* realSunOrbitResource = new Orbit(128);
    ModelNode* realSunVisual = new ModelNode(sphereResource, sunDiff);
    CelestialBody realSun = createPlanet(earthVisual, realSunVisual, realSunOrbitResource, 33.5f, 0.07f, 25.0f, -15.0f);

    //--- MARS --------------------------------------------------------------------------------------------------------------------
    Orbit* marsOrbitResource = new Orbit(128);
    ModelNode* marsVisual = new ModelNode(sphereResource, marsDiff);
    CelestialBody mars = createPlanet(sun, marsVisual, marsOrbitResource, 12.5f, 0.2f, 300.0f, 0.0f);

    //--- JOWISZ --------------------------------------------------------------------------------------------------------------------
    Orbit* jupiterOrbitResource = new Orbit(128);
    ModelNode* jupiterVisual = new ModelNode(sphereResource, jupiterDiff, glm::vec4(0.859f, 0.565f, 0.2f, 1.0f));
    CelestialBody jupiter = createPlanet(sun, jupiterVisual, jupiterOrbitResource, 37.5f, 0.6f, 400.0f, 0.0f);

    //--- JOWISZ KSIEZYC1 --------------------------------------------------------------------------------------------------------------------
    Orbit* jupiterMoon1OrbitResource = new Orbit(128);
    ModelNode* jupiterMoon1Visual = new ModelNode(sphereResource, moonDiff, glm::vec4(0.123f, 0.78f, 0.4f, 1.0f));
    CelestialBody jupiterMoon1 = createPlanet(jupiterVisual, jupiterMoon1Visual, jupiterMoon1OrbitResource, 37.5f, 0.1f, 50.0f, 15.0f);

    //--- JOWISZ KSIEZYC2 --------------------------------------------------------------------------------------------------------------------
    Orbit* jupiterMoon2OrbitResource = new Orbit(128);
    ModelNode* jupiterMoon2Visual = new ModelNode(sphereResource, jupiterDiff, glm::vec4(0.723f, 0.78f, 0.4f, 1.0f));
    CelestialBody jupiterMoon2 = createPlanet(jupiterVisual, jupiterMoon2Visual, jupiterMoon2OrbitResource, 37.5f, 0.1f, 75.0f, -15.0f);

    //--- JOWISZ KSIEZYC3 --------------------------------------------------------------------------------------------------------------------
    Orbit* jupiterMoon3OrbitResource = new Orbit(128);
    ModelNode* jupiterMoon3Visual = new ModelNode(sphereResource, uranusDiff, glm::vec4(0.34f, 0.21f, 0.8f, 1.0f));
    CelestialBody jupiterMoon3 = createPlanet(jupiterVisual, jupiterMoon3Visual, jupiterMoon3OrbitResource, 37.5f, 0.1f, 100.0f, 30.0f);

    //--- SATURN --------------------------------------------------------------------------------------------------------------------
    Orbit* saturnOrbitResource = new Orbit(128);
    ModelNode* saturnVisual = new ModelNode(saturnResource, saturnDiff);
    CelestialBody saturn = createPlanet(sun, saturnVisual, saturnOrbitResource, 28.5f, 10.0f, 500.0f, 0.0f);

    //--- URAN --------------------------------------------------------------------------------------------------------------------
    Orbit* uranusOrbitResource = new Orbit(128);
    ModelNode* uranusVisual = new ModelNode(sphereResource, uranusDiff);
    CelestialBody uranus = createPlanet(sun, uranusVisual, uranusOrbitResource, 15.5f, 0.4f, 560.0f, 0.0f);

    //--- NEPTUN --------------------------------------------------------------------------------------------------------------------
    Orbit* neptuneOrbitResource = new Orbit(128);
    ModelNode* neptuneVisual = new ModelNode(sphereResource, neptuneDiff);
    CelestialBody neptune = createPlanet(sun, neptuneVisual, neptuneOrbitResource, 19.5f, 0.35f, 600.0f, 0.0f);

	// Zmienne sterujące
    bool wireframeMode = false;
    int cylinderSegments = 32;

    // Pętla główna
    while (!glfwWindowShouldClose(window))
    {
        //Obsługa zdarzen systemowych
        glfwPollEvents();
        glClearColor(0.05f, 0.05f, 0.08f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        shaderProgram.Activate();

        //MACIERZE

		//Macierz projekcji
        glm::mat4 proj = glm::perspective(glm::radians(45.0f), aspectRatio, 0.1f, 10000.0f);
        glUniformMatrix4fv(glGetUniformLocation(shaderProgram.ID, "projection"), 1, GL_FALSE, glm::value_ptr(proj));

        //Macierz widoku
        glm::mat4 view = glm::mat4(1.0f);
        view = glm::translate(view, glm::vec3(0.0f, 0.0f, camDist));
        glUniformMatrix4fv(glGetUniformLocation(shaderProgram.ID, "view"), 1, GL_FALSE, glm::value_ptr(view));

        //Tryb wireframe
        if (wireframeMode) glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
        else glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

        //ANIMACJA
        //Orbity - ROK
        float deltaTime = 0.016f;
        
        mercury.pivot->rotation.y += 10.0f * deltaTime * orbitSpeed;
        venus.pivot->rotation.y += 7.5f * deltaTime * orbitSpeed;

        venusMoon1.pivot->rotation.y += 40.0f * deltaTime * orbitSpeed;
        venusMoon2.pivot->rotation.y += 60.0f * deltaTime * orbitSpeed;

        earth.pivot->rotation.y += 5.0f * deltaTime * orbitSpeed;

        moon.pivot->rotation.y += 30.0f * deltaTime * orbitSpeed;
        realSun.pivot->rotation.y += 33.0f * deltaTime * orbitSpeed;

        mars.pivot->rotation.y += 4.0f * deltaTime * orbitSpeed;
        jupiter.pivot->rotation.y += 3.0f * deltaTime * orbitSpeed;

        jupiterMoon1.pivot->rotation.y += 15.0f * deltaTime * orbitSpeed;
        jupiterMoon2.pivot->rotation.y += 20.0f * deltaTime * orbitSpeed;
        jupiterMoon3.pivot->rotation.y += 12.0f * deltaTime * orbitSpeed;

        saturn.pivot->rotation.y += 3.5f * deltaTime * orbitSpeed;
        uranus.pivot->rotation.y += 2.0f * deltaTime * orbitSpeed;
        neptune.pivot->rotation.y += 1.0f * deltaTime * orbitSpeed;

		//Obroty wokół własnej osi - DZIEN

        mercury.modelNode->rotation.y += 30.0f * deltaTime * orbitSpeed;
        venus.modelNode->rotation.y += 25.0f * deltaTime * orbitSpeed;

        venusMoon1.modelNode->rotation.y += 70.0f * deltaTime * orbitSpeed;
        venusMoon2.modelNode->rotation.y += 90.0f * deltaTime * orbitSpeed;

        earth.modelNode->rotation.y += 20.0f * deltaTime * orbitSpeed;

        moon.modelNode->rotation.y += 50.0f * deltaTime * orbitSpeed;
        realSun.modelNode->rotation.y += 30.0f * deltaTime * orbitSpeed;

        mars.modelNode->rotation.y += 15.0f * deltaTime * orbitSpeed;
        jupiter.modelNode->rotation.y -= 10.0f * deltaTime * orbitSpeed;

        jupiterMoon1.modelNode->rotation.y += 33.0f * deltaTime * orbitSpeed;
        jupiterMoon2.modelNode->rotation.y += 44.0f * deltaTime * orbitSpeed;
        jupiterMoon3.modelNode->rotation.y += 55.0f * deltaTime * orbitSpeed;

        saturn.modelNode->rotation.y += 5.0f * deltaTime * orbitSpeed;
        uranus.modelNode->rotation.y += 2.5f * deltaTime * orbitSpeed;
        neptune.modelNode->rotation.y += 1.5f * deltaTime * orbitSpeed;


        //Sterowanie całym układem
        root->rotation.y = rotationY;
        root->rotation.x = rotationX; 

        //RYSOWANIE
        root->update(glm::mat4(1.0f));

        root->draw(shaderProgram);

        //GUI
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        ImGui::Begin("Ustawienia Układu");
        ImGui::Checkbox("Tryb Wireframe", &wireframeMode);
        ImGui::SliderFloat("Zoom", &camDist, -1500.0f, -50.0f);
        ImGui::SliderFloat("Obrót X", &rotationX, -90.0f, 90.0f);
        ImGui::SliderFloat("Obrót Y", &rotationY, -180.0f, 180.0f);
        ImGui::SliderFloat("Predkosc", &orbitSpeed, 0.0f, 1.0f);

        if (ImGui::SliderInt("LOD Walców", &cylinderSegments, 3, 64)) {
            earthResource->regenerate(cylinderSegments);
        }

        ImGui::End();
        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glfwSwapBuffers(window);
    }

    // Sprzątanie
    delete root;
    delete earthResource;
    delete sphereResource;
    delete earthOrbitResource;

    shaderProgram.Delete();
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}