#include <iostream>
#include <fstream>
#include <vector>


// THIS IS OPTIONAL AND NOT REQUIRED, ONLY USE THIS IF YOU DON'T WANT GLAD TO INCLUDE windows.h
// GLAD will include windows.h for APIENTRY if it was not previously defined.
// Make sure you have the correct definition for APIENTRY for platforms which define _WIN32 but don't use __stdcall
#ifdef _WIN32
    #define APIENTRY __stdcall
#endif

// GLAD
#include <glad/glad.h>

// confirm that GLAD didn't include windows.h
#ifdef _WINDOWS_
    #error windows.h was included!
#endif

// GLFW
#include <GLFW/glfw3.h>

//glm
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtx/string_cast.hpp>

#include <random>
#include <vector>
#include <memory>
#include "camera.h"
#include "shader.h"
#include "Light.h"
#include "Box.h"
#include "Sphere.h"
#include "DragForce.h"
#include <PhysicsEngine/Physics/Gravity.h>
#include <PhysicsEngine/Physics/Material.h>
#include <PhysicsEngine/Model.h>
#include <PhysicsEngine/PhysicsEngine.h>

double oldTime = 0.0;

// Function prototypes
void mouse_callback(GLFWwindow* window, double xpos, double ypos);
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset);
void processInput(GLFWwindow *window);


void display();

// Window dimensions
const GLuint WIDTH = 1280, HEIGHT = 720;

// camera
Camera camera(glm::vec3(0.0f, 5.0f, 15.0f));
float lastX = WIDTH / 2.0f;
float lastY = HEIGHT / 2.0f;
bool firstMouse = true;

// timing
float deltaTime = 0.0f;	// time between current frame and last frame
float lastFrame = 0.0f;

Kepler3D::PhysicsEngine engine;
std::vector<Box> objects;
std::vector<Sphere> objects2;
Kepler3D::u32 metalMaterial;
Kepler3D::u32 rubberMaterial;
Kepler3D::Gravity gravity(-9.8f);
DragForce dragForce(2.f);
bool debugView = false;
bool paused = false;

Light sceneLight;

void initLight() {
    sceneLight.direction = glm::vec3(-0.2f, -1.0f, -0.3f);
    sceneLight.ambient = glm::vec3(0.2f, 0.2f, 0.2f);
    sceneLight.diffuse = glm::vec3(0.5f, 0.5f, 0.5f);
    sceneLight.specular = glm::vec3(1.0f, 1.0f, 1.0f);
}

void createMaterials() {
    Kepler3D::Model* model = engine.getModel();
    Kepler3D::Material metal(2.0f, 0.2f, 0.2f, 0.95f);
    metal.setDensity(2.0f);
    metal.setFriction(0.9f);
    metal.setRestitution(0.05f);
    metal.setDamping(0.95f);
    metalMaterial = model->insertMaterial(metal);

    Kepler3D::Material rubber(0.8f, 0.1f, 0.95f, 0.999f);
    rubber.setDensity(0.8f);
    rubber.setFriction(0.1f);
    rubber.setRestitution(0.8f);
    rubber.setDamping(0.999f);
    rubberMaterial = model->insertMaterial(rubber);
}

