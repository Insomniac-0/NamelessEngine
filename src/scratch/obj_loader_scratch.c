//~ External Includes
#include <GL/glew.h>
#include <SDL3/SDL.h>

#define CLAY_IMPLEMENTATION
#include "third_party/clay/clay.h"
const Clay_Color COLOR_LIGHT = (Clay_Color) {224, 215, 210, 255};
const Clay_Color COLOR_RED = (Clay_Color) {168, 66, 28, 255};
const Clay_Color COLOR_ORANGE = (Clay_Color) {225, 138, 50, 255};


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
#include "lexer/lexer_core.c"
#include "obj_loader/obj_loader_core.c"

#include "engine_course/course_common.c"

void 
HandleClayErrors(Clay_ErrorData errorData)
{
  // See the Clay_ErrorData struct for more information
  printf("[CLAY]: %s\n", errorData.errorText.chars);
  
}

// Example measure text function
static inline Clay_Dimensions MeasureText(Clay_StringSlice text, FontInfo *config) {
  // Clay_TextElementConfig contains members such as fontId, fontSize, letterSpacing etc
  // Note: Clay_String->chars is not guaranteed to be null terminated
  return (Clay_Dimensions) {
    .width = text.length * config->glyph_size.x, // <- this will only work for monospace fonts, see the renderers/ directory for more advanced text measurement
    .height = config->glyph_size.y
  };
}


