#define BUILD_TARGET "Week3: OBJ Loading"

// External Includes
#include <GL/glew.h>
#include <SDL3/SDL.h>

#define STB_IMAGE_IMPLEMENTATION
#define STB_TRUETYPE_IMPLEMENTATION
#include "third_party/stb/stb_image.h"
#include "third_party/stb/stb_truetype.h"

// Layer Includes [H]
#include "base/base_inc.h"
#include "geo3d/geo3d_inc.h"
#include "os/os_core.h"
#include "os/gfx/os_gfx_sdl.h"
#include "render/render_inc.h"
#include "obj_loader/obj_loader.h"
#include "week3.h"

// Layer Includes [C]
#include "base/base_inc.c"
#include "geo3d/geo3d_inc.c"
#include "os/os_core.c"
#include "os/gfx/os_gfx_sdl.c"
#include "render/render_inc.c"
#include "obj_loader/obj_loader.c"
#include "week3.c"


//~ @Globals






internal void
entry_point(CmdLine *cmdline)
{
	Temp scratch = scratch_begin(0, 0);
  
	SDL_InitFlags sdl_flags = SDL_INIT_VIDEO | SDL_INIT_EVENTS;
	if(!SDL_Init(sdl_flags))
	{
		fprintf(stderr, "SDL_Init Failed...\n");
	}
  
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
  
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
	SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
	SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 16);
  
  
