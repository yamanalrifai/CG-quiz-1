#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <cmath>

const unsigned int WIDTH = 800;
const unsigned int HEIGHT = 800;

// ===== Vertex Shader =====
const char* vertexShaderSource = R"(
#version 330 core
layout (location = 0) in vec2 aPos;

uniform float angle;

void main()
{
    mat2 rotation = mat2(
        cos(angle), -sin(angle),
        sin(angle),  cos(angle)
    );

    vec2 pos = rotation * aPos;
    gl_Position = vec4(pos, 0.0, 1.0);
}
)";

// ===== Fragment Shader =====
const char* fragmentShaderSource = R"(
#version 330 core
out vec4 FragColor;

uniform vec3 ourColor;

void main()
{
    FragColor = vec4(ourColor, 1.0);
}
)";

int main()
{
    // Initialize GLFW
    if (!glfwInit())
    {
        std::cout << "GLFW Init Failed\n";
        return -1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(WIDTH, HEIGHT, "Clock", NULL, NULL);
    if (!window)
    {
        std::cout << "Window creation failed\n";
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    // Initialize GLEW
    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK)
    {
        std::cout << "GLEW Init Failed\n";
        return -1;
    }

    glViewport(0, 0, WIDTH, HEIGHT);

    // ===== Compile Shaders =====
    GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    glCompileShader(vertexShader);

    GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);

    GLuint shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    glUseProgram(shaderProgram);

    // ===== Circle (Clock border) =====
    const int segments = 100;
    float circleVertices[(segments + 2) * 2];

    circleVertices[0] = 0.0f;
    circleVertices[1] = 0.0f;

    for (int i = 0; i <= segments; i++)
    {
        float angle = 2.0f * 3.1415926f * i / segments;
        circleVertices[(i + 1) * 2] = 0.8f * cos(angle);
        circleVertices[(i + 1) * 2 + 1] = 0.8f * sin(angle);
    }

    GLuint circleVAO, circleVBO;
    glGenVertexArrays(1, &circleVAO);
    glGenBuffers(1, &circleVBO);

    glBindVertexArray(circleVAO);
    glBindBuffer(GL_ARRAY_BUFFER, circleVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(circleVertices), circleVertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // ===== Rectangle (Clock hand) =====
    float handVertices[] = {
        -0.02f, 0.0f,
         0.02f, 0.0f,
         0.02f, 0.6f,
        -0.02f, 0.6f
    };

    unsigned int indices[] = {
        0,1,2,
        2,3,0
    };

    GLuint handVAO, handVBO, handEBO;
    glGenVertexArrays(1, &handVAO);
    glGenBuffers(1, &handVBO);
    glGenBuffers(1, &handEBO);

    glBindVertexArray(handVAO);

    glBindBuffer(GL_ARRAY_BUFFER, handVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(handVertices), handVertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, handEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    GLint angleLoc = glGetUniformLocation(shaderProgram, "angle");
    GLint colorLoc = glGetUniformLocation(shaderProgram, "ourColor");

    while (!glfwWindowShouldClose(window))
    {
        float time = glfwGetTime();

        glClearColor(0.1f, 0.1f, 0.15f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        // Draw Circle
        glBindVertexArray(circleVAO);
        glUniform1f(angleLoc, 0.0f);
        glUniform3f(colorLoc, 0.8f, 0.8f, 0.8f);
        glDrawArrays(GL_TRIANGLE_FAN, 0, segments + 2);

        glBindVertexArray(handVAO);

        // Seconds hand
        glUniform1f(angleLoc, time);
        glUniform3f(colorLoc, 1.0f, 0.0f, 0.0f);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

        // Minutes hand
        glUniform1f(angleLoc, time / 60.0f);
        glUniform3f(colorLoc, 0.0f, 1.0f, 0.0f);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

        // Hours hand
        glUniform1f(angleLoc, -time / 3600.0f);
        glUniform3f(colorLoc, 0.0f, 0.0f, 1.0f);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}