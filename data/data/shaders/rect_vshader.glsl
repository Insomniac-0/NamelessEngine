#version 330 core

layout (location = 0) in vec4 i2v_rect;


uniform vec3 u_color;

void main()
{
	gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0f);
}