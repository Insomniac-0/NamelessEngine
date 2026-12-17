#version 430 core

in vec3 v2f_normal;
in vec3 v2f_frag_pos;
in vec2 v2f_texcoord;

out vec4 final_color;

uniform sampler2D u_texture;
uniform vec3 u_light_pos = vec3(0, 100, 0);

void main()
{
  
  //- Albedo Sample 
  vec4 albedo_sample = vec4(1, 1, 1, 1);
  albedo_sample = texture(u_texture, v2f_texcoord);
  
  vec3 light_color = vec3(1, 1, 1 );
  vec3 ambient_color = vec3(1, 1, 1);
  //~ ambient
  float ambient_strength = 0.5;
  vec3 ambient = ambient_strength * ambient_color;
  
  
  //~ diffuse
  vec3 norm = normalize(v2f_normal);
  vec3 light_dir = normalize(u_light_pos - v2f_frag_pos);
  float diff = max(dot(norm, light_dir), 0.0);
  vec3 diffuse = diff * light_color;
  
  
  
  
  vec3 result = (ambient + diffuse) * albedo_sample.xyz;
  
  final_color = vec4(result, 1.0f);
}