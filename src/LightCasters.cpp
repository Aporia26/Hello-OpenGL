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
unsigned int loadTexture(const char *path);
unsigned int createBlackTexture();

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

    GLFWwindow* Window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "   And, There was LIGHT...", NULL, NULL);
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

    Shader lightingShader("shader/light_caster.vs", "shader/light_caster.fs");
    Shader lightCubeShader("shader/light_cube.vs", "shader/light_cube.fs");

   // object data
float vertices[] = {
    // positions          // normals           // texture coords

    // BACK (-Z) 
    -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.81f, 0.34f,
     0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  1.0f, 0.34f,
     0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  1.0f, 0.69f,
     0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  1.0f, 0.69f,
    -0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.81f, 0.69f,
    -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.81f, 0.34f,

    // FRONT (+Z)
    -0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.33f, 0.34f,
     0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.61f, 0.34f,
     0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.61f, 0.69f,
     0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.61f, 0.69f,
    -0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.33f, 0.69f,
    -0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.33f, 0.34f,

    // LEFT (-X) 
    -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  0.33f, 0.34f,
    -0.5f,  0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  0.33f, 0.69f,
    -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  0.16f, 0.69f,
    -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  0.16f, 0.69f,
    -0.5f, -0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  0.16f, 0.34f,
    -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  0.33f, 0.34f,

    // RIGHT (+X) 
     0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  0.80f, 0.34f,
     0.5f,  0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  0.80f, 0.69f,
     0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  0.61f, 0.69f,
     0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  0.61f, 0.69f,
     0.5f, -0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  0.61f, 0.34f,
     0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  0.80f, 0.34f,

    // BOTTOM 
    -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  0.33f, 0.34f,
     0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  0.61f, 0.34f,
     0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  0.61f, 0.0f,
     0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  0.61f, 0.0f,
    -0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  0.33f, 0.0f,
    -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  0.33f, 0.34f,

    // TOP 
    -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  0.33f, 1.0f,
     0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  0.61f, 1.0f,
     0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  0.61f, 0.69f,
     0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  0.61f, 0.69f,
    -0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  0.33f, 0.69f,
    -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  0.33f, 1.0f
};
    // positions all containers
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

    glm::vec3 lightPos = {0.5f, 0.6f, 2.6f};

    // first, configure the cube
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

    // second, configure the light 
    unsigned int lightCubeVAO;
    glGenVertexArrays(1, &lightCubeVAO);
    glBindVertexArray(lightCubeVAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // load textures 
    unsigned int diffuseMap = loadTexture("chest_diff.png");
    unsigned int specularMap = loadTexture("chest_spec.png");

    // shader config
    lightingShader.use();
    lightingShader.setInt("material.diffuse", 0);
    lightingShader.setInt("material.specular", 1);

    //Initialize lastFrame right before the loop so Frame 1 dt isn't huge
    lastFrame = static_cast<float>(glfwGetTime());

    while (!glfwWindowShouldClose(Window))
    {
        float currentFrame = static_cast<float>(glfwGetTime());
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        // Clamp deltaTime so dragging/resizing the window doesn't break physics
        if (deltaTime > 0.05f) deltaTime = 0.05f;

        //inputs
        ProcessInput(Window);
   
        //render
        glClearColor(0.1f, 0.1f, 0.15f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // be sure to activate shader when setting uniforms/drawing objects
        lightingShader.use();
        lightingShader.setVec3("light.direction", -0.2f, -1.0f, -0.3f);
        lightingShader.setVec3("light.position", 0.0f, 2.5f, 9.6f);
         lightingShader.setFloat("light.cutOff", glm::cos(glm::radians(12.5f)));
        lightingShader.setFloat("light.outerCutOff", glm::cos(glm::radians(17.5f)));
        lightingShader.setVec3("viewPos", cameraPos);

        // light properties
        lightingShader.setVec3("light.ambient", 0.1f, 0.1f, 0.1f);
        lightingShader.setVec3("light.diffuse", 0.8f, 0.8f, 0.8f);
        lightingShader.setVec3("light.specular", 1.0f, 1.0f, 1.0f);

        lightingShader.setFloat("light.constant",  1.0f);
        lightingShader.setFloat("light.linear",    0.09f);
        lightingShader.setFloat("light.quadratic", 0.032f);

        // material properties
        lightingShader.setFloat("material.shininess", 32.0f);

         // view/projection transformations
        glm::mat4 projection = glm::perspective(
            glm::radians(fov),
            static_cast<float>(SCR_WIDTH) / static_cast<float>(SCR_HEIGHT),
            0.1f,
            100.0f
        );
        glm::mat4 view = glm::lookAt(cameraPos, cameraPos + cameraFront, cameraUp);
        lightingShader.setMat4("projection", projection);
        lightingShader.setMat4("view", view);

        // world transformation
        glm::mat4 model = glm::mat4(1.0f);
        lightingShader.setMat4("model", model);

        // bind diffuse map
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, diffuseMap);
        // bind specular map
        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, specularMap);


         glBindVertexArray(cubeVAO);
        for (unsigned int i = 0; i < 10; i++)
        {
            // calculate the model matrix for each object and pass it to shader before drawing
            glm::mat4 model = glm::mat4(1.0f);
            model = glm::translate(model, cubePositions[i]);
            float angle = 20.0f * i;
            model = glm::rotate(model, glm::radians(angle), glm::vec3(1.0f, 0.3f, 0.5f));
            lightingShader.setMat4("model", model);

            glDrawArrays(GL_TRIANGLES, 0, 36);
        }
        
        // also draw the lamp object
         lightCubeShader.use();
         lightCubeShader.setMat4("projection", projection);
         lightCubeShader.setMat4("view", view);
         model = glm::mat4(1.0f);
         model = glm::translate(model, lightPos);
         model = glm::scale(model, glm::vec3(0.2f)); // a smaller cube
         lightCubeShader.setMat4("model", model);

         glBindVertexArray(lightCubeVAO);
         glDrawArrays(GL_TRIANGLES, 0, 36);


        glfwSwapBuffers(Window);
        glfwPollEvents();
    }
    
    //cleanup

    glDeleteBuffers(1, &VBO);
    glDeleteVertexArrays(1, &cubeVAO);
    glDeleteVertexArrays(1, &lightCubeVAO);

    glfwTerminate();
    return 0;
}