void createStaticEnviroment() {
    glm::vec4 white(1.f, 1.f, 1.f, 1.f);
    Kepler3D::Transform mainBaseShapeT;
    mainBaseShapeT.position = Kepler3D::Vector3(0.f, 0.f, 0.f);
    mainBaseShapeT.rotation = Kepler3D::Quaternion(0.f, 0.f, 0.f, 1.f);
    mainBaseShapeT.scale = Kepler3D::Vector3(1.f, 1.f, 1.f);
    Kepler3D::Transform mainBaseT = mainBaseShapeT;
    mainBaseT.position = Kepler3D::Vector3(0.f, -2.5f, 0.f);
    objects.emplace_back(engine, metalMaterial, mainBaseShapeT, mainBaseT, 500.0f, 5.0f, 500.0f, true, white);

    Kepler3D::Transform doodad1ShapeT = mainBaseShapeT;
    doodad1ShapeT.rotation = Kepler3D::Quaternion::fromEulerAngles(0.f, 0.f, 3.1415f*0.125f);
    Kepler3D::Transform doodad1T = mainBaseShapeT;
    doodad1T.position = Kepler3D::Vector3(-5.f, 1.f, 0.f);
    objects.emplace_back(engine, metalMaterial, doodad1ShapeT, doodad1T, 10.0f, 2.0f, 5.0f, true, white);

    Kepler3D::Transform doodad7ShapeT = mainBaseShapeT;
    doodad7ShapeT.rotation = Kepler3D::Quaternion::fromEulerAngles(0.f, 0.f, -3.1415f*0.125f);
    Kepler3D::Transform doodad7T = mainBaseShapeT;
    doodad7T.position = Kepler3D::Vector3(5.f, 1.f, 0.f);
    objects.emplace_back(engine, metalMaterial, doodad7ShapeT, doodad7T, 10.0f, 2.0f, 5.0f, true, white);

    Kepler3D::Transform doodad2ShapeT = mainBaseShapeT;
    doodad2ShapeT.scale = Kepler3D::Vector3(2.f, 1.f, 1.f);
    Kepler3D::Transform doodad2T = mainBaseShapeT;
    doodad2T.position = Kepler3D::Vector3(3.f, 0.f, 5.f);
    objects2.emplace_back(engine, metalMaterial, doodad2ShapeT, doodad2T, 1.5f, true, white);

    Kepler3D::Transform doodad3ShapeT = mainBaseShapeT;
    Kepler3D::Transform doodad3T = mainBaseShapeT;
    doodad3T.position = Kepler3D::Vector3(-20.f, 0.f, 0.f);
    objects.emplace_back(engine, metalMaterial, doodad3ShapeT, doodad3T, 2.0f, 15.0f, 40.0f, true, white);

    Kepler3D::Transform doodad4ShapeT = mainBaseShapeT;
    Kepler3D::Transform doodad4T = mainBaseShapeT;
    doodad4T.position = Kepler3D::Vector3(20.f, 0.f, 0.f);
    objects.emplace_back(engine, metalMaterial, doodad4ShapeT, doodad4T, 2.0f, 15.0f, 40.0f, true, white);

    Kepler3D::Transform doodad5ShapeT = mainBaseShapeT;
    Kepler3D::Transform doodad5T = mainBaseShapeT;
    doodad5T.position = Kepler3D::Vector3(0.f, 0.f, -20.f);
    objects.emplace_back(engine, metalMaterial, doodad5ShapeT, doodad5T, 40.0f, 15.0f, 2.0f, true, white);

    Kepler3D::Transform doodad6ShapeT = mainBaseShapeT;
    Kepler3D::Transform doodad6T = mainBaseShapeT;
    doodad6T.position = Kepler3D::Vector3(0.f, 0.f, 20.f);
    objects.emplace_back(engine, metalMaterial, doodad6ShapeT, doodad6T, 40.0f, 15.0f, 2.0f, true, white);
}


std::random_device rd;  // Will be used to obtain a seed for the random number engine
std::mt19937 gen(rd()); // Standard mersenne_twister_engine seeded with rd()

void createRandomObject() {
    std::uniform_real_distribution<> dis(25.0f, 75.0f);
    std::uniform_int_distribution<> dis2(0, 3);
    glm::vec4 pink(1.f, 0.5f, 0.5f, 1.f);
    glm::vec4 gray(0.5f, 0.5f, 0.5f, 1.f);
    glm::vec4* pickedColor;
    Kepler3D::u32* pickedMaterial;
    if (dis2(gen) > 1) {
        pickedColor = &pink;
        pickedMaterial = &rubberMaterial;
    } else {
        pickedColor = &gray;
        pickedMaterial = &metalMaterial;
    }
    Kepler3D::Transform mainBaseShapeT;
    mainBaseShapeT.position = Kepler3D::Vector3(0.f, 0.f, 0.f);
    mainBaseShapeT.rotation = Kepler3D::Quaternion(0.f, 0.f, 0.f, 1.f);
    float x = dis(gen)*0.01f + 0.5f;
    float y = dis(gen)*0.01f + 0.5f;
    float z = dis(gen)*0.01f + 0.5f;
    mainBaseShapeT.scale = Kepler3D::Vector3(x, y, z);
    //mainBaseShapeT.scale = Kepler3D::Vector3(1.f, 1.f, 1.f);
    Kepler3D::Transform mainBaseT = mainBaseShapeT;
    mainBaseT.position = Kepler3D::Vector3((dis(gen) - 50.f)*0.1f, 12.f, (dis(gen) - 50.f)*0.1f);
    //if (dis2(gen) > 1) {
        //objects.emplace_back(engine, *pickedMaterial, mainBaseShapeT, mainBaseT, 1.0f, 1.0f, 1.0f, false, *pickedColor);
    //} else {
        objects2.emplace_back(engine, *pickedMaterial, mainBaseShapeT, mainBaseT, dis(gen)*0.02f, false, *pickedColor);
    //}
}

