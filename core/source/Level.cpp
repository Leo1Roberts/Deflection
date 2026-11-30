#include "Level.h"

#define GLM_ENABLE_EXPERIMENTAL
#include "glm/gtx/norm.hpp"
#include "glm/gtx/transform.hpp"


Level::Level(int number) : number(number) {
	rng.seed(hashSeed((unsigned int)number));

	// Generate a random universe rotation matrix using randomIntInRange
	float rx = glm::radians((float)randomIntInRange(0, 360));
	float ry = glm::radians((float)randomIntInRange(0, 360));
	float rz = glm::radians((float)randomIntInRange(0, 360));

	glm::mat4 rot = glm::rotate(glm::mat4(1.0f), rx, glm::vec3(1.0f, 0.0f, 0.0f));
	rot = glm::rotate(rot, ry, glm::vec3(0.0f, 1.0f, 0.0f));
	rot = glm::rotate(rot, rz, glm::vec3(0.0f, 0.0f, 1.0f));
	universeRotation = glm::mat3(rot);

	constexpr float minPlanets = 25.f, maxPlanets = 70.f;
	int numPlanets = (int)(minPlanets + (maxPlanets - minPlanets) * (float)number / 99.f);

	planets.reserve(numPlanets);

	float radius = 500.f;
	glm::vec3 position = {
		(float)randomIntInRange(8000, 12000),
		(float)randomIntInRange(-5000, 5000),
		(float)randomIntInRange(-5000, 5000)
	};
	planets.emplace_back(radius, position, glm::mat3(1.f), col(180, 90, 100), true);

	for (int i = 1; i < numPlanets; i++) {
		radius = (float)randomIntInRange(300, 1000);

		bool clashing;
		do {
			clashing = false;

			position = {
				(float)randomIntInRange(-15000, 15000),
				(float)randomIntInRange(-5000, 5000),
				(float)randomIntInRange(-5000, 5000)
			};

			for (int j = 0; j < i; j++) {
				float minSeparation = radius + planets[j].radius + 300;
				if (length2(position - planets[j].position) < minSeparation * minSeparation) {
					clashing = true;
					break;
				}
			}
		} while (clashing);

		byte level = (byte)randomIntInRange(100, 255);

		// Generate a random universe rotation matrix using randomIntInRange
		rx = glm::radians((float)randomIntInRange(0, 360));
		ry = glm::radians((float)randomIntInRange(0, 360));
		rz = glm::radians((float)randomIntInRange(0, 360));
		rot = glm::rotate(glm::mat4(1.0f), rx, glm::vec3(1.0f, 0.0f, 0.0f));
		rot = glm::rotate(rot, ry, glm::vec3(0.0f, 1.0f, 0.0f));
		rot = glm::rotate(rot, rz, glm::vec3(0.0f, 0.0f, 1.0f));
		auto r = glm::mat3(rot);

		planets.emplace_back(radius, position, r, col(level, level, level));
	}

	bool clashing;
	do {
		clashing = false;

		shipStartingPosition = {
			(float)randomIntInRange(-14000, -12000),
			(float)randomIntInRange(-2500, 2500),
			(float)randomIntInRange(-2500, 2500)
		};

		for (const auto& p : planets) {
			float minSeparation = p.radius + 500;
			if (length2(shipStartingPosition - p.position) < minSeparation * minSeparation) {
				clashing = true;
				break;
			}
		}
	} while (clashing);
}


unsigned int Level::hashSeed(unsigned int seed) {
	seed ^= seed >> 16;
	seed *= 0x7feb352d;
	seed ^= seed >> 15;
	seed *= 0x846ca68b;
	seed ^= seed >> 16;
	return seed;
}

int Level::randomIntInRange(int min, int max) {
	std::uniform_int_distribution dist(min, max);
	return dist(rng);
}