Clay_ElementDeclaration sidebarItemConfig = (Clay_ElementDeclaration) {
  .layout = {
    .sizing = { .width = CLAY_SIZING_GROW(0), .height = CLAY_SIZING_FIXED(50) }
  },
  .backgroundColor = COLOR_ORANGE
};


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
  
  
  course_common_init(cmdline);
  
  //~ Clay Init
  Arena *clay_arena = arena_alloc();
  U64 clay_min_size = Clay_MinMemorySize();
  Clay_Arena arena = Clay_CreateArenaWithCapacityAndMemory(clay_min_size, arena_push(clay_arena, clay_min_size, 8, 1 ));
  Clay_Initialize(arena, (Clay_Dimensions) { size.x, size.y }, (Clay_ErrorHandler) { HandleClayErrors });
  
  
  
  
  R_Handle shared = R_SharedBufferFromSize(1024);
  R_PackedMesh packed_meshes[AID_COUNT];
  
  for (U32 i = 0; i < AID_COUNT; i += 1)
  {
    MeshData mesh = asset_mesh_from_id(i);
    F32 *vertices = (F32*)mesh.vtx_idx_pair.vertices.v;
    U32 *indices = mesh.vtx_idx_pair.indices.v;
    
    U64 vtx_count = mesh.vtx_idx_pair.vertices.count;
    U64 idx_count = mesh.vtx_idx_pair.indices.count;
    
    R_PackedMesh packed_mesh = R_SharedBufferPushMesh(shared, vertices, vtx_count, indices, idx_count);
    mesh.base_vtx = packed_mesh.base_vtx;
    mesh.base_idx = packed_mesh.base_idx;
    mesh.idx_count = packed_mesh.idx_count;
    
    asset_registry->loaded_assets[i].mesh_data = mesh;
    packed_meshes[i] = packed_mesh;
  }
  
  
  
  fprintf(stderr, "\nAssets Loaded:\n");
  fprintf(stderr, "--------------------------------\n");
  for EachIndex(idx, AID_COUNT)
  {
    Asset asset = asset_from_asset_id(idx);
    String8 tag_string = {0};
    
    if (asset.tags & AssetTag_Mesh)
    {
      tag_string = str8_lit("[Mesh]");
    }
    
    fprintf(stderr, "Asset:\n");
    fprintf(stderr, "Name: %s\n", asset.name.str);
    fprintf(stderr, "ID: %lu\n", idx);
    fprintf(stderr, "Tag: %s\n", tag_string.str);
    fprintf(stderr, "--------------------------------\n");
    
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
  F32 cam_look_speed = 20.0f;
  
  Entity player = {0};
  
  F32 move_speed = 2.5f;
  
  
  F32 tval = 0;
  
  Vec3F32 input_dir3 = V3F32(0.f, 0.f, 0.f);
  
  String8 fps_string = {0};
  
  Temp scratch2 = scratch_begin(0, 0);
  
  for (;!quit;)
  {
    Temp frame_scratch = temp_begin(frame_arena);
    //- Timestamp 
    tick.duration_us = now_time_us();
    F32 dt = (F32)(tick.duration_us - tick.timestamp_us) / Million(1);
    tick.timestamp_us = tick.duration_us;
    
    Range2F32 viewport_rect = OS_ClientRectFromWindow(win);
    Vec2F32 viewport_dim = Dim2F32(viewport_rect);
    
    if (fps_poll_counter < 1.0f)
    {
      fps_poll_counter += dt * fps_pps;
    }
    else
    {
      scratch_end(scratch2);
      scratch2 = scratch_begin(0, 0);
      F32 fps = 1.f/dt;
      
      if (fps > 1000.0f)
      {
        F32 fps_k = 1.0f/Thousand(1)/dt;
        
        fps_string = str8f(scratch2.arena, "FPS: %.1fK", fps_k);
      }
      else
      {
        fps_string = str8f(scratch2.arena, "FPS: %.1f", fps);
      }
      
      fps_poll_counter = 0.0f;
      
    }
    //~ Clay 
    Clay_SetLayoutDimensions((Clay_Dimensions) { viewport_dim.x, viewport_dim.y} );
    // Optional: Update internal pointer position for handling mouseover / click / touch events - needed for scrolling & debug tools
    Clay_SetPointerState((Clay_Vector2) { g_state.current_mousepos.x, g_state.current_mousepos.y }, g_state.mbutton_down[1]);
    // Optional: Update internal pointer position for handling mouseover / click / touch events - needed for scrolling and debug tools
    Clay_UpdateScrollContainers(true, (Clay_Vector2) { 0, 0 }, dt);
    
    
    
    //~ Input
    PollEvents();
    
    
    
    
    
    input_dir3 = V3F32(0, 0, 0);
    
    //- Get Input Dir 
    if (g_state.dir_pressed[Dir3_Left])     { input_dir3.x += 1.f; }
    if (g_state.dir_pressed[Dir3_Right])    { input_dir3.x -= 1.f; }
    if (g_state.dir_pressed[Dir3_Forward])  { input_dir3.z += 1.f; }
    if (g_state.dir_pressed[Dir3_Backward]) { input_dir3.z -= 1.f; }
    if (g_state.dir_pressed[Dir3_Up])       { input_dir3.y += 1.f; }
    if (g_state.dir_pressed[Dir3_Down])     { input_dir3.y -= 1.f; }
    
    //- MButton 
    
    
    if (input_dir3.x != 0  || input_dir3.y != 0 || input_dir3.z != 0)  { input_dir3 = Normalized3F32(input_dir3); }
    
    F32 x = input_dir3.x;
    F32 y = input_dir3.z;
    
    F32 cam_scale = 1.0f;
    
    
    
    
    
    Vec3F32 forward = V3F32(CosF32(flycam.pitch) * SinF32(flycam.yaw),
                            SinF32(flycam.pitch),
                            CosF32(flycam.pitch) * CosF32(flycam.yaw));
    
    Vec3F32 right = Cross3F32(forward, V3F32(0.f, 1.f, 0.f));
    
    tick.camera_target[0] = Add3F32(tick.camera_eye[0], forward);
    
    
    
    //~ Update
    
    
    
    
    Vec3F32 move_dir = {0};
    move_dir = Add3F32(Scale3F32(right, input_dir3.x), Scale3F32(forward, input_dir3.z));
    move_dir.y = input_dir3.y;
    
    
    
    
    player.position = Add3F32(player.position, Scale3F32(move_dir, move_speed * dt));
    
    tick.camera_eye[0] = player.position;
    //tick.camera_eye[0] = Add3F32(tick.camera_eye[0], Scale3F32(move_dir, 1.0f * dt));
    
    
    Vec2F32 half_dim = Div2F32(viewport_dim, V2F32(2, 2));
    
    Range2F32 left_viewport = R2F32P(viewport_rect.x0, viewport_rect.y0, viewport_rect.x1/2, viewport_rect.y1);
    Range2F32 right_viewport = Shift2F32(left_viewport, V2F32(half_dim.x, 0));
    
    
    
    
    g_state.current_mousepos.x = Clamp(0.f, g_state.current_mousepos.x, viewport_dim.x);
    g_state.current_mousepos.y = Clamp(0.f, g_state.current_mousepos.y, viewport_dim.y);
    
    
    Vec2F32 mouse_delta = Sub2F32(g_state.current_mousepos, g_state.last_mousepos);
    Vec2F32 mouse_normalized = Normalized2F32(mouse_delta);
    
    
    flycam.yaw += (mouse_delta.x * cam_look_speed * dt);
    flycam.pitch += (-mouse_delta.y * cam_look_speed * dt);
    
    F32 near_z = 0.1f;
    F32 far_z = 100.0f;
    
    Mat4x4F32 matrix_projection = MakePerspective4x4F32(90.0f, viewport_dim.x / viewport_dim.y, near_z, far_z);
    Mat4x4F32 matrix_view  = MakeLookAt4x4F32(tick.camera_eye[0], tick.camera_target[0], V3F32(0, 1, 0));
    
    
    g_state.last_mousepos = g_state.current_mousepos;
    g_state.last_viewport_dim = viewport_dim;
    
    
    
    //~ Clay UI
    // All clay layouts are declared between Clay_BeginLayout and Clay_EndLayout
    Clay_BeginLayout();
    
    
    
    Clay_RenderCommandArray renderCommands = Clay_EndLayout(dt); // deltaTime is the time since the last frame, and is used for transitions
    
    
    
    
    //~ Render
    // R_WindowBeginFrame()
    
    DrawBucket *bucket = BucketMake(frame_scratch.arena);
    PushBucket(frame_scratch.arena, bucket);
    
    tval += dt * 0.5f;
    
    glViewport(0, 0, viewport_dim.x, viewport_dim.y);
    glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    
    
    for (U32 i = 0; i < renderCommands.length; i += 1)
    {
      Clay_RenderCommand *render_command = &renderCommands.internalArray[i];
      switch (render_command->commandType)
      {
        case CLAY_RENDER_COMMAND_TYPE_RECTANGLE:
        {
          Clay_BoundingBox bbox = render_command->boundingBox;
          Clay_Color cc = render_command->renderData.rectangle.backgroundColor;
          Vec4F32 color = V4F32(cc.r / 255.0f, cc.g / 255.0f, cc.b / 255.0f, cc.a / 255.0f);
          
          Range2F32 rect = R2F32Rect(bbox.x, bbox.y, bbox.width, bbox.height);
          DrawRect2D(rect, .color = color);
        }break;
        default:{}break;
        
      }
    }
    
    {
      glBindVertexArray(r_ogl_state->all_purpose_vao);
      glUseProgram(r_ogl_state->shaders[R_PassKind_Geo3D]);
      
      glUniformMatrix4fv(glGetUniformLocation(r_ogl_state->shaders[R_PassKind_Geo3D], "u_projection"), 1, GL_FALSE, &matrix_projection.elements[0][0]);
      glUniformMatrix4fv(glGetUniformLocation(r_ogl_state->shaders[R_PassKind_Geo3D], "u_view"), 1, GL_FALSE, &matrix_view.elements[0][0]);
    }
    
    Vec3F32 position = V3F32(0.f, 0.f, 0.f);
    Vec3F32 scale = V3F32(1.f, 1.f, 1.f);
    
    debug_render_mesh_from_name(str8_lit("Cube"), Add3F32(position, V3F32(10, 0, 0)), scale);
    debug_render_mesh_from_name(str8_lit("Suzanne"), Add3F32(position, V3F32(5, 0, 0)), scale);
    debug_render_mesh_from_name(str8_lit("RetroKeyboard"), Add3F32(position, V3F32(0, 0, 0)), scale);
    debug_render_mesh_from_name(str8_lit("RetroGameBoy"), Add3F32(position, V3F32(-5, 0, 0)), scale);
    debug_render_mesh_from_name(str8_lit("RetroMonitor"), Add3F32(position, V3F32(-10, 0, 0)), scale);
    
    
    //- Debug Draw Slots 
    
    
    
    
    
    String8 yaw_str = str8f(frame_scratch.arena, "Yaw: %f", flycam.yaw);
    
    String8 mouse_pos_str = str8f(frame_scratch.arena, "M_Pos:(%.0f, %.0f)", g_state.current_mousepos.x, g_state.current_mousepos.y);
    
    
    debug_draw_text_slot_colored(fps_string, 0, V4F32(0.f, 1.f, 0.f, 1.f));
    
    Vec4F32 lmb_color = g_state.mbutton_down[1] ? V4F32(0, 1, 0, 1) : V4F32(1, 0, 0, 1);
    Vec4F32 rmb_color = g_state.mbutton_down[3] ? V4F32(0, 1, 0, 1) : V4F32(1, 0, 0, 1);
    
    
    
    
    debug_draw_text_slot_colored(str8_lit("LMB"), 1, lmb_color);
    debug_draw_text_slot_colored(str8_lit("RMB"), 2, rmb_color);
    
    
    
    
    
    PopBucket();
    R_WindowSubmit(win, gfx, &bucket->passes);
    
    //- Swap Buffer 
    SDL_Window *window = (SDL_Window *)win.u64[0];
    if(!SDL_GL_SwapWindow(window))
    {
      fprintf(stderr, "[SDL] %s\n", SDL_GetError());
    }
    SDL_SyncWindow(window);
    
    temp_end(frame_scratch);
  }
  
  scratch_end(scratch);
}
