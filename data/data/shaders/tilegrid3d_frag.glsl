#version 430 core

in vec2 v2f_world_pos;
in vec2 v2f_cam_pos;

out vec4 final_color;

uniform vec4 u_grid_color_thick = vec4(0.5, 0.5, 0.5, 1.0);
uniform vec4 u_grid_color_thin  = vec4(0.2, 0.2, 0.2, 1.0);

uniform float u_grid_cell_size = 0.1;
uniform float u_grid_size = 100.0;
uniform float u_grid_min_cell_spacing_px = 2.0;


float log10(float x)
{
  float f = log(x) / log(10.0);
  return f;
}

float satf(float x)
{
  float f = clamp(x, 0.0, 1.0);
  return f;
}

vec2 satv(vec2 x)
{
  vec2 v = clamp(x, vec2(0.0), vec2(1.0));
  return v;
}

float max2(vec2 v)
{
  float f = max(v.x, v.y);
  return f;
}


vec4 grid_color(vec2 uv, vec2 cam_pos)
{
  vec2 d_uv = vec2(length(vec2(dFdx(uv.x), dFdy(uv.x))),
                   length(vec2(dFdx(uv.y), dFdy(uv.y))));
  
  float lod_level = max(0.0, log10((length(d_uv) * u_grid_min_cell_spacing_px) / u_grid_cell_size) + 1.0f);
  float lod_fade = fract(lod_level);
  
  //- cell sizes for lod0 - lod2 
  float lod0 = u_grid_cell_size * pow(10.0, floor(lod_level));
  float lod1 = lod0 * 10.0;
  float lod2 = lod1 * 10.0;
  
  
  //- each anti-aliased line covers up to 4 px 
  d_uv *= 4.0;
  
  //- update grid coord alpha calculations (centers each anti-aliased line) 
  uv += d_uv / 2.0;
  
  float lod0_alpha = max2( vec2(1.0) - abs(satv(mod(uv, lod0) / d_uv) * 2.0 - vec2(1.0)) );
  float lod1_alpha = max2( vec2(1.0) - abs(satv(mod(uv, lod1) / d_uv) * 2.0 - vec2(1.0)) );
  float lod2_alpha = max2( vec2(1.0) - abs(satv(mod(uv, lod2) / d_uv) * 2.0 - vec2(1.0)) );
  
  
  float x_width = max(2.0 * fwidth(uv.y), 1e-6);
  float z_width = max(2.0 * fwidth(uv.x), 1e-6);
  
  float x_axis = 1.0 - smoothstep(x_width, 2.0 * x_width, abs(uv.y));
  float z_axis = 1.0 - smoothstep(z_width, 2.0 * z_width, abs(uv.x));
  
  float axis_strength = max(x_axis, z_axis);
  vec3 axis_color = (vec3(1.0, 0.3, 0.3) * x_axis + vec3(0.3, 0.3, 1.0) * z_axis) / max(x_axis + z_axis, 1e-6);
  
  
  uv -= cam_pos;
  
  //- blend between fallof colors to handle lod transition 
  vec4 color = lod2_alpha > 0.0 ? u_grid_color_thick : lod1_alpha > 0.0 ? mix(u_grid_color_thick, u_grid_color_thin, lod_fade) : u_grid_color_thin;
  
  float opacity_falloff = (1.0 - satf(length(uv) / u_grid_size));
  color.a *= (lod2_alpha > 0.0 ? lod2_alpha : lod1_alpha > 0.0 ? lod1_alpha : (lod0_alpha * (1.0 - lod_fade))) * opacity_falloff;
  
  
  
  
  
  color.rgb = mix(color.rgb, axis_color, axis_strength);
  
  
  return color;
}


void main()
{
  
  vec4 c = grid_color(v2f_world_pos, v2f_cam_pos);
  
  final_color = c;
}