#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include <iostream>
#include "../shader/Shader.hpp"

extern "C" {
    __declspec(dllexport) unsigned long NvOptimusEnablement = 0x00000001;
}

// Screen dimensions
const unsigned int SCR_WIDTH = 1600;
const unsigned int SCR_HEIGHT = 1100;

void FrameBufferSizeCallBack(GLFWwindow* window, int width, int height);
void ProcessInput(GLFWwindow* window);
void MouseCallBack(GLFWwindow* window, double xpos, double ypos);
void ScrollCallBack(GLFWwindow* window, double xoffset, double yoffset);
unsigned int loadTexture(const char *path, bool pixelArt = true);

// Camera globals
float pitch = -10.0f;
float yaw   = -90.0f;
float fov   = 45.0f;

float lastX = SCR_WIDTH / 2.0f;
float lastY = SCR_HEIGHT / 2.0f;
bool firstMouse = true;

// Frame Timing
float deltaTime = 0.0f;
float lastFrame = 0.0f;

glm::vec3 cameraPos   = glm::vec3(0.0f, 1.5f, 14.6f);
glm::vec3 cameraFront = glm::vec3(0.0f, -0.17f, -0.98f);
glm::vec3 cameraUp    = glm::vec3(0.0f, 1.0f, 0.0f);