// The MAIN function, from here we start the application and run the game loop
int main()
{
    GLFWwindow* window;
    std::cout << "Starting GLFW context, OpenGL 3.3" << std::endl;
    // Init GLFW
    glfwInit();
    // Set all the required options for GLFW
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_RESIZABLE, GL_FALSE);

    window = glfwCreateWindow(WIDTH, HEIGHT, "Colisionador", NULL, NULL);

    glfwMakeContextCurrent(window);
    if (window == NULL)
    {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    gladLoadGLLoader((GLADloadproc) glfwGetProcAddress);

    // Set the required callback functions
    //glfwSetKeyCallback(window, key_callback);
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetScrollCallback(window, scroll_callback);

    // tell GLFW to capture our mouse
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    glfwSetWindowAspectRatio(window, 1, 1);
    // Define the viewport dimensions
    glViewport(0, 0, WIDTH, HEIGHT);
    glfwSwapInterval(1);

    glEnable(GL_DEPTH_TEST);
    //glPolygonMode( GL_FRONT_AND_BACK, GL_POINTS );
    glCullFace(GL_BACK);

    objects.clear();
    objects.reserve(16);
    objects2.clear();
    objects2.reserve(16);

    engine.start();
    createMaterials();
    createStaticEnviroment();
    initLight();
    engine.getModel()->insertGlobalForce(&gravity);
    //engine.getModel()->insertGlobalForce(&dragForce);

    glfwSetTime( 0.0 );
    static float accumTime = 0.0f;

    // Game loop
    while (true)
    {
        /* Timing */
        float currentFrame = glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        if (!paused) {
            accumTime += deltaTime;
            if (accumTime > 2.0f) {
                accumTime = 0.0f;
                createRandomObject();
            }
            engine.step(deltaTime);
        }

        processInput(window);
        /* Draw one frame */
        display();

        /* Swap buffers */
        glfwSwapBuffers(window);
        glfwPollEvents();

        /* Check if we are still running */
        if (glfwWindowShouldClose(window))
            break;
    }
}

void display() {

    glm::mat4 projection = glm::perspective(glm::radians(camera.Zoom), (float)WIDTH / (float)HEIGHT, 0.1f, 100.0f);
    glm::mat4 view = camera.GetViewMatrix();
    glm::mat4 identity = glm::mat4();

    glClear( GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT );
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);



    glPolygonMode( GL_FRONT_AND_BACK, GL_LINE );

    for (auto& sphere : objects2) {
        sphere.render(engine, projection, view, sceneLight, debugView);
    }

    glPolygonMode( GL_FRONT_AND_BACK, GL_FILL );
    for (auto& box : objects) {
        box.render(engine, projection, view, sceneLight, debugView);
    }

    if (debugView) {
        glPolygonMode( GL_FRONT_AND_BACK, GL_LINE );

        for (auto& sphere : objects2) {
            sphere.renderBoundingBox(engine, projection, view, sceneLight);
        }

        for (auto& box : objects) {
            box.renderBoundingBox(engine, projection, view, sceneLight);
        }
    }

    glFlush();
}

// process all input: query GLFW whether relevant keys are pressed/released this frame and react accordingly
// ---------------------------------------------------------------------------------------------------------
void processInput(GLFWwindow *window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        camera.ProcessKeyboard(FORWARD, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        camera.ProcessKeyboard(BACKWARD, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        camera.ProcessKeyboard(LEFT, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        camera.ProcessKeyboard(RIGHT, deltaTime);

    if (glfwGetKey(window, GLFW_KEY_O) == GLFW_PRESS)
        debugView = !debugView;

    if (glfwGetKey(window, GLFW_KEY_P) == GLFW_PRESS)
        paused = !paused;
}

// glfw: whenever the mouse moves, this callback is called
// -------------------------------------------------------
void mouse_callback(GLFWwindow* window, double xpos, double ypos)
{
    if (firstMouse)
    {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }

    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos; // reversed since y-coordinates go from bottom to top

    lastX = xpos;
    lastY = ypos;

    camera.ProcessMouseMovement(xoffset, yoffset);
}

// glfw: whenever the mouse scroll wheel scrolls, this callback is called
// ----------------------------------------------------------------------
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset)
{
    camera.ProcessMouseScroll(yoffset);
}
