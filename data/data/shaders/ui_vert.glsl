#version 430 core

layout (location = 0) in vec4 i2v_dst_rect;
layout (location = 1) in vec4 i2v_src_rect;
layout (location = 2) in vec4 i2v_colors_0;
layout (location = 3) in vec4 i2v_colors_1;
layout (location = 4) in vec4 i2v_colors_2;
layout (location = 5) in vec4 i2v_colors_3;
layout (location = 6) in vec4 i2v_corner_radii;
layout (location = 7) in vec4 i2v_style; // X: border_thickness Y: softness Z: omit_texture W: ?


out vec2 v2f_sdf_sample_pos;
out vec2 v2f_texcoord;
out vec2 v2f_rect_half_size_px;
out vec4 v2f_tint;
out float v2f_corner_radius;
out float v2f_border_thickness;
out float v2f_softness;
out float v2f_omit_texture;

uniform sampler2D u_texture;
uniform vec2 u_viewport_size_px;


void main()
{
	vec2 vertices[] = vec2[](vec2(-1, -1), vec2(-1, +1), vec2(+1, -1), vec2(+1, +1));
  
  //- dst on screen rect 
	vec2 dst_half_size = (i2v_dst_rect.zw - i2v_dst_rect.xy) / 2;
	vec2 dst_center = (i2v_dst_rect.zw + i2v_dst_rect.xy) / 2;
	vec2 dst_position = vertices[gl_VertexID] * dst_half_size + dst_center;
  
  //- src texture sample 
	vec2 src_half_size = (i2v_src_rect.zw - i2v_src_rect.xy) / 2;
	vec2 src_center = (i2v_src_rect.zw + i2v_src_rect.xy) / 2;
	vec2 src_position = vertices[gl_VertexID] * src_half_size + src_center;
  
  vec4 colors[] = vec4[](i2v_colors_0, i2v_colors_1, i2v_colors_2, i2v_colors_3);
  vec4 color = colors[gl_VertexID];
  
  float corner_radii[] = float[](i2v_corner_radii.x, i2v_corner_radii.y, i2v_corner_radii.z, i2v_corner_radii.w);
  float corner_radius = corner_radii[gl_VertexID];
  
  vec2 dst_verts_pct = vec2(((gl_VertexID >> 1) != 1) ? 1.0f : 0.0f,
                            ((gl_VertexID & 1) != 0)  ? 0.0f : 1.0f);
  
  
	ivec2 tex_size_i = textureSize(u_texture, 0);
	vec2 tex_size = vec2(float(tex_size_i.x), float(tex_size_i.y));
  
  gl_Position = vec4(2 * dst_position.x / u_viewport_size_px.x - 1,
										 2 * (1 - dst_position.y / u_viewport_size_px.y) - 1,
										 0.0, 1.0);
  
  v2f_sdf_sample_pos = (2.0f * dst_verts_pct - 1.0f) * dst_half_size;
	v2f_texcoord = src_position / tex_size;
  v2f_rect_half_size_px = dst_half_size;
  v2f_tint = color;
  v2f_corner_radius = corner_radius;
  v2f_border_thickness = i2v_style.x;
  v2f_softness = i2v_style.y;
  v2f_omit_texture = i2v_style.z;
  
}