#if !defined(BUILD_TARGET)
#define BUILD_TARGET "week3"
#endif
  
	SDL_WindowFlags win_flags = SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE;
	SDL_Window *window = SDL_CreateWindow(BUILD_TARGET, W_WIDTH, W_HEIGHT, win_flags);
	SDL_GLContext gl_ctx = SDL_GL_CreateContext(window);
  
	AppInit(W_WIDTH, W_HEIGHT);
  
	r_ogl_load_functions();
	r_ogl_init(cmdline);
  
  // Pass Setup
  {
    R_RenderGroup2D *group = push_struct(r_ogl_state->arena, R_RenderGroup2D);
    group->batches = r_batch_list_make(sizeof(R_Rect2DInst));
    ui_group = group;
  }
  
	// OBJ LOADING TEST
  
  String8 shaders_dir_path = str8f(scratch.arena, "%S/data/shaders", get_process_info()->binary_path);
  String8 textures_dir_path = str8f(scratch.arena, "%S/data/textures", get_process_info()->binary_path);
  String8 meshdata_dir_path = str8f(scratch.arena, "%S/data/meshdata", get_process_info()->binary_path);
  String8 fonts_dir_path = str8f(scratch.arena, "%S/data/fonts", get_process_info()->binary_path);
  
  String8 ui_vert_path = str8f(scratch.arena, "%S/ui_vert.glsl", shaders_dir_path);
  String8 ui_frag_path = str8f(scratch.arena, "%S/ui_frag.glsl", shaders_dir_path);
  
  String8 ui_vert_glsl = data_from_file_path(scratch.arena, ui_vert_path);
  String8 ui_frag_glsl = data_from_file_path(scratch.arena, ui_frag_path);
  
  String8 obj_src_path = str8f(scratch.arena, "%S/triangulated_cube.obj", meshdata_dir_path);
  String8 obj_data = data_from_file_path(scratch.arena, obj_src_path);
  
  
  String8 geo3d_vert_path = str8f(scratch.arena, "%S/geo3d_vert.glsl", shaders_dir_path);
  String8 geo3d_frag_path = str8f(scratch.arena, "%S/geo3d_frag.glsl", shaders_dir_path);
  
  String8 geo3d_vert_glsl = data_from_file_path(scratch.arena, geo3d_vert_path);
  String8 geo3d_frag_glsl = data_from_file_path(scratch.arena, geo3d_frag_path);
  
  String8 img_src_path = str8f(scratch.arena, "%S/debug_texture1_128x32.png", textures_dir_path);
  String8 img_data = data_from_file_path(scratch.arena, img_src_path);
  
  String8 font_path = str8f(scratch.arena, "%S/RobotoMono-Regular.ttf", fonts_dir_path);
  String8 font_data = data_from_file_path(scratch.arena, font_path);
  
  stbtt_fontinfo font;
  stbtt_InitFont(&font, font_data.str, stbtt_GetFontOffsetForIndex(font_data.str, 0));
  S32 width, height, xoff, yoff;
  U8 *font_bitmap = stbtt_GetCodepointBitmap(&font,
                                             1.0f,
                                             1.0f,
                                             'S', &width, &height, &xoff, &yoff);
  
  //- stb_truetype font 
  enum { FIRST_CHAR = 32, CHAR_COUNT = 95 };
  stbtt_packedchar chars[CHAR_COUNT];
  U8 *atlas = push_array(r_ogl_state->arena, U8, 512*512);
  stbtt_pack_context pack;
  stbtt_PackBegin(&pack, atlas, 512, 512, 0, 1, NULL);
  stbtt_PackFontRange(&pack, font_data.str, 0, 32.0f, FIRST_CHAR, CHAR_COUNT, chars);
  stbtt_PackEnd(&pack);
  
  int x;
  int y;
  int comp;
  int comp_req = 4;
  
  U8 *loaded_bitmap = stbi_load_from_memory((U8 *)img_data.str, img_data.size, &x, &y, &comp, comp_req);
  
  fprintf(stderr, "X: %d\nY: %d\nComp: %d\n", x, y, comp);
  
  
  OBJ_TokenizeResult tokenize = obj_tokenize_from_string(scratch.arena, obj_data);
  OBJ_ParseResult parsed = obj_parse_from_text_tokens(scratch.arena, obj_data, tokenize.tokens);
  
  R_VertexAttribFlags flags = R_VertexAttribFormat_VNT;
  VertexIndexBufferPair pair = vtx_idx_buffer_pair_from_parsed_obj(scratch.arena, parsed, flags);
  
  
  fprintf(stderr, "Verts: %lu\nIndices: %lu\n", pair.vertices.count, pair.indices.count);
  
  GLuint vshad = ogl_make_shader(ui_vert_glsl, GL_VERTEX_SHADER);
  GLuint fshad = ogl_make_shader(ui_frag_glsl, GL_FRAGMENT_SHADER);
  
  
  GLuint shaders[2] =
  {
    vshad,
    fshad
  };
  
  GLuint program = ogl_make_program(shaders, 2);
  r_ogl_state->shaders[R_PassKind_UI] = program; 
  
  /*{
    GLuint vshad = ogl_make_shader(geo3d_vert_glsl, GL_VERTEX_SHADER);
    GLuint fshad = ogl_make_shader(geo3d_frag_glsl, GL_FRAGMENT_SHADER);
    
    
    GLuint shaders[2] =
    {
      vshad,
      fshad
    };
    
    GLuint program = ogl_make_program(shaders, 2);
    r_ogl_state->shaders[R_PassKind_Geo3D] = program; 
  }*/
  
  
  
  glGenVertexArrays(1, &r_ogl_state->all_purpose_vao);
  glBindVertexArray(r_ogl_state->all_purpose_vao);
  
  {
    glGenBuffers(1, &r_ogl_state->scratch_buffer_64kb);
    glBindBuffer(GL_ARRAY_BUFFER, r_ogl_state->scratch_buffer_64kb);
    glBufferData(GL_ARRAY_BUFFER, KB(64), 0, GL_STREAM_DRAW);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
  }
  
  {
    glGenTextures(1, &r_ogl_state->white_texture);
    glBindTexture(GL_TEXTURE_2D, r_ogl_state->white_texture);
    U32 white_pixel = 0xffffffff;
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 1, 1, 0, GL_RGBA, GL_UNSIGNED_BYTE, &white_pixel);
  }
  
  //- BatchList Setup 
  
  
  Vec2S32 tex_size = {x, y};
  Vec2S32 fa_size = {512, 512};
  
  
  //R_Handle tex_handle = {0};
  R_Handle tex_handle = r_tex2d_alloc(tex_size, R_Tex2DFormat_RGBA8, (void *)loaded_bitmap);
  R_Handle fa_handle = r_tex2d_alloc(fa_size, R_Tex2DFormat_R8, (void *)atlas);
  stbtt_aligned_quad q;
  F32 fnt_x = 100.0f;
  F32 fnt_y = 100.0f;
  stbtt_GetPackedQuad(chars, 512, 512, FIRST_CHAR, &fnt_x, &fnt_y, &q, 1);
  
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
  glEnable(GL_BLEND);
  
  //~ MainLoop 
  U64 last_time = now_time_us();
  U64 now_time = now_time_us();
  for (;!quit;)
  {
    now_time = now_time_us();
    F64 dt = (F64)(now_time - last_time) / Million(1);
    last_time = now_time;
    
    
    draw_begin_frame();
    draw_rect(R2F32Rect(10, 10, 100, 100), V4F32(1.0f, 0.0f, 0.0f, 1.0f), 10.0f, 5.0f);
    draw_rect(R2F32Rect(120, 10, 100, 100), V4F32(1.0f, 0.0f, 0.0f, 1.0f), 10.0f, 5.0f);
    
    draw_image(R2F32P(q.x0, q.y0, q.x1, q.y1), R2F32P(q.s0, q.t0, q.s1, q.t1), fa_handle, V4F32(1.0f, 1.0f, 1.0f, 1.0f), 0.0f, 0.0f);
    
    
    // Render
    glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glViewport(0, 0, app_state->window_w, app_state->window_h);
    
    glUseProgram(r_ogl_state->shaders[R_PassKind_UI]);
    GLuint texture_id = r_ogl_state->white_texture;
    R_Tex2DFormat texture_fmt = R_Tex2DFormat_RGBA8;
    R_OGL_Tex2D *tex = r_ogl_tex2d_from_handle(fa_handle);
    if (tex != 0)
    {
      texture_id = tex->id;
      texture_fmt = tex->fmt;
    }
    
    R_BatchList *batches = &ui_group->batches;
    
    GLuint buffer = r_ogl_state->scratch_buffer_64kb;
    {
      glBindBuffer(GL_ARRAY_BUFFER, buffer);
      U64 off = 0;
      for (R_BatchNode *batch_n = batches->first; batch_n != 0; batch_n = batch_n->next)
      {
        glBufferSubData(GL_ARRAY_BUFFER, off, batch_n->v.byte_count, batch_n->v.v);
        off += batch_n->v.byte_count;
      }
    }
    
    {
      R_OGL_AttributeArray inputs = { r_ogl_ui_input_attributes, ArrayCount(r_ogl_ui_input_attributes) };
      U64 off = 0;
      for EachIndex(idx, inputs.count)
      {
        glEnableVertexAttribArray(inputs.v[idx].index);
        glVertexAttribDivisor(inputs.v[idx].index, 1);
        glVertexAttribPointer(inputs.v[idx].index, inputs.v[idx].count, inputs.v[idx].type, GL_FALSE, sizeof(R_Rect2DInst), (void *)(off));
        off += inputs.v[idx].count*sizeof(F32);
      }
    }
    
    {
      glActiveTexture(GL_TEXTURE0);
      glBindTexture(GL_TEXTURE_2D, texture_id);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, 0);
      glUniform1i(glGetUniformLocation(r_ogl_state->shaders[R_PassKind_UI], "u_texture"), 0);
    }
    
    glUniform2f(glGetUniformLocation(r_ogl_state->shaders[R_PassKind_UI], "u_viewport_size_px"), (F32)app_state->window_w, (F32)app_state->window_h);
    
    glDrawArraysInstanced(GL_TRIANGLE_STRIP, 0, 4, batches->byte_count / batches->bytes_per_inst);
    
    
    SDL_GL_SwapWindow(window);
    PollEvents();
  }
  
  scratch_end(scratch);
}
