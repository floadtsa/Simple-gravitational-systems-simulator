#include <iostream>
#include "point_mass.h"
#include "calculation.h"
#include "global.h"
#include "graphics.h"

/*
	THIS IS THE MAIN FILE OF THE SGSS OR FILE FOR CONFIGURATIONG GRASVITATIONAL SYSTEMS YOU NEED

	for changing main simulation parameters,
	such as the length of the graphs, the size of the world,
	or the number of bodiess refer to global.h in include directory

	Implementation of each method in calculation.h in include directory
*/

int main()
{
	GraphicsHandler gh;
	ImageProcessor ip;
	
	PointMass point_masses[NUMBER_OF_POINT_MASSES]  = 
	{
		


/*		System of six bodies from which one is massive central one

		PointMass(1e28,0,0,0,0),
		PointMass(1e20,0, 400000000, -40000,0),
		PointMass(1e20,0, 100000000,  100000,0),
		PointMass(1e20,0, -30000000, -120000,0),
		PointMass(1e20,0,-100000000,  60000,0),
		PointMass(1e20,0,-250000000, -30000,3000)
*/
		

/*		Lagrangian particular equilateral solution

		PointMass(1e26,0,300000000,                               glm::sqrt((GRAVITATIONAL_CONSTANT*1e26)/(glm::sqrt(3)*300000000)),                                                 0),
		PointMass(1e26, -300000000*(glm::sqrt(3)/2),-300000000/2, glm::sqrt((GRAVITATIONAL_CONSTANT*1e26)/(glm::sqrt(3)*300000000))/-2, sqrt((GRAVITATIONAL_CONSTANT*1e26)/(glm::sqrt(3)*300000000))*(glm::sqrt(3)/2)),
		PointMass(1e26,  300000000*(glm::sqrt(3)/2),-300000000/2, glm::sqrt((GRAVITATIONAL_CONSTANT*1e26)/(glm::sqrt(3)*300000000))/-2, sqrt((GRAVITATIONAL_CONSTANT*1e26)/(glm::sqrt(3)*300000000))*(glm::sqrt(3)/-2))
*/
	};

/*  Example of how to change color of particular planet

	point_masses[0].graphics.SetColor(glm::vec3(1,0,0));
	
*/

	glClearColor(0,0,0, 1.0f);
	glfwSwapInterval(0);
	double timer = 0;
	int tick_counter = 0;

	//Start values calculation
	double start_energy = CalculateEnergy(point_masses);
	double start_momentum = glm::length(CalculateMomentum(point_masses));
	double start_angularmomentum = CalculateAngularMomentum(point_masses);
	double start_trajectory = glm::length(point_masses[2].position);

	//step
	double time = 0.8;

	//getting start acceleration
	CalculateAccelerations(point_masses);

	while(!glfwWindowShouldClose(gh.window))
	{
		if(!gh.stop)
		{
		//Here you can select a numerical method
		
        //Euler(point_masses, time);
		//RungeKutta4(point_masses, time);
		//VelocityVerlet(point_masses, time);
        
        }

        //here you can change the number of ticks after which calculations are performed
        if((int(timer/time) % 1000) == 0 || timer == 0)
        {

			//errosr calculation
    		double momentum_error = glm::length(CalculateMomentum(point_masses)) - start_momentum;
			double angularmomentum_error = CalculateAngularMomentum(point_masses) - start_angularmomentum;
			double energy_error = CalculateEnergy(point_masses) - start_energy;
			double trajectory_error = glm::abs(glm::length(point_masses[1].position) - start_trajectory);

        	//displaying errors on graphs
        	ip.Graph(gh, gh.Egr_texture, (glm::sign(energy_error) * std::log10(1+glm::abs(energy_error)/1e20))*20, timer);
        	ip.Graph(gh, gh.Mgr_texture, (glm::sign(momentum_error) * std::log10(1+glm::abs(momentum_error)/1e20))*20, timer);
        	ip.Graph(gh, gh.Agr_texture, (glm::sign(angularmomentum_error) * std::log10(1+glm::abs(angularmomentum_error)/1e20))*20, timer);
        	ip.Graph(gh, gh.Tgr_texture, (glm::sign(trajectory_error) * std::log10(1+glm::abs(trajectory_error)*1e5))*50, timer);

        		
        }

        /*you can display time in the terminal by this

        //here you can change the number of ticks after which time is displaing
        if((tick_counter % 100) == 0)
        	std::cout << timer << std::endl;
        
        */

        //here you can change the number of ticks after which trails are updating
        if((tick_counter % 100) == 0)
        {

        	for (int i = 0; i < NUMBER_OF_POINT_MASSES; i++)
        	{
        		point_masses[i].graphics.Trail(gh);
        		point_masses[i].graphics.Update(point_masses[i].position);
        	}
        }
        //here you can change the number of ticks after which planets and graphs are rendering
    	if(tick_counter == 10000)
    	{
    	   	glClear(GL_COLOR_BUFFER_BIT);

    	   	switch(gh.simstate)
    	   	{
    	   		case 0:
					ip.Render(gh, gh.cs_texture);
				break;
				case 1:
					ip.Render(gh, gh.Egr_texture);
				break;
				case 2:
					ip.Render(gh, gh.Mgr_texture);
				break;
				case 3:
					ip.Render(gh, gh.Agr_texture);
				break;
				case 4:
					ip.Render(gh, gh.Tgr_texture);
				break;
			}
			
    		tick_counter = 0;
    		if(gh.simstate == 0)
        	for(int i = 0; i < NUMBER_OF_POINT_MASSES; i++)
        	{
	        	point_masses[i].graphics.Render(gh);
        	}
        
			glfwSwapBuffers(gh.window);
		}
		tick_counter++;
		if(!gh.stop)
			timer+=time;
		
		glfwPollEvents();
	}
	
	return 0;
}