int main()
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* Window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Bat-Signal Projector", NULL, NULL);
    if (Window == NULL)
    {
        std::cerr << "Failed to Load GLFW\n";
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(Window);

    glfwSetFramebufferSizeCallback(Window, FrameBufferSizeCallBack);
    glfwSetInputMode(Window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    glfwSetCursorPosCallback(Window, MouseCallBack);
    glfwSetScrollCallback(Window, ScrollCallBack);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cerr << "Failed to Load GLAD!\n";
        glfwTerminate();
        return -1;
    }

    glViewport(0, 0, SCR_WIDTH, SCR_HEIGHT);
    glEnable(GL_DEPTH_TEST);

    Shader lightingShader("shader/light_cookie.vs", "shader/light_cookie.fs");

    float vertices[] = {
        // positions          // normals           // texture coords

        // BACK (-Z)
        -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.81064f, 0.34037f,
         0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  1.00000f, 0.34037f,
         0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  1.00000f, 0.69657f,
         0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  1.00000f, 0.69657f,
        -0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.81064f, 0.69657f,
        -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.81064f, 0.34037f,

        // FRONT (+Z)
        -0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.33367f, 0.34037f,
         0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.61720f, 0.34037f,
         0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.61720f, 0.69657f,
         0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.61720f, 0.69657f,
        -0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.33367f, 0.69657f,
        -0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.33367f, 0.34037f,

        // LEFT (-X)
        -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  0.33367f, 0.34037f,
        -0.5f,  0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  0.33367f, 0.69657f,
        -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  0.16786f, 0.69657f,
        -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  0.16786f, 0.69657f,
        -0.5f, -0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  0.16786f, 0.34037f,
        -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  0.33367f, 0.34037f,

        // RIGHT (+X)
         0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  0.80962f, 0.34037f,
         0.5f,  0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  0.80962f, 0.69657f,
         0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  0.61822f, 0.69657f,
         0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  0.61822f, 0.69657f,
         0.5f, -0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  0.61822f, 0.34037f,
         0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  0.80962f, 0.34037f,

        // BOTTOM (-Y)
        -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  0.33367f, 0.34037f,
         0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  0.61720f, 0.34037f,
         0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  0.61720f, 0.00000f,
         0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  0.61720f, 0.00000f,
        -0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  0.33367f, 0.00000f,
        -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  0.33367f, 0.34037f,

        // TOP (+Y)
        -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  0.33367f, 1.00000f,
         0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  0.61720f, 1.00000f,
         0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  0.61720f, 0.69657f,
         0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  0.61720f, 0.69657f,
        -0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  0.33367f, 0.69657f,
        -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  0.33367f, 1.00000f
    };

    glm::vec3 cubePositions[] = {
        glm::vec3( 0.0f,  0.0f,  0.0f),
        glm::vec3( 2.0f,  5.0f, -15.0f),
        glm::vec3(-1.5f, -2.2f, -2.5f),
        glm::vec3(-3.8f, -2.0f, -12.3f),
        glm::vec3( 2.4f, -0.4f, -3.5f),
        glm::vec3(-1.7f,  3.0f, -7.5f),
        glm::vec3( 1.3f, -2.0f, -2.5f),
        glm::vec3( 1.5f,  2.0f, -2.5f),
        glm::vec3( 1.5f,  0.2f, -1.5f),
        glm::vec3(-1.3f,  1.0f, -1.5f)
    };

    unsigned int VBO, cubeVAO;
    glGenVertexArrays(1, &cubeVAO);
    glGenBuffers(1, &VBO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glBindVertexArray(cubeVAO);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    glEnableVertexAttribArray(2);

    // Load textures
    unsigned int diffuseMap  = loadTexture("chest_diff.png", true);
    unsigned int specularMap = loadTexture("chest_spec.png", true);
    unsigned int cookieMap   = loadTexture("batsignal.png", false);

    // Clamp Bat-Signal edges to pitch black so it never repeats across the scene
    glBindTexture(GL_TEXTURE_2D, cookieMap);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
    float borderColor[] = { 0.0f, 0.0f, 0.0f, 1.0f };
    glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, borderColor);

    // Shader sampler binding
    lightingShader.use();
    lightingShader.setInt("material.diffuse", 0);
    lightingShader.setInt("material.specular", 1);
    lightingShader.setInt("lightCookie", 2);

    lastFrame = static_cast<float>(glfwGetTime());

    while (!glfwWindowShouldClose(Window))
    {
        float currentFrame = static_cast<float>(glfwGetTime());
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;
        if (deltaTime > 0.05f) deltaTime = 0.05f;

        ProcessInput(Window);

        glClearColor(0.05f, 0.05f, 0.08f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        lightingShader.use();
        lightingShader.setVec3("light.position", cameraPos);
        lightingShader.setVec3("light.direction", cameraFront);
        lightingShader.setFloat("light.cutOff", glm::cos(glm::radians(14.0f)));
        lightingShader.setFloat("light.outerCutOff", glm::cos(glm::radians(17.5f)));
        lightingShader.setVec3("viewPos", cameraPos);

        // Low ambient + strong diffuse so the Bat-Signal projection stands out clearly
        lightingShader.setVec3("light.ambient", 0.03f, 0.03f, 0.03f);
        lightingShader.setVec3("light.diffuse", 1.6f, 1.6f, 1.6f);
        lightingShader.setVec3("light.specular", 1.0f, 1.0f, 1.0f);

        lightingShader.setFloat("light.constant",  1.0f);
        lightingShader.setFloat("light.linear",    0.022f);
        lightingShader.setFloat("light.quadratic", 0.0019f);

        lightingShader.setFloat("material.shininess", 32.0f);

        // Projector matrix (35 deg FOV = 2 * 17.5 deg outerCutOff)
        glm::mat4 lightProj = glm::perspective(glm::radians(35.0f), 1.0f, 0.1f, 100.0f);
        glm::mat4 lightView = glm::lookAt(cameraPos, cameraPos + cameraFront, cameraUp);
        lightingShader.setMat4("light.lightSpaceMatrix", lightProj * lightView);

        // Camera View/Projection
        glm::mat4 projection = glm::perspective(
            glm::radians(fov),
            static_cast<float>(SCR_WIDTH) / static_cast<float>(SCR_HEIGHT),
            0.1f,
            100.0f
        );
        glm::mat4 view = glm::lookAt(cameraPos, cameraPos + cameraFront, cameraUp);
        lightingShader.setMat4("projection", projection);
        lightingShader.setMat4("view", view);

        // Bind textures
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, diffuseMap);
        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, specularMap);
        glActiveTexture(GL_TEXTURE2);
        glBindTexture(GL_TEXTURE_2D, cookieMap);

        // Draw the 10 chests
        glBindVertexArray(cubeVAO);
        for (unsigned int i = 0; i < 10; i++)
        {
            glm::mat4 model = glm::mat4(1.0f);
            model = glm::translate(model, cubePositions[i]);
            float angle = 20.0f * i;
            model = glm::rotate(model, glm::radians(angle), glm::vec3(1.0f, 0.3f, 0.5f));
            lightingShader.setMat4("model", model);

            glDrawArrays(GL_TRIANGLES, 0, 36);
        }

        glfwSwapBuffers(Window);
        glfwPollEvents();
    }

    glDeleteBuffers(1, &VBO);
    glDeleteVertexArrays(1, &cubeVAO);

    glfwTerminate();
    return 0;
}

