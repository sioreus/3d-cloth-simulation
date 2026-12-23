#include <glad/glad.h>  // GLAD MUST ALWAYS BE INCLUDED FIRST!
#include <GLFW/glfw3.h>
#include <iostream>
#include <vector>
#include "Shader.h"

// This tiny function runs whenever you resize your window
void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);
}

void processInput(GLFWwindow* window) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, true);
    }
}

int main() {
    // 1. Initialize GLFW so it can open windows
    if (!glfwInit()) {
        std::cout << "Failed to initialize GLFW" << std::endl;
        return -1;
    }

    // 2. Tell your Intel i5 chip to use OpenGL 3.3 Core Profile
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // 3. Create the physical window object
    GLFWwindow* window = glfwCreateWindow(800, 600, "Smol Animal Window!", NULL, NULL);
    if (window == NULL) {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    // 4. Tell GLAD to hunt down and map your laptop's OpenGL functions
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }


    // Vertex coordinates
    //float vertices[] = {
    //    -0.5f, -0.5f, 0.0f,
    //    0.5f, -0.5f, 0.0f,
    //    0.0f, 0.5f, 0.0f,
    //    0.5f, -0.5f, 0.0f,
    //    1.5f, -0.5f, 0.0f,
    //    1.0f, 0.5f, 0.0f
    //};

    //// Setup VAO and bind it
    //unsigned int VAO, VBO, EBO;
    //glGenVertexArrays(1, &VAO);

    //glGenBuffers(1, &VBO);

    //glBindVertexArray(VAO);
    //glBindBuffer(GL_ARRAY_BUFFER, VBO);
    //glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    //glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    //glEnableVertexAttribArray(0);



    // Generate the Vertices and Unique Indicies for our Cloth
    std::vector<float> vertices;
    std::vector<unsigned> indices;
    int rows = 3;
    int cols = 2;
    
    float start_x = -0.5f;
    float start_y = -0.5f;
    float cloth_span = 1.0f;

    // Generate the Vertices
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            vertices.push_back(start_x + (cloth_span * (float(c) / (cols - 1))));
            vertices.push_back(start_y + (cloth_span * (float(r) / (rows - 1))));
            vertices.push_back(0.0f);
        }
    }
    
    // Generate the indices
    for (int r = 0; r < rows - 1; ++r) {
        for (int c = 0; c < cols - 1; ++c) {
            unsigned int top_left = (r * cols) + c;
            unsigned int top_right = top_left + 1;
            unsigned int bottom_left = ((r + 1) * cols) + c;
            unsigned int bottom_right = bottom_left + 1;

            // First Triangle Top
            indices.push_back(top_left);
            indices.push_back(top_right);
            indices.push_back(bottom_left);

            // Second Triangle on Bottom
            indices.push_back(bottom_left);
            indices.push_back(bottom_right);
            indices.push_back(top_right);
        }
    }

    unsigned int VAO, VBO, EBO;

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);


    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    Shader ourShader("shader.vert", "shader.frag");
    glm::mat4 model = glm::mat4(1.0f);
    glm::mat4 view = glm::lookAt(glm::vec3(3.0f, 3.0f, 3.0f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f));
    glm::mat4 projection = glm::perspective(glm::radians(45.0f), 800.0f / 600.f, 0.1f, 100.0f);


    glEnable(GL_DEPTH_TEST);
    
    // 5. THE GAME LOOP - Keep running until you hit the X button!
    while (!glfwWindowShouldClose(window)) {
        // Clear the screen with a beautiful neon turquoise color!
        glClearColor(0.1f, 0.6f, 0.6f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);


        //draw triangle
        ourShader.setMat4("model", model);
        ourShader.setMat4("view", view);
        ourShader.setMat4("projection", projection);
        ourShader.use();

        glBindVertexArray(VAO);
        glDrawElements(GL_TRIANGLES, indices.size(), GL_UNSIGNED_INT, 0);
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
        // glDrawArrays(GL_TRIANGLES, 0, 6);
        // close also if escape key precessed function
        processInput(window);

        glfwPollEvents();
        // Swap the background screen buffer with the visible one
        glfwSwapBuffers(window);

        
    }

    // 6. Clean up everything when the window closes
    glfwTerminate();
    return 0;
}
