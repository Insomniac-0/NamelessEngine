#version 430 core

layout (location = 0) in vec3 i2v_position;
layout (location = 1) in vec3 i2v_normal;
layout (location = 2) in vec2 i2v_texcoord;
layout (location = 3) in vec4 i2v_color;

layout (location = 4) in mat4 i2v_matrix_transform;

out vec3 v2f_normal;
out vec3 v2f_frag_pos;
out vec2 v2f_texcoord;
out vec4 v2f_color;




uniform mat4 u_transform;
uniform mat4 u_view;
uniform mat4 u_projection;
uniform vec3 u_light_pos;

void main()
{
  v2f_normal = i2v_normal;
  v2f_texcoord = i2v_texcoord;
  v2f_color = i2v_color;
  
  v2f_frag_pos = vec3(u_transform * vec4(i2v_position, 1.0));
  gl_Position = u_projection * u_view * u_transform * vec4(i2v_position, 1.0f);
}