unsigned int loadTexture(char const * path, bool pixelArt)
{
    unsigned int textureID;
    glGenTextures(1, &textureID);

    int width, height, nrComponents;
    stbi_set_flip_vertically_on_load(true);
    unsigned char *data = stbi_load(path, &width, &height, &nrComponents, 0);
    if (data)
    {
        GLenum format = GL_RGB;
        if (nrComponents == 1)
            format = GL_RED;
        else if (nrComponents == 3)
            format = GL_RGB;
        else if (nrComponents == 4)
            format = GL_RGBA;

        glBindTexture(GL_TEXTURE_2D, textureID);

        if (nrComponents == 1)
        {
            GLint swizzleMask[] = {GL_RED, GL_RED, GL_RED, GL_ONE};
            glTexParameteriv(GL_TEXTURE_2D, GL_TEXTURE_SWIZZLE_RGBA, swizzleMask);
        }

        glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

        if (pixelArt)
        {
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST_MIPMAP_NEAREST);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        }
        else
        {
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        }

        stbi_image_free(data);
    }
    else
    {
        std::cout << "Texture failed to load at path: " << path << std::endl;
        stbi_image_free(data);
    }

    return textureID;
}

void ProcessInput(GLFWwindow* window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
    {
        glfwSetWindowShouldClose(window, true);
    }

    float cameraSpeed = 2.5f * deltaTime;
    glm::vec3 fpsForward = glm::vec3(cameraFront.x, 0.0f, cameraFront.z);
    if (glm::length(fpsForward) > 0.0f)
    {
        fpsForward = glm::normalize(fpsForward);
    }

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        cameraPos += cameraSpeed * fpsForward;
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        cameraPos -= cameraSpeed * fpsForward;
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        cameraPos -= glm::normalize(glm::cross(fpsForward, cameraUp)) * cameraSpeed;
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        cameraPos += glm::normalize(glm::cross(fpsForward, cameraUp)) * cameraSpeed;
}

void FrameBufferSizeCallBack(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}

void MouseCallBack(GLFWwindow* window, double xposIn, double yposIn)
{
    float xpos = static_cast<float>(xposIn);
    float ypos = static_cast<float>(yposIn);

    if (firstMouse)
    {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }

    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos;
    lastX = xpos;
    lastY = ypos;

    const float sensitivity = 0.1f;
    xoffset *= sensitivity;
    yoffset *= sensitivity;

    yaw += xoffset;
    pitch += yoffset;

    if (pitch > 89.0f)
        pitch = 89.0f;
    if (pitch < -89.0f)
        pitch = -89.0f;

    glm::vec3 front;
    front.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    front.y = sin(glm::radians(pitch));
    front.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
    cameraFront = glm::normalize(front);
}

void ScrollCallBack(GLFWwindow* window, double xoffset, double yoffset)
{
    fov -= static_cast<float>(yoffset);
    if (fov < 1.0f)
        fov = 1.0f;
    if (fov > 45.0f)
        fov = 45.0f;
}
