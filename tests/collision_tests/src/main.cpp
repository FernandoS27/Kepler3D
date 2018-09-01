#include <fstream>
#include <iostream>
#include <vector>

// THIS IS OPTIONAL AND NOT REQUIRED, ONLY USE THIS IF YOU DON'T WANT GLAD TO INCLUDE windows.h
// GLAD will include windows.h for APIENTRY if it was not previously defined.
// Make sure you have the correct definition for APIENTRY for platforms which define _WIN32 but
// don't use __stdcall
#ifdef _WIN32
#define APIENTRY __stdcall
#endif

// GLAD
#include <glad/glad.h>

// confirm that GLAD didn't include windows.h
#ifdef _WINDOWS_
#error windows.h was included!
#endif

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtx/string_cast.hpp>

// GLFW
#include <GLFW/glfw3.h>

#include <memory>
#include <PhysicsEngine/Collision/MPRCollider.h>
#include <PhysicsEngine/Physics/Material.h>
#include "box_figure.h"
#include "camera.h"
#include "cylinder_figure.h"
#include "physical_figure.h"
#include "shader.h"
#include "sphere_figure.h"

double time = 0.0;
double oldTime = 0.0;

// Function prototypes
void mouse_callback(GLFWwindow* window, double xpos, double ypos);
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset);
void processInput(GLFWwindow* window);

void display();

// Window dimensions
const GLuint WIDTH = 1280, HEIGHT = 720;

// camera
Camera camera(glm::vec3(0.0f, 0.0f, 5.0f));
float lastX = WIDTH / 2.0f;
float lastY = HEIGHT / 2.0f;
bool firstMouse = true;

Kepler3D::Material mat(1.0f, 0.5f, 0.5f, 0.95f);

std::unique_ptr<PhysicalFigure> figure1;
std::unique_ptr<PhysicalFigure> figure2;
std::unique_ptr<PhysicalFigure> figure3;
std::unique_ptr<PhysicalFigure> figure4;

PhysicalFigure* selected;
// timing
float deltaTime = 0.0f; // time between current frame and last frame
float lastFrame = 0.0f;

float points[] = {0.f, 0.f, 0.f, 0.f};

// The MAIN function, from here we start the application and run the game loop
int main() {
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
    if (window == NULL) {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);

    // Set the required callback functions
    // glfwSetKeyCallback(window, key_callback);
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetScrollCallback(window, scroll_callback);

    // tell GLFW to capture our mouse
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    glfwSetWindowAspectRatio(window, 1, 1);
    // Define the viewport dimensions
    glViewport(0, 0, WIDTH, HEIGHT);
    glfwSwapInterval(1);

    glEnable(GL_DEPTH_TEST);
    glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

    figure1 = std::make_unique<SphereFigure>(&mat, 0.5, glm::vec3(0.0, -0.25, 0.0));
    figure2 = std::make_unique<BoxFigure>(&mat, 1.5, 0.75, 1.1, glm::vec3(1.0, 0.25, 0.0));
    figure3 = std::make_unique<CylinderFigure>(&mat, 0.5, 1.0, glm::vec3(-1.0, 0.0, 0.0));

    selected = figure1.get();

    // Create VAO

    GLuint vbo;
    glGenBuffers(1, &vbo);

    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(points), points, GL_STATIC_DRAW);

    GLuint vao;
    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);

    // Specify layout of point data
    GLint posAttrib = 0;
    glVertexAttribPointer(posAttrib, 4, GL_FLOAT, GL_FALSE, 0, 0);
    glEnableVertexAttribArray(posAttrib);

    glfwSetTime(0.0);

    // Game loop
    while (true) {
        /* Timing */
        float currentFrame = glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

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
    Kepler3D::MPRCollider collider;

    glm::mat4 projection =
        glm::perspective(glm::radians(camera.Zoom), (float)WIDTH / (float)HEIGHT, 0.1f, 100.0f);
    glm::mat4 view = camera.GetViewMatrix();
    glm::mat4 identity = glm::mat4();

    figure1->obj.updateDerived();
    figure2->obj.updateDerived();
    figure3->obj.updateDerived();

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

    Kepler3D::real depth;
    Kepler3D::Vector3 direction;
    Kepler3D::Vector3 position;
    bool f1c = false, f2c = false, f3c = false, f4c = false;
    bool b1c = false, b2c = false, b3c = false, b4c = false;

    if (figure1->obj.getBoundingBox().intersects(figure2->obj.getBoundingBox())) {
        b1c = true;
        b2c = true;
        if (collider.penetration(figure1->obj, figure2->obj, depth, direction, position)) {
            f1c = true;
            f2c = true;
        }
    }
    std::cout << std::endl;
    std::cout << "Collision data: " << std::endl;
    std::cout << depth << std::endl;
    std::cout << direction << std::endl;
    std::cout << position << std::endl;

    if (figure1->obj.getBoundingBox().intersects(figure3->obj.getBoundingBox())) {
        b1c = true;
        b3c = true;
        if (collider.collide(figure1->obj, figure3->obj)) {
            f1c = true;
            f3c = true;
        }
    }

    if (figure2->obj.getBoundingBox().intersects(figure3->obj.getBoundingBox())) {
        b2c = true;
        b3c = true;
        if (collider.collide(figure2->obj, figure3->obj)) {
            f2c = true;
            f3c = true;
        }
    }

    if (b1c) {
        if (f1c)
            figure1->changeColor(glm::vec4(1.0f, 0.0f, 0.0f, 1.0f));
        else
            figure1->changeColor(glm::vec4(1.0f, 0.5f, 0.0f, 1.0f));
    } else
        figure1->changeColor(glm::vec4(0.0f, 0.5f, 1.0f, 1.0f));

    if (b2c) {
        if (f2c)
            figure2->changeColor(glm::vec4(1.0f, 0.0f, 0.0f, 1.0f));
        else
            figure2->changeColor(glm::vec4(1.0f, 0.5f, 0.0f, 1.0f));
    } else
        figure2->changeColor(glm::vec4(0.0f, 0.5f, 1.0f, 1.0f));

    if (b3c) {
        if (f3c)
            figure3->changeColor(glm::vec4(1.0f, 0.0f, 0.0f, 1.0f));
        else
            figure3->changeColor(glm::vec4(1.0f, 0.5f, 0.0f, 1.0f));
    } else
        figure3->changeColor(glm::vec4(0.0f, 0.5f, 1.0f, 1.0f));

    figure1->renderBounds(projection, view);
    figure2->renderBounds(projection, view);
    figure3->renderBounds(projection, view);

    figure1->render(projection, view);
    figure2->render(projection, view);
    figure3->render(projection, view);

    glFlush();
}

