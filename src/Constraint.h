#pragma once

#include <vector>
#include <glm/glm/glm.hpp>
#include "Particle.h"

struct Constraint {
	int point_1;
	int point_2;
	float restLength;
	float stiffness;

	Constraint(int p1, int p2, const std::vector<Particle>& particles, float stiff = 1.0f) {
		point_1 = p1;
		point_2 = p2;
		restLength = glm::distance(particles[p1].position, particles[p2].position);
		stiffness = stiff;
	}
};