#include <glad/glad.h>  // GLAD MUST ALWAYS BE INCLUDED FIRST!
#include <GLFW/glfw3.h>
#include <iostream>
#include <vector>
#include <cstddef> // For offsetof  which allow us get starting position of a member inside struct
#include "Shader.h"
#include "Particle.h"
#include "Constraint.h"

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
    GLFWwindow* window = glfwCreateWindow(800, 600, "Small Graphics Window!", NULL, NULL);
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



    // Generate the Vertices and Unique Indicies and add it to the particle struct for our Cloth
    std::vector<Particle> particles;
    std::vector<unsigned> indices;
    int rows = 21;
    int cols = 27;
    
    float start_x = -0.2f;
    float start_y = -0.2f;
    float cloth_span = 1.1f;

    // Generate the Vertices 
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            particles.push_back(
                Particle(
                    glm::vec3(start_x + (cloth_span * (float(c) / (cols - 1))),
                        start_y + (cloth_span * (float(r) / (rows - 1))),
                        0.0f)
                )
            );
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

    // Generate the Constraints
    std::vector<Constraint> constraints;
    float constraintStiffness = 0.95f;
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {

            // Structural Constraints, right and bottom constraint
            if (c < cols - 1) {
                constraints.push_back(Constraint((r * cols) + c, (r * cols) + c + 1, particles, constraintStiffness));
            }
            if (r < rows - 1) {
                constraints.push_back(Constraint((r * cols) + c, ((r + 1) * cols) + c, particles, constraintStiffness));
            }

            
            // Shear Constraints, diagonal left and diagonal right
            float shearStiffness = 0.02f * constraintStiffness;
            if (r < rows - 1) {
                if (c > 0) {
                    constraints.push_back(Constraint((r * cols) + c, ((r + 1) * cols) + c - 1, particles, shearStiffness));
                }

                if (c < cols - 1) {
                    constraints.push_back(Constraint((r * cols) + c, ((r + 1) * cols) + c + 1, particles, shearStiffness));
                }
            }

            // Bending Constraints, gaps of 2
            float bendingStiffness = 0.02f * constraintStiffness;
            if (c < cols - 2) {
                constraints.push_back(Constraint((r * cols) + c, (r * cols) + c + 2, particles, bendingStiffness));
            }
            if (r < rows - 2) {
                constraints.push_back(Constraint((r * cols) + c, ((r + 2) * cols) + c, particles, bendingStiffness));
            }


        }
    }


    unsigned int VAO, VBO, EBO;

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, particles.size() * sizeof(Particle), particles.data(), GL_DYNAMIC_DRAW);


    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Particle), (void*)offsetof(Particle, position));
    glEnableVertexAttribArray(0);

    Shader ourShader("shader.vert", "shader.frag");
    glm::mat4 model = glm::mat4(1.0f);
    glm::mat4 view = glm::lookAt(glm::vec3(3.0f, -0.2f, 3.0f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f));
    glm::mat4 projection = glm::perspective(glm::radians(45.0f), 800.0f / 600.f, 0.1f, 100.0f);


    glEnable(GL_DEPTH_TEST);
    
    float dt = 1.0f / 150.0f;
    // Pin the uper left one
    particles[0].inverseMass = 0.0f;
    particles[cols - 1].inverseMass = 0.0f;
    // particles[(rows - 1) * cols].inverseMass = 0.0f;

    // particles[(cols - 1) - 2].inverseMass = 0.0f;
    // particles[(cols - 1)].inverseMass = 0.0f;
    
    

    // 5. THE GAME LOOP - Keep running until you hit the X button!
    while (!glfwWindowShouldClose(window)) {
        // Clear the screen with a beautiful neon turquoise color!
        glClearColor(0.1f, 0.6f, 0.6f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // Add Varying wind based on time
        float time = float(glfwGetTime());
        glm::vec3 windForce = glm::vec3(260.0f + 300.0f * std::sin(2.3f * time), 20.0f * std::sin(1.7f * time), 120.0f + 300.0f * std::cos(1.2f * time));
        // Reset the Surface Normals before calculating
        for (auto& p : particles) {
            p.surfaceNormal = glm::vec3(0.0f);
        }

        // Caculate Surface Normals for proportional wind and lighting [A B] [C D] where [A B] top 2, [C D] bottom 2
        for (int r = 0; r < rows - 1; ++r) {
            for (int c = 0; c < cols - 1; ++c) {
                int index_A = (r * cols) + c;
                int index_B = (r * cols) + c + 1;
                int index_C = ((r + 1) * cols) + c;
                int index_D = ((r + 1) * cols) + c + 1;
                glm::vec3 position_A = particles[index_A].position;
                glm::vec3 position_B = particles[index_B].position;
                glm::vec3 position_C = particles[index_C].position;
                glm::vec3 position_D = particles[index_D].position;
                
                glm::vec3 cross_ABC = glm::cross(position_A - position_B, position_C - position_A);
                glm::vec3 cross_BCD = glm::cross(position_D - position_C, position_B - position_D);

                float cross_ABC_length = glm::length(cross_ABC);

                if (cross_ABC_length > 1e-6f) {
                    glm::vec3 normal_ABC = cross_ABC / cross_ABC_length;
                    float area_ABC = 0.5f * cross_ABC_length;
                    glm::vec3 vertexForce_ABC = area_ABC * glm::dot(normal_ABC, windForce) * (normal_ABC / 3.0f);
                    for (int index : {index_A, index_B, index_C}) {
                        particles[index].surfaceNormal += normal_ABC;
                        particles[index].acceleration += vertexForce_ABC * particles[index].inverseMass;
                    }
                }

                float cross_BCD_length = glm::length(cross_BCD);
                
                if (cross_BCD_length > 1e-6f) {
                    glm::vec3 normal_BCD = cross_BCD / cross_BCD_length;
                    float area_BCD = 0.5 * cross_BCD_length;
                    glm::vec3 vertexForce_BCD = area_BCD * glm::dot(normal_BCD, windForce) * (normal_BCD / 3.0f);
                    for (int index : {index_B, index_C, index_D}) {
                        particles[index].surfaceNormal += normal_BCD;
                        particles[index].acceleration += vertexForce_BCD * particles[index].inverseMass;
                    }
                }
                

            }
        }

        // Update Particles using verlet integration, velocity given by p_position - p.prevPosition
        for (auto& p : particles) {

            // Normalize Surface Normal For lighting
            if (glm::dot(p.surfaceNormal, p.surfaceNormal) > 1e-6f) {
                p.surfaceNormal = glm::normalize(p.surfaceNormal);
            }

            if (p.inverseMass == 0.0f) {
                p.acceleration = glm::vec3(0.0f);
                continue;
            }
            p.acceleration += glm::vec3(0.0f, -9.81f, 0.0f);
            glm::vec3 temp = p.position;
            p.position = p.position + (p.position - p.prevPosition) * 0.98f + (p.acceleration * dt * dt);
            p.prevPosition = temp;

            p.acceleration = glm::vec3(0.0f);
        }
        
        // Constraint correction
        int constraintIterations = 5;
        for (int i = 0; i < constraintIterations; ++i) {
            for (auto& c : constraints) {
                // Get the Difference Vector and the Magnitude
                
                Particle& particle_1 = particles[c.point_1];
                Particle& particle_2 = particles[c.point_2];
                glm::vec3 delta = particle_2.position - particle_1.position;

                float delta_length = glm::length(delta);
                float totalWeight = particle_1.inverseMass + particle_2.inverseMass;

                if ((delta_length <= 1e-6f) || (totalWeight == 0.0f)) {
                    continue;
                }
                // Correct it proportionally so if distance is larger than original we move each vector closer, otherwise each apart
                glm::vec3 correction = 0.5f * ((delta_length - c.restLength) / delta_length) * delta * c.stiffness;

                // Inverse Mass update it equally 50% each if one is not pinned otherwise 100%
                particle_1.position += correction * (particle_1.inverseMass / totalWeight);
                particle_2.position -= correction * (particle_2.inverseMass / totalWeight);
                

            }
        }

        // 1st Set our VBO as buffer slot and then we copy the new positions from the CPU to the GPU
        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferSubData(GL_ARRAY_BUFFER, 0, particles.size() * sizeof(Particle),particles.data());

        // Bind our shader prgram
        ourShader.use();

        // Apply MVP Matrices
        ourShader.setMat4("model", model);
        ourShader.setMat4("view", view);
        ourShader.setMat4("projection", projection);

        // Bind VAO and configure render mode
        glBindVertexArray(VAO);
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
        
        // Last, we draw on the screen
        glDrawElements(GL_TRIANGLES, indices.size(), GL_UNSIGNED_INT, 0);
        processInput(window);

        glfwPollEvents();
        // Swap the background screen buffer with the visible one
        glfwSwapBuffers(window);

        
    }

    // 6. Clean up everything when the window closes
    glfwTerminate();
    return 0;
}
