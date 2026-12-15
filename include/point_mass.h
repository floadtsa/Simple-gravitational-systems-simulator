#pragma once
#include <glm/glm.hpp>
#include "graphics.h"

struct PointMass
{
	double mass;
	glm::dvec2 position;
	glm::dvec2 velocity;
	glm::dvec2 acceleration = glm::dvec2(0,0);

	PointMassGraphics graphics;

	PointMass(double m, double x, double y, double vx, double vy)
		: mass(m), position(glm::dvec2(x,y)), velocity(glm::dvec2(vx,vy)){}
};

