#define GLEW_DLL
#define GLFW_DLL
#include <iostream>
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include "glm.hpp"
#include "gtc/matrix_transform.hpp"
#include "gtc/type_ptr.hpp"
#include "Shader.h"
#include "Model.h"

glm::vec3 cameraPos = glm::vec3(3.0f, 6.0f, 12.0f);
glm::vec3 cameraFront = glm::vec3(0.0f, -0.3f, -1.0f);
glm::vec3 cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);
float yaw = -90.0f, pitch = -20.0f;
float lastX = 400.0f, lastY = 400.0f;
bool firstMouse = true;
float deltaTime = 0.0f;
float lastFrame = 0.0f;


struct ObjectTransform {
    glm::vec3 position = glm::vec3(0.0f);
    glm::vec3 rotation = glm::vec3(0.0f);
    glm::vec3 pivot = glm::vec3(0.0f);
};

std::vector<ObjectTransform> transforms(4); 

glm::mat4 calculateModelMatrix(int index)
{
    glm::mat4 model = glm::mat4(1.0f);

    if (index == 0)
    {
        return model;
    }

    //1 
    if (index == 3)
    {
        model = calculateModelMatrix(0);

        model = glm::translate(model, transforms[3].pivot);

        model = glm::rotate(
            model,
            glm::radians(transforms[3].rotation.y),
            glm::vec3(0, 1, 0)
        );

        model = glm::translate(model, -transforms[3].pivot);

        return model;
    }

    //2
    if (index == 1)
    {
        model = calculateModelMatrix(3);

        model = glm::translate(model, transforms[1].pivot);

        model = glm::rotate(
            model,
            glm::radians(transforms[1].rotation.x),
            glm::vec3(1, 0, 0)
        );

        model = glm::translate(model, -transforms[1].pivot);

        return model;
    }

    //3 
    if (index == 2)
    {
        model = calculateModelMatrix(1);

        model = glm::translate(model, transforms[2].pivot);

        model = glm::rotate(
            model,
            glm::radians(transforms[2].rotation.z),
            glm::vec3(0, 0, 1)
        );

        model = glm::translate(model, -transforms[2].pivot);

        return model;
    }

    return model;
}

void mouse_callback(GLFWwindow* window, double xposIn, double yposIn) {
    float xpos = static_cast<float>(xposIn);
    float ypos = static_cast<float>(yposIn);
    if (firstMouse) {
        lastX = xpos; lastY = ypos; firstMouse = false;
    }
    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos;
    lastX = xpos; lastY = ypos;

    float sensitivity = 0.1f;
    xoffset *= sensitivity; yoffset *= sensitivity;

    yaw += xoffset; pitch += yoffset;

    if (pitch > 89.0f) pitch = 89.0f;
    if (pitch < -89.0f) pitch = -89.0f;

    glm::vec3 front;
    front.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    front.y = sin(glm::radians(pitch));
    front.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
    cameraFront = glm::normalize(front);
}

int main() {
    GLFWwindow* window;
    if (!glfwInit()) return 1;

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    window = glfwCreateWindow(800, 600, "Lab 7", NULL, NULL);
    if (!window) {
        glfwTerminate(); return -1;
    }

    glfwMakeContextCurrent(window);
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    glfwSetCursorPosCallback(window, mouse_callback);

    glewExperimental = GL_TRUE;
    glewInit();

    glEnable(GL_DEPTH_TEST);

    Shader shader("../vertex.glsl", "../fragment.glsl");
    Model ourModel("Lab3.obj");

    
    transforms[3].pivot = glm::vec3(0.0f, 0.189468f, 0.0f);
    transforms[1].pivot = glm::vec3(-0.14238f, 1.19261f, 0.187018f);
    transforms[2].pivot = glm::vec3(0.000294f, 1.35749f, -1.0525f);

    glm::mat4 projection = glm::perspective(glm::radians(45.0f), 800.0f / 600.0f, 0.1f, 100.0f);

    while (!glfwWindowShouldClose(window)) {
        float currentFrame = static_cast<float>(glfwGetTime());
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        float cameraSpeed = 2.5f * deltaTime;
        float rotSpeed = 60.0f * deltaTime;   

    
        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
            glfwSetWindowShouldClose(window, true);

   
        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
            cameraPos += cameraSpeed * cameraFront;

        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
            cameraPos -= cameraSpeed * cameraFront;

        if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
            cameraPos -= glm::normalize(glm::cross(cameraFront, cameraUp)) * cameraSpeed;

        if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
            cameraPos += glm::normalize(glm::cross(cameraFront, cameraUp)) * cameraSpeed;
        
        //1
        if (glfwGetKey(window, GLFW_KEY_Y) == GLFW_PRESS)
            transforms[3].rotation.y += rotSpeed;

        if (glfwGetKey(window, GLFW_KEY_H) == GLFW_PRESS)
            transforms[3].rotation.y -= rotSpeed;

        
        //2
        if (glfwGetKey(window, GLFW_KEY_K) == GLFW_PRESS)
            transforms[1].rotation.x += rotSpeed;

        if (glfwGetKey(window, GLFW_KEY_I) == GLFW_PRESS)
            transforms[1].rotation.x -= rotSpeed;

        if (transforms[1].rotation.x > 80.0f)
            transforms[1].rotation.x = 80.0f;

        if (transforms[1].rotation.x < -80.0f)
            transforms[1].rotation.x = -80.0f;

        
        //3
        if (glfwGetKey(window, GLFW_KEY_U) == GLFW_PRESS)
            transforms[2].rotation.z += rotSpeed;

        if (glfwGetKey(window, GLFW_KEY_J) == GLFW_PRESS)
            transforms[2].rotation.z -= rotSpeed;

        glClearColor(0.12f, 0.12f, 0.18f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);


        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glm::mat4 view = glm::lookAt(cameraPos, cameraPos + cameraFront, cameraUp);

        shader.use();
        shader.setMat4("projection", projection);
        shader.setMat4("view", view);
        shader.setVec3("viewPos", cameraPos);

    
        shader.setVec3("light.position", glm::vec3(2.0f, 3.0f, 4.0f));
        shader.setVec3("light.ambient", 0.2f, 0.2f, 0.2f);
        shader.setVec3("light.diffuse", 0.8f, 0.8f, 0.8f);
        shader.setVec3("light.specular", 1.0f, 1.0f, 1.0f);

        shader.setVec3("material.ambient", 1.0f, 0.5f, 0.31f);
        shader.setVec3("material.diffuse", 1.0f, 0.5f, 0.31f);
        shader.setVec3("material.specular", 0.5f, 0.5f, 0.5f);
        shader.setFloat("material.shininess", 32.0f);

        for (size_t i = 0; i < ourModel.meshes.size(); ++i) {
            ourModel.meshTransforms[i] = calculateModelMatrix(static_cast<int>(i));
        }

        ourModel.Draw(shader);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}