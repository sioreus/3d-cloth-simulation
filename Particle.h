#pragma once
#include <glm/glm/glm.hpp>

struct Particle {
	glm::vec3 position;
	glm::vec3 prevPosition;
	glm::vec3 acceleration = glm::vec3(0.0f);

	bool isPinned = false;

	Particle(glm::vec3 startPosition, bool pinned = false) :
		position(startPosition), prevPosition(startPosition), isPinned(pinned) {
	}

};