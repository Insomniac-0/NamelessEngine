#define BUILD_TITLE "Scratch"
//~ External Includes
#include <GL/glew.h>
#include <SDL3/SDL.h>

//~ Layer Includes [H]
#include "base/base_inc.h"
#include "geo3d/geo3d_inc.h"
#include "os/os_core.h"
#include "os/gfx/os_gfx_sdl.h"
#include "render/render_inc.h"
#include "font/font_core.h"
#include "draw/draw_inc.h"
#include "lexer/lexer_core.h"
#include "obj_loader/obj_loader_core.h"

#include "engine_course/course_common.h"

//~ Layer Includes [C]

#include "base/base_inc.c"
#include "geo3d/geo3d_inc.c"
#include "os/os_core.c"
#include "os/gfx/os_gfx_sdl.c"
#include "render/render_inc.c"
#include "font/font_core.c"
#include "draw/draw_inc.c"
#include "lexer/lexer_core.c"
#include "obj_loader/obj_loader_core.c"

#include "engine_course/course_common.c"



global Vec4F32 grid_line_color_thick = { .4f, .4f, .4f, 1.f };
global Vec4F32 grid_line_color_thin  = { .2f, .2f, .2f, 1.f };

global F32 grid_cell_size = 1.f;
global F32 grid_size = 100.f;

