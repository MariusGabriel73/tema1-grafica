#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <shader_m.h>
#include <iostream>

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void processInput(GLFWwindow* window);

const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 600;

int main()
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Tema1 - Turbina", NULL, NULL);
    if (window == NULL)
    {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    Shader shader("shader.vs", "shader.fs");

    // triunghiul unei pale identic pentru tot / varf comun la origine
    float bladeVertices[] = {
        0.0f,  0.0f,  0.0f,  // pivot comun
        0.30f, 0.08f, 0.0f,
        0.30f,-0.08f, 0.0f
    };

    unsigned int bladeVAO, bladeVBO;
    glGenVertexArrays(1, &bladeVAO);
    glGenBuffers(1, &bladeVBO);

    glBindVertexArray(bladeVAO);
    glBindBuffer(GL_ARRAY_BUFFER, bladeVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(bladeVertices), bladeVertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // dreptunghi cu punct de pivot comun cu palele pe axa y 
    float baseVertices[] = {
        -0.08f, -0.40f, 0.0f,
         0.08f, -0.40f, 0.0f,
         0.08f,  0.00f, 0.0f,
        -0.08f,  0.00f, 0.0f
    };

    unsigned int baseVAO, baseVBO;
    glGenVertexArrays(1, &baseVAO);
    glGenBuffers(1, &baseVBO);

    glBindVertexArray(baseVAO);
    glBindBuffer(GL_ARRAY_BUFFER, baseVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(baseVertices), baseVertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    float rotationSpeed = 1.2f;
    bool paused = false;

    float rotationAngle = 0.0f; // unghiul de pana acum
    float lastFrame = 0.0f;     // timpul ultimului cadru

    while (!glfwWindowShouldClose(window))
    {
        processInput(window);
        float currentFrame = static_cast<float>(glfwGetTime());
        float deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        if (!paused){
            rotationAngle += deltaTime * rotationSpeed;
        }

        if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS) {
            paused = !paused;
            // pauza la space 
            while (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS)
                glfwPollEvents();
        }
        if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) {
            rotationSpeed += 0.05f;
        }
        if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) {
            rotationSpeed = glm::max(0.05f, rotationSpeed - 0.05f);
        }
        glClearColor(0.12f, 0.16f, 0.22f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        shader.use();

        // baza dreptunghi
        shader.setVec3("uColor", glm::vec3(0.46f, 0.31f, 0.14f));
        glm::mat4 baseTransform = glm::mat4(1.0f);
        shader.setMat4("transform", baseTransform);

        glBindVertexArray(baseVAO);
        glDrawArrays(GL_TRIANGLE_FAN, 0, 4);

        // 4 palete identice
        shader.setVec3("uColor", glm::vec3(0.95f, 0.87f, 0.22f));
        glBindVertexArray(bladeVAO);

        const int bladeCount = 4;
        for (int i = 0; i < bladeCount; i++) {
            float angle = rotationAngle + i * (2.0f * glm::pi<float>() / bladeCount);
            glm::mat4 model = glm::mat4(1.0f);
            model = glm::rotate(model, angle, glm::vec3(0.0f, 0.0f, 1.0f));
            shader.setMat4("transform", model);
            glDrawArrays(GL_TRIANGLES, 0, 3);
        }

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glDeleteVertexArrays(1, &bladeVAO);
    glDeleteBuffers(1, &bladeVBO);
    glDeleteVertexArrays(1, &baseVAO);
    glDeleteBuffers(1, &baseVBO);

    glfwTerminate();
    return 0;
}

void processInput(GLFWwindow* window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}