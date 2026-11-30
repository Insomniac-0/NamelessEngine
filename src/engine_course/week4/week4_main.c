#define BUILD_TITLE "Week4: Camera, Scenes and 2 Player"

//~ External Includes
#include <GL/glew.h>
#include <SDL3/SDL.h>

//~ Third-Party Includes


//- fastobj loader 
#define FAST_OBJ_IMPLEMENTATION
#include "third_party/fastobj/fast_obj.h"


//~ Layer Includes [H]
#include "base/base_inc.h"
#include "geo3d/geo3d_inc.h"
#include "os/os_core.h"
#include "os/gfx/os_gfx_sdl.h"
#include "render/render_inc.h"
#include "lexer/lexer_core.h"
#include "obj_loader/obj_loader_core.h"
#include "engine_course/course_common.h"


//~ Layer Includes [C]
#include "base/base_inc.c"
#include "geo3d/geo3d_inc.c"
#include "os/os_core.c"
#include "os/gfx/os_gfx_sdl.c"
#include "render/render_inc.c"
#include "obj_loader/obj_loader_core.c"
#include "lexer/lexer_core.c"

#include "engine_course/course_common.c"


//~ Globals
global const Vec4F32 Color_White = { 1.0f, 1.0f, 1.0f, 1.0f };
global const Vec4F32 Color_Red    = { 1.0f, 0.0f, 0.0f, 1.0f };
global const Vec4F32 Color_Green  = { 0.0f, 1.0f, 0.0f, 1.0f };
global const Vec4F32 Color_Blue   = { 0.0f, 0.0f, 1.0f, 1.0f };


global String8 ttf_0 = str8_lit_comp("RobotoMono-Regular.ttf");
global String8 ttf_1 = str8_lit_comp("Iceland-Regular.ttf");
global String8 ttf_2 = str8_lit_comp("HomeVideo-Regular.ttf");

global String8 obj_0 = str8_lit_comp("pc_monitor_mp_1.obj");
global String8 obj_1 = str8_lit_comp("keyboard.obj");


internal void
entry_point(CmdLine *cmdline)
{
	Temp scratch = scratch_begin(0, 0);
  
  OS_WindowFlags flags = OS_WindowFlag_Resizable;
  Vec2S64 size = { 1920,1080 };
  
  OS_Handle win = OS_WindowOpen(flags, size, str8_lit_cstr(BUILD_TITLE));
  R_Handle gfx = R_WindowEquip(win);
  
  course_common_init(cmdline);
  
  //- kb_model texture 
  Vec2S32 img_size = {0};
  int channels_in_file;
  String8 kb_img = data_from_resource_filename(str8_lit("pc_accessories_mp_1.png"), AssetTag_Texture2D);
  U8 *kb_loaded = stbi_load_from_memory((U8 *)kb_img.str, (S32)kb_img.size, &img_size.x, &img_size.y, &channels_in_file, 4);
  
  
  // TODO(Seppo): Create wrapper around fast_obj to use same internal format
  
  String8 mesh_obj_path = path_from_resource_filename(scratch.arena, obj_1, AssetTag_Mesh);
  String8 obj_data = data_from_file_path(scratch.arena, mesh_obj_path);
  
  //fastObjMesh *obj_mesh = fast_obj_read((const char*)meshobj_path.str);
  OBJ_MeshInfo *info = obj_mesh_info_from_memory(scratch.arena, obj_data, 1);
  VertexIndexBufferPair vtx_idx_pair = vtx_idx_buffer_pair_from_obj_mesh_info(scratch.arena, info);
  
  GLuint meshvao;
  GLuint meshvbo;
  GLuint meshebo;
  R_Handle kb_tex = r_tex2d_alloc(img_size, R_Tex2DFormat_RGBA8, kb_loaded);
  {
    glGenVertexArrays(1, &meshvao);
    glBindVertexArray(meshvao);
    
    glGenBuffers(1, &meshvbo);
    glBindBuffer(GL_ARRAY_BUFFER, meshvbo);
    glBufferData(GL_ARRAY_BUFFER, vtx_idx_pair.vertices.count * sizeof(Vertex), &vtx_idx_pair.vertices.v[0], GL_STATIC_DRAW);
    
    glGenBuffers(1, &meshebo);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, meshebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, vtx_idx_pair.indices.count * sizeof(U32), &vtx_idx_pair.indices.v[0], GL_STATIC_DRAW);
    
    
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0);
    
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)OffsetOf(Vertex, normal));
    
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)OffsetOf(Vertex, st));
    
    
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
  }
  
  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
  
  
  
  //~ Render Setup
  
  Arena *frame_arena = arena_alloc();
  
  
