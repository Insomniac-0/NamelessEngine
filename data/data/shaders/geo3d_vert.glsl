#version 430 core

//~ Per Instance
layout (location = 0) in mat4 i2v_matrix_transform;
layout (location = 4) in vec4 i2v_src_rect;

//~ Mesh Data
layout (location = 10) in vec3 i2v_position;
layout (location = 11) in vec3 i2v_normal;
layout (location = 12) in vec2 i2v_texcoord;


out vec3 v2f_normal;
out vec3 v2f_frag_pos;
out vec2 v2f_texcoord;




uniform sampler2D u_texture;
uniform mat4 u_view;
uniform mat4 u_projection;
uniform vec3 u_light_pos;

void main()
{
  
  ivec2 tex_size_i = textureSize(u_texture, 0);
	vec2 tex_size = vec2(float(tex_size_i.x), float(tex_size_i.y));
  
  gl_Position = u_projection * u_view * i2v_matrix_transform * vec4(i2v_position, 1.0f);
  
  v2f_normal = i2v_normal;
  v2f_texcoord = mix(i2v_src_rect.xy/tex_size, i2v_src_rect.zw/tex_size, i2v_texcoord);
  v2f_frag_pos = vec3(i2v_matrix_transform * vec4(i2v_position, 1.0));
  
}