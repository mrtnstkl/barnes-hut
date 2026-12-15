#include "body.h"

#include <cmath>
#include <cstddef>
#include <numbers>
#include <random>

#include <Shader.h>
#include <glm/geometric.hpp>

#include "constants.h"


void BodyVertex::configure_vao(GLuint vao, GLuint vbo, GLuint vib)
{
	glBindVertexArray(vao);
	glBindBuffer(GL_ARRAY_BUFFER, vbo);
	// position
	glEnableVertexAttribArray(dodo::shader::input_locations::vertex_position);
	glVertexAttribPointer(dodo::shader::input_locations::vertex_position, 3, GL_FLOAT, GL_FALSE, sizeof(BodyVertex),
						  (void *)offsetof(BodyVertex, pos));
	// color
	glEnableVertexAttribArray(dodo::shader::input_locations::custom);
	glVertexAttribPointer(dodo::shader::input_locations::custom, 3, GL_FLOAT, GL_FALSE, sizeof(BodyVertex),
						  (void *)offsetof(BodyVertex, color));
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, vib);
	glBindVertexArray(0);
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
}

void Body::move() { pos += vel; }

void Body::move(dvec3 force)
{
	vel += force * (1.0 / mass);
	pos += vel;
}

void Body::move(dvec3 force, double seconds)
{
	vel += force * (1.0 / mass) * seconds;
	pos += vel * seconds;
}

BodyVertex Body::vertex() { return BodyVertex{pos, color}; }


Body BodyGenerator::generate_body() const
{
	thread_local static std::mt19937 gen(std::random_device{}());
	std::uniform_real_distribution<double> dist;

	Body body;
	body.mass = std::uniform_real_distribution<double>(min_mass, max_mass)(gen);

	if (body_color.has_value())
		body.color = body_color.value();
	else
		body.color = dvec3{dist(gen), dist(gen), dist(gen)};

	// position
	const double theta = 2. * std::numbers::pi * dist(gen);
	const double phi = std::acos(2. * dist(gen) - 1.);
	const double r = cluster_radius * std::pow(dist(gen), cluster_distribution);
	body.pos = cluster_center + dvec3{
		r * std::sin(phi) * std::cos(theta),
		r * std::sin(phi) * std::sin(theta),
		r * std::cos(phi)
	};

	body.vel = cluster_velocity;

	return body;
}

BodyGenerator::BodyGenerator(float min_mass, float max_mass, float cluster_radius, float cluster_distribution,
							 dvec3 cluster_center, dvec3 cluster_velocity)
	: min_mass(min_mass)
	, max_mass(max_mass)
	, cluster_radius(cluster_radius)
	, cluster_distribution(cluster_distribution)
	, cluster_center(cluster_center)
	, cluster_velocity(cluster_velocity)
{
}


void BodyGenerator::add(Body body) { bodies_.push_back(body); }

void BodyGenerator::generate_bodies(size_t amount)
{
	for (size_t i = 0; i < amount; ++i)
		bodies_.push_back(generate_body());
}

std::vector<Body> &BodyGenerator::bodies() { return bodies_; }

void BodyGenerator::calculate_velocities()
{
	thread_local static std::mt19937 gen(std::random_device{}());
	std::uniform_real_distribution<double> dist;
	double cluster_mass = 0;
	for (const Body &b : bodies_)
		cluster_mass += b.mass;

	for (Body &body : bodies_)
	{
		const dvec3 vec_center = glm::normalize(body.pos - cluster_center);
		const dvec3 vec_rand = dvec3(dist(gen), dist(gen), dist(gen));
		const dvec3 vec_norm = glm::normalize(glm::cross(vec_center, vec_rand));

		const double naive_orbital_vel = sqrt(G * cluster_mass / glm::length(body.pos - cluster_center));
		body.vel = cluster_velocity + vec_norm * naive_orbital_vel;
	}
}
