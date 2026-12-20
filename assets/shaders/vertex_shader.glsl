#version 330 core

in vec4 al_pos;
in vec4 al_color;
in vec2 al_texcoord;
uniform mat4 al_projview_matrix;
out vec2 vTexCoord;
out vec4 vColor;

void main()
{
	vColor = al_color;
	vTexCoord = al_texcoord;
	gl_Position = al_projview_matrix * al_pos;
}