// process all input: query GLFW whether relevant keys are pressed/released this frame and react
// accordingly
// ---------------------------------------------------------------------------------------------------------
void processInput(GLFWwindow* window) {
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

    if (glfwGetKey(window, GLFW_KEY_1) == GLFW_PRESS)
        selected = figure1.get();
    if (glfwGetKey(window, GLFW_KEY_2) == GLFW_PRESS)
        selected = figure2.get();
    if (glfwGetKey(window, GLFW_KEY_3) == GLFW_PRESS)
        selected = figure3.get();

    static float angleX = 0.f, angleY = 0.f, angleZ = 0.f;
    if (glfwGetKey(window, GLFW_KEY_Z) == GLFW_PRESS) {
        angleX += 3.14159 * deltaTime;
        selected->rotate(glm::vec3(angleX, angleY, angleZ));
    }
    if (glfwGetKey(window, GLFW_KEY_X) == GLFW_PRESS) {
        angleX -= 3.14159 * deltaTime;
        selected->rotate(glm::vec3(angleX, angleY, angleZ));
    }

    if (glfwGetKey(window, GLFW_KEY_C) == GLFW_PRESS) {
        angleY += 3.14159 * deltaTime;
        selected->rotate(glm::vec3(angleX, angleY, angleZ));
    }
    if (glfwGetKey(window, GLFW_KEY_V) == GLFW_PRESS) {
        angleY -= 3.14159 * deltaTime;
        selected->rotate(glm::vec3(angleX, angleY, angleZ));
    }

    if (glfwGetKey(window, GLFW_KEY_F) == GLFW_PRESS) {
        angleZ += 3.14159 * deltaTime;
        selected->rotate(glm::vec3(angleX, angleY, angleZ));
    }
    if (glfwGetKey(window, GLFW_KEY_G) == GLFW_PRESS) {
        angleZ -= 3.14159 * deltaTime;
        selected->rotate(glm::vec3(angleX, angleY, angleZ));
    }

    static float scale = 1.f;
    if (glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS) {
        scale *= 1.05;
        selected->scale(glm::vec3(scale, 1.0, 1.0));
    }
    if (glfwGetKey(window, GLFW_KEY_T) == GLFW_PRESS) {
        scale *= 0.95;
        selected->scale(glm::vec3(scale, 1.0, 1.0));
    }

    if (glfwGetKey(window, GLFW_KEY_U) == GLFW_PRESS)
        selected->translate(glm::vec3(1.0 * deltaTime, 0.0, 0.0));
    if (glfwGetKey(window, GLFW_KEY_I) == GLFW_PRESS)
        selected->translate(glm::vec3(-1.0 * deltaTime, 0.0, 0.0));

    if (glfwGetKey(window, GLFW_KEY_J) == GLFW_PRESS)
        selected->translate(glm::vec3(0.0, 1.0 * deltaTime, 0.0));
    if (glfwGetKey(window, GLFW_KEY_K) == GLFW_PRESS)
        selected->translate(glm::vec3(0.0, -1.0 * deltaTime, 0.0));

    if (glfwGetKey(window, GLFW_KEY_N) == GLFW_PRESS)
        selected->translate(glm::vec3(0.0, 0.0, 1.0 * deltaTime));
    if (glfwGetKey(window, GLFW_KEY_M) == GLFW_PRESS)
        selected->translate(glm::vec3(0.0, 0.0, -1.0 * deltaTime));
}

// glfw: whenever the mouse moves, this callback is called
// -------------------------------------------------------
void mouse_callback(GLFWwindow* window, double xpos, double ypos) {
    if (firstMouse) {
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
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset) {
    camera.ProcessMouseScroll(yoffset);
}
