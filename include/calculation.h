#pragma once

inline void CalculateAccelerations(PointMass* point_masses)
{  
	for(int i = 0; i < NUMBER_OF_POINT_MASSES; i++)
	{	
	point_masses[i].acceleration = glm::dvec2(0,0);
		for(int j = 0; j < NUMBER_OF_POINT_MASSES; j++)
		{
			if(i == j)
				continue;
			double m = point_masses[j].mass;
			glm::dvec2 r = point_masses[j].position - point_masses[i].position;
				
			double squared_distance = glm::dot(r,r);
			double distance = glm::sqrt(squared_distance);
			double full_acceleration = GRAVITATIONAL_CONSTANT * (m / squared_distance);
			point_masses[i].acceleration.x += full_acceleration * (r.x / distance);
			point_masses[i].acceleration.y += full_acceleration * (r.y / distance);
		}
	}
}
inline void Euler(PointMass* point_masses, double time)
{
	CalculateAccelerations(point_masses);
	for (int i = 0; i < NUMBER_OF_POINT_MASSES; i++)
	{
		point_masses[i].position += point_masses[i].velocity * time;
	    point_masses[i].velocity += point_masses[i].acceleration * time;
	}
}

inline void VelocityVerlet(PointMass* point_masses, double time)
{	
	glm::dvec2 past_acceleration[NUMBER_OF_POINT_MASSES];
	for (int i = 0; i < NUMBER_OF_POINT_MASSES; i++)
	{
		point_masses[i].position += (point_masses[i].velocity * time) + (point_masses[i].acceleration * time * time * 0.5);
		past_acceleration[i] = point_masses[i].acceleration;
	}
	CalculateAccelerations(point_masses);
	for (int i = 0; i < NUMBER_OF_POINT_MASSES; i++)
	{
		point_masses[i].velocity += 0.5 * (past_acceleration[i] + point_masses[i].acceleration) * time;
	}

}
inline void RungeKutta4(PointMass* point_masses, double time)
{
	double kx[NUMBER_OF_POINT_MASSES][4];
	double lx[NUMBER_OF_POINT_MASSES][4];
	
	double ky[NUMBER_OF_POINT_MASSES][4];
	double ly[NUMBER_OF_POINT_MASSES][4];
	
	glm::dvec2 true_position[NUMBER_OF_POINT_MASSES];
	
	for (int i = 0; i < NUMBER_OF_POINT_MASSES; i++)
		true_position[i] = point_masses[i].position;

	for (int i = 0; i < NUMBER_OF_POINT_MASSES; i++)
	{
		kx[i][0] = point_masses[i].velocity.x * time;
		lx[i][0] = point_masses[i].acceleration.x * time;

		ky[i][0] = point_masses[i].velocity.y * time;
		ly[i][0] = point_masses[i].acceleration.y * time;
		
		point_masses[i].position.x += kx[i][0]/2;
		point_masses[i].position.y += ky[i][0]/2;
	}
	CalculateAccelerations(point_masses);
	for (int i = 0; i < NUMBER_OF_POINT_MASSES; i++)
	{
		kx[i][1] = (point_masses[i].velocity.x + lx[i][0]/2) * time;
		lx[i][1] = point_masses[i].acceleration.x * time;

		ky[i][1] = (point_masses[i].velocity.y + ly[i][0]/2) * time;
		ly[i][1] = point_masses[i].acceleration.y * time;

		point_masses[i].position.x = true_position[i].x + kx[i][1]/2;
		point_masses[i].position.y = true_position[i].y + ky[i][1]/2;
	}
	CalculateAccelerations(point_masses);
	for (int i = 0; i < NUMBER_OF_POINT_MASSES; i++)
	{
		kx[i][2] = (point_masses[i].velocity.x + lx[i][1]/2) * time;
		lx[i][2] = point_masses[i].acceleration.x * time;

		ky[i][2] = (point_masses[i].velocity.y + ly[i][1]/2) * time;
		ly[i][2] = point_masses[i].acceleration.y * time;

		point_masses[i].position.x = true_position[i].x + kx[i][2];
		point_masses[i].position.y = true_position[i].y + ky[i][2];
	}
	CalculateAccelerations(point_masses);
	for (int i = 0; i < NUMBER_OF_POINT_MASSES; i++)
	{
		kx[i][3] = (point_masses[i].velocity.x + lx[i][2]) * time;
		lx[i][3] = point_masses[i].acceleration.x * time;

		ky[i][3] = (point_masses[i].velocity.y + ly[i][2]) * time;
		ly[i][3] = point_masses[i].acceleration.y * time;
	}
	for (int i = 0; i < NUMBER_OF_POINT_MASSES; i++)
	{
		point_masses[i].position.x = true_position[i].x + (kx[i][0]+2*kx[i][1]+2*kx[i][2]+kx[i][3])/6;
		point_masses[i].position.y = true_position[i].y + (ky[i][0]+2*ky[i][1]+2*ky[i][2]+ky[i][3])/6;

		point_masses[i].velocity.x += (lx[i][0]+2*lx[i][1]+2*lx[i][2]+lx[i][3])/6;
		point_masses[i].velocity.y += (ly[i][0]+2*ly[i][1]+2*ly[i][2]+ly[i][3])/6;
	}
	CalculateAccelerations(point_masses);
}
inline double CalculateEnergy(PointMass* point_masses)
{
	double energy = 0;
	for (int i = 0; i < NUMBER_OF_POINT_MASSES; i++)
	{
		double potential_energy = 0;
		double kinetic_energy = 0;

		kinetic_energy = (glm::dot(point_masses[i].velocity, point_masses[i].velocity) * point_masses[i].mass) / 2.0;
        	
		double m1 = point_masses[i].mass;
			
		for(int j = i + 1; j < NUMBER_OF_POINT_MASSES; j++)
		{
			double m2 = point_masses[j].mass;
			glm::dvec2 r = point_masses[j].position - point_masses[i].position;
			double distance = glm::sqrt(glm::dot(r,r));
			potential_energy -= GRAVITATIONAL_CONSTANT * ((m1*m2)/distance);
		}
		energy += kinetic_energy + potential_energy;
	}
	return energy;
}
inline glm::dvec2 CalculateMomentum(PointMass* point_masses)
{
	glm::dvec2 momentum(0);
	for (int i = 0; i < NUMBER_OF_POINT_MASSES; i++)
	{
		momentum += point_masses[i].mass * point_masses[i].velocity;
	}
	return momentum;
}
inline double CalculateAngularMomentum(PointMass* point_masses)
{
	double angular_momentum = 0;
	for (int i = 0; i < NUMBER_OF_POINT_MASSES; i++)
	{
		angular_momentum += point_masses[i].mass * (point_masses[i].position.x * point_masses[i].velocity.y - point_masses[i].position.y * point_masses[i].velocity.x);
	}
	return angular_momentum;
}

