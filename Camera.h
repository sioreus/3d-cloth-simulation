#pragma once
#include <glad/glad.h>
#include <glm/glm/glm.hpp>
#include <glm/glm/gtc/matrix_transform.hpp>
#include <glm/glm/gtc/type_ptr.hpp>
#include <string>

class Camera {
public:
	glm::vec3 worldUp = glm::vec3(0.0f, 1.0f, 0.0f);
	glm::vec3 cameraPosition = glm::vec3(2.0f, 2.0f, 2.0f);
	glm::vec3 cameraFront = glm::vec3(1.0f, -1.0f, 0.0f);
	glm::vec3 cameraRight = glm::normalize(glm::cross(cameraFront, worldUp));
	
	float cameraPitch = 0.0f;
	float cameraYaw = -90.0f;

	float mouseSensitivity = 10.0f;
	float cameraMovementSpeed = 15.0f;
	float cameraZoom = 3.0f;

	Camera();

private:
	void updateCameraVectors();
};