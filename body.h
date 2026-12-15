#pragma once

#include <optional>
#include <vector>

#include <Mesh.h>

#include "constants.h"


struct BodyVertex
{
	vec3 pos;
	vec3 color;

	static void configure_vao(GLuint vao, GLuint vbo, GLuint vib);
	static constexpr GLuint first_free_input_location = 6;
};

struct Body
{
	double mass;
	dvec3 pos;
	dvec3 vel;

	vec3 color;

	bool active = true;

	void move();
	void move(dvec3 force);
	void move(dvec3 force, double seconds);

	BodyVertex vertex();
};


class BodyGenerator
{
public:
	float min_mass;
	float max_mass;
	float cluster_distribution;
	float cluster_radius;
	dvec3 cluster_center;
	dvec3 cluster_velocity;
	std::optional<dvec3> body_color;

private:
	std::vector<Body> bodies_;

	Body generate_body() const;

public:
	BodyGenerator(float min_mass = .5 * M, float max_mass = 1.5 * M, float cluster_radius = AU,
				  float cluster_distribution = .6, dvec3 cluster_center = {0, 0, 0},
				  dvec3 cluster_velocity = {0, 0, 0});


	void add(Body body);
	void generate_bodies(size_t amount);

	std::vector<Body> &bodies();

	void calculate_velocities();
};
