#version 430 core

in vec2 v2f_sdf_sample_pos;
in vec2 v2f_texcoord;
in vec2 v2f_rect_half_size_px;
in vec4 v2f_tint;
in float v2f_corner_radius;
in float v2f_border_thickness;
in float v2f_softness;
in float v2f_omit_texture;

out vec4 final_color;

uniform float u_opacity;
uniform sampler2D u_texture;

float rect_sdf(vec2 sample_pos, vec2 rect_half_size, float r)
{
  return length(max(abs(sample_pos) - rect_half_size + r, 0.0)) - r;
}

float linear_from_srgb_f32(float x)
{
  return x < 0.0404482362771082 ? x / 12.92 : pow((x + 0.055) / 1.055, 2.4);
}

vec4 linear_from_srgba(vec4 v)
{
  vec4 result = vec4(linear_from_srgb_f32(v.x),
                     linear_from_srgb_f32(v.y),
                     linear_from_srgb_f32(v.z),
                     v.w);
  return result;
}

void main()
{
	vec4 albedo_sample = vec4(1, 1, 1, 1);
  if (v2f_omit_texture < 1)
  {
    albedo_sample = texture(u_texture, v2f_texcoord);
    albedo_sample = linear_from_srgba(albedo_sample);
  }
  
  //- sample for borders 
  float border_sdf_t = 1;
  if (v2f_border_thickness > 0)
  {
    float border_sdf_s = rect_sdf(v2f_sdf_sample_pos,
                                  v2f_rect_half_size_px - vec2(v2f_softness*2.0f,v2f_softness*2.0f) - v2f_border_thickness,
                                  max(v2f_corner_radius - v2f_border_thickness, 0));
    
    border_sdf_t = smoothstep(0, 2*v2f_softness, border_sdf_s);
  }
  
  
  // sample for corners
  float corner_sdf_t = 1;
  if (v2f_corner_radius > 0 || v2f_softness > 0.75f)
  {
    float corner_sdf_s = rect_sdf(v2f_sdf_sample_pos,
                                  v2f_rect_half_size_px - vec2(v2f_softness*2.0f,v2f_softness*2.0f),
                                  v2f_corner_radius);
    corner_sdf_t = 1-smoothstep(0, 2*v2f_softness, corner_sdf_s);
  }
  
  
  //- sample for corners 
	final_color = albedo_sample;
  final_color *= v2f_tint;
  final_color.a *= u_opacity;
  final_color.a *= corner_sdf_t;
  final_color.a *= border_sdf_t;
}
