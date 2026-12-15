#pragma once

#include <vector>

#include <Egg.h>
#include <Mesh.h>
#include <Model.h>
#include <Renderer.h>
#include <Shader.h>
#include <Text.h>

#include "body.h"
#include "constants.h"


class Simulation : public egg::application
{
	struct
	{
		int config;
		double size = AU; // size of the viewed area (edge length)
		double tree_size = size;
		double approx = 0.5;
		double time_steps = HOUR;
		float body_scale = 1;

		bool follow_body = false;
		size_t target = 0;
		bool pause = false;
		double time_scale = 1.f;
		double clock = 0.f;
	} params;

	struct
	{
		dvec3 position;
		double azimuth, polar, distance;
		float fov = 90, ratio = 1, near = 1e7, far;
	} camera {};



	// array that holds all bodies that will be simulated
	std::vector<Body> bodies;

	dodo::renderer *renderer;
	dodo::shader::shader_program *star_shader;
	dodo::model *stars_model;
	dodo::mesh<BodyVertex> *mesh;
	dodo::text_block *text;

	void generate_bodies(int config);

	void scene_init() override;
	void scene_destroy() override;
	void update() override;

	void on_key(GLFWwindow* window, int key, int scan_code, int action, int mods) override;
	void on_cursor_pos(GLFWwindow *window, double x_pos, double y_pos) override;
	void on_scroll(GLFWwindow *window, double x_offset, double y_offset) override;
	void on_framebuffer_size_change(GLFWwindow *window, int width, int height) override;

public:
	Simulation(int config = 1);
};
