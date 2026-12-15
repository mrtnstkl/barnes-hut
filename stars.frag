#version 430 core

uniform sampler2D color_texture;

in vec3 star_color;

out vec4 fragColor;

void main() {
	float value = texture(color_texture, gl_PointCoord).r;
	vec3 color = mix(star_color, vec3(1,1,1), value);
	fragColor = vec4(color, value);
}
