#include "app.h"

#include <cmath>
#include <format>
#include <iostream>
#include <memory>
#include <span>

#include <GLFW/glfw3.h>
#include <Material.h>
#include <Text.h>
#include <Texture.h>
#include <glm/ext/matrix_float4x4.hpp>

#include "constants.h"
#include "treenode.h"


int main(int argc, char **argv)
{
	int config = 5;
	if (argc > 2)
	{
		std::cerr << "Usage: " << argv[0] << " [config]\n";
		return 1;
	}
	else if (argc == 2)
	{
		config = std::stoi(argv[1]);
	}

	Simulation app(config);
	app.run();
	return 0;
}


Simulation::Simulation(int config)
{
	params.config = config;
	settings.title = "Barnes Hut Simulation";
	settings.width = 800;
	settings.height = 800;
	settings.resizeable = true;
}


void Simulation::scene_init()
{
	egg::application::scene_init();
	mesh = new dodo::mesh<BodyVertex>;
	constexpr float scale = 1;

	generate_bodies(params.config);

	// -- rendering setup ----
	renderer = new dodo::renderer;
	renderer->set_camera(nullptr); // we set it manually later
	renderer->set_clear_color(dodo::color::BLACK);
	stars_model = new dodo::model(mesh);
	stars_model->scale(dvec3{scale});
	dodo::materials::standard material;
	material.texture = std::make_shared<dodo::texture>(dodo::texture::from_image_file("star.png"));
	stars_model->set_material(material);
	camera.distance = params.size * 0.5 * scale;
	camera.far = params.size * 4 * scale;
	star_shader = new dodo::shader::shader_program("stars.vert", "stars.frag");
	if (!star_shader->ready())
	{
		std::cerr << "<Simulation::scene_init> " << star_shader->error_msg();
		error_ = true;
		return;
	}
	star_shader->set_uniform<"scale">(1.f);
	star_shader->set_uniform<"color">(1.f, 1.f, 1.f);
	text = new dodo::text_block(6, 32);
}

void Simulation::scene_destroy() { egg::application::scene_destroy(); }

void Simulation::update()
{
	constexpr int steps_per_render = 1;

	const double time_step = std::pow(params.time_steps, params.time_scale);
	// siumlation step
	for (int i = 0; i < steps_per_render && !params.pause; ++i)
	{
		TreeNode simulationTree(dvec3{0}, params.tree_size, bodies);
		#pragma omp parallel for schedule(guided)
		for (size_t i = 0; i < bodies.size(); ++i)
		{
			Body &b = bodies[i];
			if (b.active)
				b.move(simulationTree.calculate_force(b, params.approx), time_step);
		}
		params.clock += time_step;
		TreeNodePool::release();
	}

	// update camera position if following a body
	if (params.follow_body)
		camera.position = bodies[params.target].pos;
	// compute camera position
	const dvec3 forward =
		dvec3{cos(camera.polar) * -sin(camera.azimuth), sin(camera.polar), cos(camera.polar) * cos(camera.azimuth)};
	const dvec3 camera_position = forward * camera.distance + camera.position;

	size_t active_bodies = 0;
	auto vertices = mesh->vertex_view();
	for (size_t i = 0; i < bodies.size(); ++i)
	{
		vertices[i].pos = bodies[i].pos - camera_position;
		vertices[i].color = bodies[i].color;
		active_bodies += bodies[i].active ? 1 : 0;
	}

	mesh->sort_vertices([](const BodyVertex &a, const BodyVertex &b) -> bool
						{ return glm::dot(a.pos, a.pos) > glm::dot(b.pos, b.pos); });
	mesh->update_buffer_data();
	text->clear();
	*text << "\nBodies: " << active_bodies << " / " << bodies.size();
	*text << "\n" << 1.f / delta << "fps";
	*text << std::format("\nDay {} {:02}:{:02}:{:02}", int(params.clock) / DAY,
        int(params.clock / HOUR) % 24, int(params.clock / MINUTE) % 60, int(params.clock) % 60);

	// view matrix
	const glm::mat4 view_matrix = glm::lookAt(vec3(0.0f), -vec3(forward), vec3(0, 1, 0));
	const glm::mat4 view_proj_matrix =
		glm::perspective(glm::radians(camera.fov), camera.ratio, camera.near, camera.far) * view_matrix;
	star_shader->set_uniform<"view_proj_matrix">(view_proj_matrix);

	renderer->clear();
	renderer->prepare_state(dodo::renderer::render_flags::points | dodo::renderer::render_flags::blend |
							dodo::renderer::render_flags::depth_test);
	glDepthMask(GL_FALSE);
	renderer->next_call_enable(dodo::renderer::render_flags::points);
	renderer->render_model(*stars_model, *star_shader, true);
	glDepthMask(GL_TRUE);
	renderer->render_text(*text, {}, 4);
}

void Simulation::on_key(GLFWwindow* window, int key, int scan_code, int action, int mods)
{
	application::on_key(window, key, scan_code, action, mods);
	if (key == GLFW_KEY_SPACE && action == GLFW_PRESS)
		params.pause = !params.pause;
	if (key == GLFW_KEY_C && action == GLFW_PRESS)
		params.follow_body = !params.follow_body;
	if (key == GLFW_KEY_G && action == GLFW_PRESS)
		generate_bodies(params.config);
	if (key == GLFW_KEY_X && action == GLFW_PRESS)
	{
		params.follow_body = false;
		camera.position = dvec3{0};
	}
	if (key >= GLFW_KEY_1 && key <= GLFW_KEY_9 && action == GLFW_PRESS)
	{
		params.config = key - GLFW_KEY_0;
		generate_bodies(params.config);
	}
}

void Simulation::on_cursor_pos(GLFWwindow *window, double x_pos, double y_pos)
{
	if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) != GLFW_PRESS)
	{
		mouse.pressed = false;
		return;
	}
	if (mouse.pressed)
	{
		const double rotate_angle = -.005;
		camera.azimuth += rotate_angle * (mouse.x - x_pos);
		camera.polar += rotate_angle * (mouse.y - y_pos);
		mouse.x = x_pos;
		mouse.y = y_pos;
	}
	else
	{
		mouse.x = x_pos;
		mouse.y = y_pos;
		mouse.pressed = true;
	}
}

void Simulation::on_scroll(GLFWwindow *window, double x_offset, double y_offset)
{
	if (glfwGetKey(window, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS)
	{
		params.time_scale += y_offset * .02;
	}
	else
	{
		const float zoom_distance = camera.distance * y_offset * -0.1;
		camera.distance += zoom_distance;
	}
}

void Simulation::on_framebuffer_size_change(GLFWwindow *window, int width, int height)
{
	if (height == 0 || width == 0)
		return; // ignore minimize
	glViewport(0, 0, width, height);
	camera.ratio = float(width) / float(height);
}
