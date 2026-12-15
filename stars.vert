#version 430 core

uniform mat4 model_matrix;
uniform mat4 view_proj_matrix;
uniform float scale;

layout(location = 0) in vec3 position;
layout(location = 3) in vec3 color;

out vec3 star_color;

void main() {
	float dist = length(position);
	gl_PointSize = (scale * 2e13) / dist;
	gl_Position = view_proj_matrix * vec4(position, 1);
	star_color = color;
}