internal void
entry_point(CmdLine *cmdline)
{
	Temp scratch = scratch_begin(0, 0);
  
	SDL_InitFlags sdl_flags = SDL_INIT_VIDEO | SDL_INIT_EVENTS;
	if(!SDL_Init(sdl_flags))
	{
		fprintf(stderr, "SDL_Init Failed...\n");
	}
  
  //- Window setup 
  OS_WindowFlags flags = OS_WindowFlag_Resizable;
  Vec2S64 size = { 1920,1080 };
  OS_Handle win = OS_WindowOpen(flags, size, str8_lit_cstr(BUILD_TITLE));
  R_Handle gfx = R_WindowEquip(win); 
  
  
  
  game_code.update = (Update *)UpdateStub;
  
  
  
  course_common_init(cmdline);
  
  R_Handle cached_mesh_handles[AID_COUNT];
  
  for (U32 i = 0; i < AID_COUNT; i += 1)
  {
    MeshData mesh_data = asset_mesh_from_id(i);
    F32 *vertices = (F32*)mesh_data.vtx_idx_pair.vertices.v;
    U32 *indices = mesh_data.vtx_idx_pair.indices.v;
    
    U64 vtx_count = mesh_data.vtx_idx_pair.vertices.count;
    U64 idx_count = mesh_data.vtx_idx_pair.indices.count;
    
    R_Handle mesh = R_Mesh3DAlloc(vertices, vtx_count, indices, idx_count);
    Asset asset = asset_from_asset_id(i);
    asset.mesh_handle = mesh;
    asset_registry->loaded_assets[i] = asset;
    cached_mesh_handles[i] = mesh;
    
  }
  R_Handle mesh = cached_mesh_handles[0];
  R_Handle crate_texture = {0};
  
  {
    Vec2S32 tex_size = {0};
    S32 channels = 0;
    String8 tex_data = data_from_resource_filename(str8_lit("debug_texture1_128x32.png"), AssetTag_Texture2D);
    U8 *loaded_data = stbi_load_from_memory((U8 *)tex_data.str, (S32)tex_data.size, &tex_size.x, &tex_size.y, &channels, 4);
    crate_texture = R_Tex2DAlloc(tex_size, R_Tex2DFormat_RGBA8, loaded_data);
  }
  
  Vec3F32 cam_pos = V3F32(0.f, 0.f, -1.f);
  Vec3F32 cam_target = V3F32(0.f, 0.f, 0.f);
  
  Arena *frame_arena = arena_alloc();
  
  Tick tick = {0};
  tick.timestamp_us = now_time_us();
  tick.duration_us = now_time_us();
  
  tick.camera_eye[0] = cam_pos;
  tick.camera_target[0] = cam_target;
  
  
  F32 fps_pps = 10.0f; // polls per sec
  F32 fps_poll_counter = 0.0f;
  
  
  String8 mbutton_str = {0};
  
  //~ MainLoop 
  
  Camera flycam = {0};
  flycam.yaw = 0;
  flycam.pitch = 0;
  F32 cam_look_speed = 10.0f;
  
  Entity player = {0};
  
  F32 move_speed = 10.0f;
  
  B32 rmb_down = 0;
  B32 lmb_down = 0;
  
  F32 tval = 0;
  
  Vec3F32 input_dir3 = V3F32(0.f, 0.f, 0.f);
  
  
  
  F32 fps;
  
  scratch_end(scratch);
  for (;!quit;)
  {
    Temp scratch = scratch_begin(0, 0);
    
    Temp frame_scratch = temp_begin(frame_arena);
    
    //- Timestamp 
    tick.duration_us = now_time_us();
    F32 dt = (F32)(tick.duration_us - tick.timestamp_us) / Million(1);
    tick.timestamp_us = tick.duration_us;
    
    String8 fps_string = {0};
    
    
    
    Range2F32 viewport_rect = OS_ClientRectFromWindow(win);
    Vec2F32 viewport_dim = Dim2F32(viewport_rect);
    
    
    if (fps_poll_counter < 1.0f)
    {
      fps_poll_counter += dt * fps_pps;
    }
    else
    {
      fps = 1.f/dt;
      fps_poll_counter = 0.0f;
    }
    
    
    if (fps > 1000.0f)
    {
      F32 fps_k = 1.0f/Thousand(1)/dt;
      
      fps_string = str8f(scratch.arena, "FPS: %.1fK", fps_k);
    }
    else
    {
      fps_string = str8f(scratch.arena, "FPS: %.1f", fps);
    }
    
    
    
    //~ Input
    
    //PollEvents();
    OS_EventList evts = OS_GetEvents(frame_scratch.arena);
    if (OS_KeyPress(&evts, win, OS_Key_Esc, 0))         { quit = 1;     }
    if (OS_KeyPress(&evts, win, OS_Key_MouseRight, 0))   { rmb_down = 1; }
    if (OS_KeyRelease(&evts, win, OS_Key_MouseRight, 0)) { rmb_down = 0; }
    
    
    if (OS_KeyPress(&evts, win, OS_Key_A, 0))       { g_state.dir_pressed[Dir3_Left]     = 1; }
    if (OS_KeyPress(&evts, win, OS_Key_D, 0))       { g_state.dir_pressed[Dir3_Right]    = 1; }
    if (OS_KeyPress(&evts, win, OS_Key_W, 0))       { g_state.dir_pressed[Dir3_Forward]  = 1; }
    if (OS_KeyPress(&evts, win, OS_Key_S, 0))       { g_state.dir_pressed[Dir3_Backward] = 1; }
    if (OS_KeyPress(&evts, win, OS_Key_Space, 0))   { g_state.dir_pressed[Dir3_Up]       = 1; }
    if (OS_KeyPress(&evts, win, OS_Key_Shift, 0))   { g_state.dir_pressed[Dir3_Down]     = 1; }
    
    if (OS_KeyRelease(&evts, win, OS_Key_A, 0))     { g_state.dir_pressed[Dir3_Left]     = 0; }
    if (OS_KeyRelease(&evts, win, OS_Key_D, 0))     { g_state.dir_pressed[Dir3_Right]    = 0; }
    if (OS_KeyRelease(&evts, win, OS_Key_W, 0))     { g_state.dir_pressed[Dir3_Forward]  = 0; }
    if (OS_KeyRelease(&evts, win, OS_Key_S, 0))     { g_state.dir_pressed[Dir3_Backward] = 0; }
    if (OS_KeyRelease(&evts, win, OS_Key_Space, 0)) { g_state.dir_pressed[Dir3_Up]       = 0; }
    if (OS_KeyRelease(&evts, win, OS_Key_Shift, 0)) { g_state.dir_pressed[Dir3_Down]     = 0; }
    
    g_state.current_mousepos = OS_MouseFromWindow(win);
    
    
    input_dir3 = V3F32(0, 0, 0);
    
    //- Get Input Dir 
    SDL_Window *window = (SDL_Window *)win.u64[0];
    
    
    
    if (rmb_down)
    {
      SDL_SetWindowRelativeMouseMode(window, 1);
      
      if (g_state.dir_pressed[Dir3_Left])     { input_dir3.x -= 1.f; }
      if (g_state.dir_pressed[Dir3_Right])    { input_dir3.x += 1.f; }
      if (g_state.dir_pressed[Dir3_Forward])  { input_dir3.z += 1.f; }
      if (g_state.dir_pressed[Dir3_Backward]) { input_dir3.z -= 1.f; }
      if (g_state.dir_pressed[Dir3_Up])       { input_dir3.y += 1.f; }
      if (g_state.dir_pressed[Dir3_Down])     { input_dir3.y -= 1.f; }
      
    }
    else
    {
      SDL_SetWindowRelativeMouseMode(window, 0);
    }
    //- MButton 
    
    
    if (input_dir3.x != 0  || input_dir3.y != 0 || input_dir3.z != 0)  { input_dir3 = Normalized3F32(input_dir3); }
    
    F32 x = input_dir3.x;
    F32 y = input_dir3.z;
    
    
    
    
    
    //~ Update
    
    
    //game_code.update(&g_state);
    
    
    Vec2F32 half_dim = Div2F32(viewport_dim, V2F32(2, 2));
    
    
    //g_state.current_mousepos.x = Clamp(0.f, g_state.current_mousepos.x, viewport_dim.x);
    //g_state.current_mousepos.y = Clamp(0.f, g_state.current_mousepos.y, viewport_dim.y);
    
    
    Vec2F32 mouse_delta = Sub2F32(g_state.current_mousepos, g_state.last_mousepos);
    
    if (mouse_delta.x != 0) { mouse_delta.x /= viewport_dim.x; }
    if (mouse_delta.y != 0) { mouse_delta.y /= viewport_dim.y; }
    
    Vec2F32 mouse_normalized = Normalized2F32(mouse_delta);
    
    if (rmb_down)
    {
      flycam.yaw += (mouse_delta.x * cam_look_speed);
      flycam.pitch += (-mouse_delta.y * cam_look_speed);
    }
    
    F32 angle_limit = PiF32 * 0.5f - 0.001f;
    flycam.pitch = Clamp(-angle_limit, flycam.pitch, +angle_limit);
    
    
    Vec3F32 forward = V3F32(CosF32(flycam.pitch) * SinF32(flycam.yaw),
                            SinF32(flycam.pitch),
                            CosF32(flycam.pitch) * CosF32(flycam.yaw));
    
    Vec3F32 right = Cross3F32(V3F32(0.f, 1.f, 0.f), forward);
    
    Vec3F32 move_dir = {0};
    move_dir = Add3F32(Scale3F32(right, input_dir3.x), Scale3F32(forward, input_dir3.z));
    move_dir.y += input_dir3.y;
    
    if (move_dir.x != 0 || move_dir.y != 0 || move_dir.z != 0) { move_dir = Normalized3F32(move_dir); }
    player.position = Add3F32(player.position, Scale3F32(move_dir, move_speed * dt));
    
    
    tick.camera_eye[0] = player.position;
    tick.camera_target[0] = Add3F32(tick.camera_eye[0], forward);
    
    F32 near_z = 0.1f;
    F32 far_z = 100.0f;
    
    Mat4x4F32 matrix_projection = MakePerspective4x4F32(90.0f, viewport_dim.x / viewport_dim.y, near_z, far_z);
    Mat4x4F32 matrix_view  = MakeLookAt4x4F32(tick.camera_eye[0], tick.camera_target[0], V3F32(0, 1, 0));
    
    
    Mat4x4F32 view_projection = Mul4x4F32(matrix_projection, matrix_view);
    Mat4x4F32 inverse_view = Inverse4x4F32(view_projection);
    
    g_state.last_mousepos = g_state.current_mousepos;
    
    
    
    //~ Render
    // R_WindowBeginFrame()
    
    glViewport(0, 0, viewport_dim.x, viewport_dim.y);
    glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    
    tval += dt * 0.5f;
    
    
    //- Draw 
    D_Bucket *bucket = D_BucketMake(frame_scratch.arena);
    D_BucketScope(frame_scratch.arena, bucket)
    {
      
      //glDisable(GL_DEPTH_TEST);
      //- Debug Draw Slots 
      
      
      
      Vec4F32 rmb_color = rmb_down ? V4F32(0, 1, 0, 1) : V4F32(1, 1, 1, 1);
      
      
      D_PushRect2D(R2F32P(0, 0, 200, 200), .color = V4F32(0.2f, 0.2f, 0.2f, 1.f), .corner_radius = 5.0f, .border_thickness = 1.5f, .softness = 0.75f);
      
      
      debug_draw_text_slot_colored(fps_string, 0, V4F32(0.f, 1.f, 0.f, 1.f));
      debug_draw_text_slot_colored(str8_lit("RMB"), 1, rmb_color);
      
      
      R_Handle mesh = cached_mesh_handles[g_state.mesh_index];
      
      
      //- 3D Pass Setup NOTE(Seppo): R_BeginGeo3D 
      {
        R_Pass *pass = D_PassFromBucket(D_TopArena(), D_TopBucket(), R_PassKind_Geo3D);
        R_PassParams_Geo3D *params = pass->params_geo3d;
        params->viewport = viewport_rect;
        params->matrix_view = matrix_view;
        params->matrix_projection = matrix_projection;
      }
      
      Vec3F32 pos = V3F32(.55f, 0, .5f);
      
#if 1
      Range2F32 slices[4] = 
      {
        R2F32P(0, 0, 32, 32),
        R2F32P(32, 0, 64, 32),
        R2F32P(64, 0, 96, 32),
        R2F32P(96, 0, 128, 32),
      };
      
      for (U32 i = 0; i < 10; i += 1)
      {
        for (U32 j = 0; j < 10; j += 1)
        {
          Range2F32 slice = slices[(i+j)%4];
          D_PushMesh3D(mesh, Add3F32(pos, V3F32(i*1.0, 0, j*1.0)), .texture = crate_texture, .scale = V3F32(0.45f, 0.45f, 0.45f), .src_rect = slice);
        }
      }
#endif
      
    }
    D_SubmitBucket(win, gfx, bucket);
    
#if 1
    //~ Grid
    // NOTE(Seppo): TileGrid3D will not be infinite grid like it is now
    
    glUseProgram(r_ogl_state->shaders[R_PassKind_TileGrid3D]);
    glUniformMatrix4fv(glGetUniformLocation(r_ogl_state->shaders[R_PassKind_TileGrid3D], "u_view_projection"), 1, GL_FALSE, &view_projection.elements[0][0]);
    glUniform3f(glGetUniformLocation(r_ogl_state->shaders[R_PassKind_TileGrid3D], "u_camera_eye"), player.position.x, player.position.y, player.position.z);
    
    //- Grid Settins 
    glUniform4fv(glGetUniformLocation(r_ogl_state->shaders[R_PassKind_TileGrid3D], "u_grid_color_thick"), 1, &grid_line_color_thick.v[0]);
    glUniform4fv(glGetUniformLocation(r_ogl_state->shaders[R_PassKind_TileGrid3D], "u_grid_color_thin"), 1, &grid_line_color_thin.v[0]);
    
    glUniform1f(glGetUniformLocation(r_ogl_state->shaders[R_PassKind_TileGrid3D], "u_grid_cell_size"), grid_cell_size);
    glUniform1f(glGetUniformLocation(r_ogl_state->shaders[R_PassKind_TileGrid3D], "u_grid_size"), grid_size);
    glUniform1f(glGetUniformLocation(r_ogl_state->shaders[R_PassKind_TileGrid3D], "u_grid_min_cell_spacing_px"), 2.0f);
    
    glDisable(GL_CULL_FACE);
    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
    glEnable(GL_CULL_FACE);
    
#endif
    
    //- Swap Buffer 
    
    if(!SDL_GL_SwapWindow(window))
    {
      fprintf(stderr, "[SDL] %s\n", SDL_GetError());
    }
    
    
    temp_end(frame_scratch);
    scratch_end(scratch);
  }
  
  
}