#version 430 core

uniform mat4 u_view_projection;
uniform vec3 u_camera_eye;

uniform float u_grid_size = 100.0;

out vec2 v2f_world_pos;
out vec2 v2f_cam_pos;


void main()
{
  vec3 vertices[] = vec3[](vec3(-1, +0, -1), vec3(-1, +0, +1), vec3(+1, +0, -1), vec3(+1, +0, +1));
  
  vec3 pos = vertices[gl_VertexID] * u_grid_size;
  
  pos.x += u_camera_eye.x;
  pos.z += u_camera_eye.z;
  
  v2f_world_pos = pos.xz;
  v2f_cam_pos = u_camera_eye.xz;
  
  gl_Position = u_view_projection * vec4(pos, 1.0f);
}