//helper functions
unsigned int loadTexture(char const * path)
{
    unsigned int textureID;
    glGenTextures(1, &textureID);
    int width, height, nrComponents;
    stbi_set_flip_vertically_on_load(true);

    unsigned char *data = stbi_load(path, &width, &height, &nrComponents, 0);

    if (data)
    {
    GLenum format = GL_RGB;
    
    if (nrComponents == 1)      format = GL_RED;
    else if (nrComponents == 3) format = GL_RGB;
    else if (nrComponents == 4) format = GL_RGBA;
    
    glBindTexture(GL_TEXTURE_2D, textureID);
    
    if (nrComponents == 1) {
    
        GLint swizzleMask[] = {GL_RED, GL_RED, GL_RED, GL_ONE};
        glTexParameteriv(GL_TEXTURE_2D, GL_TEXTURE_SWIZZLE_RGBA, swizzleMask);
    }
    
    glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
    glGenerateMipmap(GL_TEXTURE_2D);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST_MIPMAP_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    stbi_image_free(data);
    }
    else
    {
        std::cout << "Texture failed to load at path: " << path << std::endl;
        stbi_image_free(data);
    }
    return textureID;
}


void ProcessInput(GLFWwindow* window) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, true);
    }
    float cameraSpeed = 2.5f * deltaTime;
    glm::vec3 fpsForward = glm::vec3(cameraFront.x, 0.0f, cameraFront.z);
    if (glm::length(fpsForward) > 0.0f) {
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

void FrameBufferSizeCallBack(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);
}

void MouseCallBack(GLFWwindow* window, double xposIn, double yposIn) {
    float xpos = static_cast<float>(xposIn);
    float ypos = static_cast<float>(yposIn);
    if (firstMouse) {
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

void ScrollCallBack(GLFWwindow* window, double xoffset, double yoffset) {
    fov -= static_cast<float>(yoffset);
    if (fov < 1.0f)
        fov = 1.0f;
    if (fov > 45.0f)
        fov = 45.0f;
}


