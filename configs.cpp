#include <iostream>

#include <Material.h>

#include "app.h"
#include "body.h"


void Simulation::generate_bodies(int config)
{
	bodies.clear();
	switch (config)
	{
	case 1:
		{
			Body sun(1.989e30, vec3(0, 0, 0), vec3(0, 0, 0), dodo::color::YELLOW);
			Body earth(5.972e24, vec3(148e9, 0, 0), vec3(0, 29.29e3, 0), dodo::color::BLUE);
			Body mercury(3.301e23, vec3(-46.0e9, 0, 0), vec3(0, -47.87e3, 0), dodo::color::RED);
			Body moon(1700e3, vec3(148e9 + 365e6, 0, 0), vec3(0, 29.29e3 + 1.0e3, 0), dodo::color::GREEN);
			Body mars(6.418e23, vec3(-1.666 * AU, 0, 0), vec3(0, -21970, 0), dodo::color::ORANGE);
			Body venus(3.301e23, vec3(0.728 * AU, 0, 0), vec3(0, 34780, 0), dodo::color::GRAY);
			params.time_steps = 20 * MINUTE;
			params.approx = 1;
			params.tree_size = params.size = 5 * AU;
			bodies = {sun, earth, moon, mars, mercury, venus};
			break;
		}
	case 2:
		{
			params.time_steps = 6 * HOUR;
			params.approx = 0.8;
			params.tree_size = params.size = 50 * AU;
			params.tree_size = params.size * 10;
			BodyGenerator cluster(M, M, params.size / 2.f, 0.8);
			cluster.cluster_center = {0, 0, 0};
			cluster.generate_bodies(15000);
			cluster.calculate_velocities();
			bodies = std::move(cluster.bodies());
			break;
		}
	case 3:
		{
			params.time_steps = 3 * HOUR;
			params.approx = 0.5;
			params.tree_size = params.size = 50 * AU;
			params.tree_size = params.size * 10;
			BodyGenerator c(5 * M, 10 * M, params.size / 2, 0.3);
			c.generate_bodies(50000);
			c.calculate_velocities();
			bodies = std::move(c.bodies());
			break;
		}
	case 4:
		{
			params.time_steps = 4 * HOUR;
			params.approx = 0.5;
			params.tree_size = params.size = 50 * AU;
			BodyGenerator c(5 * M, 10 * M, params.size / 3, 0.3);
			c.generate_bodies(100000);
			c.calculate_velocities();
			bodies = std::move(c.bodies());
			break;
		}
	case 5:
		{
			params.time_steps = HOUR;
			params.approx = 0.7;
			params.size = 50 * AU;
			params.tree_size = params.size * 10;
			BodyGenerator c1(0.5 * M, 1.5 * M, params.size / 3, 0.5, vec3(params.size * -0.4, params.size * -0.4, 0.0));
			BodyGenerator c2(0.5 * M, 1.5 * M, params.size / 3, 0.5, vec3(params.size * +0.4, params.size * +0.4, 0.0));
			c1.body_color = dodo::color::ORANGE;
			c2.body_color = dodo::color::CYAN;
			c1.generate_bodies(10000);
			c2.generate_bodies(10000);
			c1.calculate_velocities();
			c2.calculate_velocities();
			auto black_hole = Body(1e5 * M, vec3(0), vec3(0), dodo::color::RED);
			bodies.push_back(black_hole);
			for (auto &b : c1.bodies())
				bodies.push_back(b);
			for (auto &b : c2.bodies())
				bodies.push_back(b);
			break;
		}
	case 6:
		{
			params.time_steps = 6 * HOUR;
			params.approx = 0.8;
			params.size = 30 * AU;
			params.tree_size = params.size * 10;
			BodyGenerator c1(0.5 * M, 1.5 * M, params.size / 3, 0.5, vec3(params.size * -0.2, params.size * -0.2, 0.0),
							 vec3(0));
			BodyGenerator c2(0.5 * M, 1.5 * M, params.size / 3, 0.5, vec3(params.size * +0.2, params.size * +0.2, 0.0),
							 vec3(0));
			c1.body_color = dodo::color::ORANGE;
			c2.body_color = dodo::color::CYAN;
			c1.generate_bodies(10000);
			c2.generate_bodies(10000);
			c1.calculate_velocities();
			c2.calculate_velocities();
			for (auto &b : c1.bodies())
				bodies.push_back(b);
			for (auto &b : c2.bodies())
				bodies.push_back(b);
			break;
		}
	case 7:
		{
			params.time_steps = 1 * DAY;
			params.approx = 0.9;
			params.tree_size = params.size = 100 * AU;
			params.tree_size = params.size * 10;
			BodyGenerator c1(0.5 * M, 1.5 * M, params.size / 3, 0.5, vec3(params.size * -0.2, params.size * -0.2, 0.0),
							 vec3(0));
			BodyGenerator c2(5 * M, 10 * M, params.size / 3, 0.5, vec3(params.size * +0.15, params.size * +0.15, 0.0),
							 vec3(0));
			c1.body_color = dodo::color::ORANGE;
			c2.body_color = dodo::color::CYAN;
			c1.generate_bodies(10000);
			c2.generate_bodies(10000);
			for (auto &b : c1.bodies())
				bodies.push_back(b);
			for (auto &b : c2.bodies())
				bodies.push_back(b);
			break;
		}
	case 8:
		{
			params.time_steps = DAY;
			params.approx = 0.9;
			params.tree_size = params.size = 100 * AU;
			params.tree_size = params.size * 10;
			BodyGenerator c3(M, M, params.size / 4, 0, vec3(params.size * -0.2, params.size * +0.2, 0.0), vec3(0));
			BodyGenerator c1(M, M, params.size / 4, 0.2, vec3(params.size * +0.2, params.size * +0.2, 0.0), vec3(0));
			BodyGenerator c4(M, M, params.size / 4, 0.8, vec3(params.size * -0.2, params.size * -0.2, 0.0), vec3(0));
			BodyGenerator c2(M, M, params.size / 4, 5, vec3(params.size * +0.2, params.size * -0.2, 0.0), vec3(0));
			c1.body_color = dodo::color::ORANGE;
			c2.body_color = dodo::color::CYAN;
			c3.body_color = dodo::color::GREEN;
			c4.body_color = dodo::color::RED;
			c1.generate_bodies(4000);
			c2.generate_bodies(4000);
			c3.generate_bodies(4000);
			c4.generate_bodies(4000);
			for (auto &b : c1.bodies())
				bodies.push_back(b);
			for (auto &b : c2.bodies())
				bodies.push_back(b);
			for (auto &b : c3.bodies())
				bodies.push_back(b);
			for (auto &b : c4.bodies())
				bodies.push_back(b);
			break;
		}
	case 9:
		{
			params.time_steps = DAY;
			params.approx = 0.9;
			params.tree_size = params.size = 200 * AU;
			params.tree_size = params.size * 10;
			BodyGenerator c1(0.5 * M, 0.6 * M, params.size / 4, 0.5, vec3(0), vec3(0));
			BodyGenerator c2(10 * M, 15 * M, params.size / 32, 0.3, vec3(params.size / -3, params.size / -3, 0),
							 vec3(2e6, 2e6, 0));
			c1.body_color = dodo::color::ORANGE;
			c2.body_color = dodo::color::CYAN;
			c1.generate_bodies(9000);
			c2.generate_bodies(6000);
			c1.calculate_velocities();
			c2.calculate_velocities();
			for (auto &b : c1.bodies())
				bodies.push_back(b);
			for (auto &b : c2.bodies())
				bodies.push_back(b);
			break;
		}
	default:
		std::cerr << "<Simulation::generate_bodies> invalid config: " << config << '\n';
		error_ = true;
	}
	mesh->vertices().resize(bodies.size());
	mesh->set_vertex_count(bodies.size());
	mesh->allocate_buffers();
	params.clock = 0;
}
