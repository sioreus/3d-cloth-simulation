#pragma once
#include <glm/glm/glm.hpp>

struct Particle {
	glm::vec3 position;
	glm::vec3 prevPosition;
	glm::vec3 acceleration = glm::vec3(0.0f);
	glm::vec3 surfaceNormal;

	float inverseMass = 1.0f;

	Particle(glm::vec3 startPosition, glm::vec3 surfaceNorm = glm::vec3(0.0f), float mass = 1.0f) :
		position(startPosition), prevPosition(startPosition), surfaceNormal(surfaceNorm), inverseMass(mass) {
	}

};