#define FOV 45.0f
#define ASPECT 1920.0f / 1080.0f
#define NEAR_Z 0.1f
#define FAR_Z 100.0f
  
  
  Vec3F32 cam_pos = V3F32(0.f, 1.f, -2.f);
  Vec3F32 cam_target = V3F32(0.f, 0.f, 0.f);
  
  Mat4x4F32 perspective = MakePerspective4x4F32(FOV, ASPECT, NEAR_Z, FAR_Z);
  Mat4x4F32 view = MakeLookAt4x4F32(cam_pos, cam_target, V3F32(0.f, 1.f, 0.f));
  
  F32 tval = 0;
  U64 last_time = now_time_us();
  U64 now_time = now_time_us();
  
  //~ MainLoop 
  for (;!quit;)
  {
    Temp frame = temp_begin(frame_arena);
    now_time = now_time_us();
    F64 dt = (F64)(now_time - last_time) / Million(1);
    last_time = now_time;
    F32 fps = 1.f/dt;
    String8 fps_string = str8f(frame.arena, "%.2f", fps);
    
    
    DrawBucket *bucket = BucketMake(frame.arena);
    PushBucket(frame.arena, bucket);
    
    tval += dt * 0.5f;
    
    // get viewport
    Range2F32 viewport_rect = OS_ClientRectFromWindow(win);
    Vec2F32 viewport_dim = Dim2F32(viewport_rect);
    
    // R_WindowBeginFrame()
    {
      glViewport(0, 0, viewport_dim.x, viewport_dim.y);
      glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
      glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    }
    
    
    //~ 3D Draw
    {
      glBindVertexArray(meshvao);
      glUseProgram(r_ogl_state->shaders[R_PassKind_Geo3D]);
      glBindBuffer(GL_ARRAY_BUFFER, meshvbo);
      glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, meshebo);
      
      Vec3F32 position = V3F32(0.f, 0.f, 0.f);
      Vec3F32 rotation_axis = V3F32(0, 1, 0);
      Vec3F32 scale = V3F32(1.f, 1.f, 1.f);
      
      Mat4x4F32 trs = {0};
      
      Mat4x4F32 t = MakeTranslate4x4F32(position);
      Mat4x4F32 r = MakeRotate4x4F32(rotation_axis, 0.5f);
      Mat4x4F32 s = MakeScale4x4F32(scale);
      
      trs = Mul4x4F32(t, r);
      trs = Mul4x4F32(trs, s);
      
      glUniformMatrix4fv(glGetUniformLocation(r_ogl_state->shaders[R_PassKind_Geo3D], "u_transform"), 1, GL_FALSE, &trs.elements[0][0]);
      glUniformMatrix4fv(glGetUniformLocation(r_ogl_state->shaders[R_PassKind_Geo3D], "u_projection"), 1, GL_FALSE, &perspective.elements[0][0]);
      glUniformMatrix4fv(glGetUniformLocation(r_ogl_state->shaders[R_PassKind_Geo3D], "u_view"), 1, GL_FALSE, &view.elements[0][0]);
      
      {
        R_OGL_Tex2D *texture = r_ogl_tex2d_from_handle(kb_tex);
        GLuint texture_id = r_ogl_state->white_texture;
        
        if (texture)
        {
          texture_id = texture->id;
        }
        else
        {
          fprintf(stderr, "TEXTURE ERRORRRRRR\n");
        }
        
        
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, texture_id);
        
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        
        
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        
        //glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        //glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, 0); 
        glUniform1i(glGetUniformLocation(r_ogl_state->shaders[R_PassKind_Geo3D], "u_texture"), 0);
      }
    }
    
    Vec3F32 light_pos = V3F32(1.f, 2.f, 0.f);
    glUniform3fv(glGetUniformLocation(r_ogl_state->shaders[R_PassKind_Geo3D], "u_light_pos"), 1, &light_pos.v[0]);
    
    glDrawElements(GL_TRIANGLES, vtx_idx_pair.indices.count, GL_UNSIGNED_INT, (void*)0);
    
    // after repeat the glDrawElements for all meshes with the same layout but different geometry
    
    
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
    
    
    Range2F32 dst = R2F32P(0, 0, 32, 32);
    
    MouseInput mouse = GetMouseInput();
    
    Vec2F32 mouse_coord = V2F32(mouse.x, mouse.y);
    
    Vec2F32 center = Center2F32(dst);
    center = Scale2F32(center, -1.0f);
    
    dst = Shift2F32(dst, V2F32(viewport_dim.x/2, viewport_dim.y/2));
    dst = Shift2F32(dst, center);
    
    
    
    Vec4F32 text_color = V4F32(CosF32(tval), SinF32(tval), -CosF32(tval), 1.f);
    
    DrawText2D(V2F32(dst.x0 - 75, dst.y0 - 75), str8_lit("Hello World!"), .color = text_color);
    
    
    debug_draw_text_slot(fps_string, 0);
    debug_draw_text_slot(fps_string, 1);
    debug_draw_text_slot(fps_string, 2);
    debug_draw_text_slot(fps_string, 3);
    debug_draw_text_slot(fps_string, 4);
    
    //DrawRect2D(dst, .color = color);
    
    PopBucket();
    R_WindowSubmit(win, gfx, &bucket->passes);
    
    SDL_Window *window = (SDL_Window *)win.u64[0];
    if(!SDL_GL_SwapWindow(window))
    {
      fprintf(stderr, "[SDL] %s\n", SDL_GetError());
    }
    
    PollEvents();
    
    temp_end(frame);
  }
  
  scratch_end(scratch);
}
