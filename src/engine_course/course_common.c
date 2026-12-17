#define STB_IMAGE_IMPLEMENTATION
#include "third_party/stb/stb_image.h"


// NOTE(Seppo): stub r_init and manual init for now.
internal void 
r_init(CmdLine *cmdline)
{
  
}

//~ Asset

internal void
asset_init()
{
  Arena *arena = arena_alloc();
  AssetState *state = push_struct(arena, AssetState);
  
  state->arena = arena;
  state->shaders_path  = str8f(state->arena, "%S/data/shaders", get_process_info()->binary_path);
  state->textures_path = str8f(state->arena, "%S/data/textures", get_process_info()->binary_path);
  state->fonts_path = str8f(state->arena, "%S/data/fonts", get_process_info()->binary_path);
  state->meshes_path = str8f(state->arena, "%S/data/meshdata", get_process_info()->binary_path);
  
  asset_state = state;
}


internal void
asset_registry_init()
{
  Temp scratch = scratch_begin(0, 0);
  
  Arena *arena = arena_alloc();
  AssetRegistry *registry = push_struct(arena, AssetRegistry);
  registry->arena = arena;
  
  
  
  AssetLoadFileArray files = { asset_load_files, ArrayCount(asset_load_files) };
  for EachIndex(idx, files.count)
  {
    
    Asset asset = {0};
    
    asset.id = files.v[idx].id;
    asset.tags = files.v[idx].tag;
    asset.name = files.v[idx].default_name;
    
    B32 is_mesh = asset.tags & AssetTag_Mesh;
    
    if (is_mesh) 
    {
      String8 data = data_from_file_path(scratch.arena, str8f(scratch.arena, "%S/data/%S", get_process_info()->binary_path, files.v[idx].local_path));
      printf("%s\n", str8f(scratch.arena, "%S/data/%S", get_process_info()->binary_path, files.v[idx].local_path).str);
      MeshData mesh = {0};
      
      OBJ_MeshInfo *info = obj_mesh_info_from_memory(scratch.arena, data, 1);
      VertexIndexBufferPair vtx_idx_pair = vtx_idx_buffer_pair_from_obj_mesh_info(registry->arena, info);
      mesh.vtx_idx_pair = vtx_idx_pair;
      mesh.id = asset.id;
      
      asset.mesh_data = mesh;
      registry->loaded_assets[asset.id] = asset;
    }
  }
  
  asset_registry = registry;
  scratch_end(scratch);
}

internal String8
data_from_resource_filename(String8 file_name, AssetTag tag)
{
  Temp scratch = scratch_begin(0, 0);
  String8 data = {0};
  switch(tag)
  {
    default:{}break;
    case AssetTag_Shader:
    {
      String8 path = str8f(scratch.arena, "%S/%S", asset_state->shaders_path, file_name);
      data = data_from_file_path(asset_state->arena, path);
    }break;
    case AssetTag_Texture2D:
    {
      String8 path = str8f(scratch.arena, "%S/%S", asset_state->textures_path, file_name);
      data = data_from_file_path(asset_state->arena, path);
    }break;
    case AssetTag_Font:
    {
      String8 path = str8f(scratch.arena, "%S/%S", asset_state->fonts_path, file_name);
      data = data_from_file_path(asset_state->arena, path);
    }break;
    case AssetTag_Mesh:
    {
      String8 path = str8f(scratch.arena, "%S/%S", asset_state->meshes_path, file_name);
      data = data_from_file_path(asset_state->arena, path);
    }break;
  }
  
  scratch_end(scratch);
  return data;
}

internal String8
path_from_resource_filename(Arena *arena, String8 file_name, AssetTag kind)
{
  String8 path = {0};
  switch(kind)
  {
    default:{}break;
    case AssetTag_Shader:
    case AssetTag_Texture2D:
    case AssetTag_Font:
    {
      NotImplemented;
    }
    case AssetTag_Mesh:
    {
      if (arena == 0)
      {
        path = str8f(asset_state->arena, "%S/%S", asset_state->meshes_path, file_name);
      }
      else
      {
        path = str8f(arena, "%S/%S", asset_state->meshes_path, file_name);
      }
    };
  }
  return path;
}

internal AssetID 
asset_id_from_name(String8 name)
{
  AssetID id = 0;
  for EachIndex(idx, AID_COUNT)
  {
    Asset asset = asset_registry->loaded_assets[idx];
    if (str8_match(name, asset.name, 0))
    {
      id = asset.id;
      break;
    }
  }
  return id;
}

internal Asset 
asset_from_asset_id(AssetID id)
{
  return asset_registry->loaded_assets[id];
}


internal MeshData
asset_mesh_from_id(AssetID id)
{
  MeshData data = {0};
  
  
  data = asset_registry->loaded_assets[id].mesh_data;
  
  
  return data;
}



//~Common Init
internal void
course_common_init(CmdLine  *cmdline)
{
  
  SDL_InitFlags sdl_flags = SDL_INIT_VIDEO | SDL_INIT_EVENTS;
	if(!SDL_Init(sdl_flags))
	{
		fprintf(stderr, "SDL_Init Failed...\n");
	}
  
  //- assets  
  asset_init();
  asset_registry_init();
  
  
  //- opengl core 
  // NOTE(Seppo): Will probably be moved into R_Init() that runs before entry_point
  r_ogl_load_functions();
  r_ogl_init(cmdline);
  
  
  //- font atlas 
  Vec2S32 fa_size = {0};
  S32 fa_channels;
  String8 fa_data = data_from_resource_filename(str8_lit("RobotoMono-FontAtlas.png"), AssetTag_Texture2D);
  U8 *fa_loaded = stbi_load_from_memory((U8 *)fa_data.str, (S32)fa_data.size, &fa_size.x, &fa_size.y, &fa_channels, 4);
  
  R_Handle font_atlas = R_Tex2DAlloc(fa_size, R_Tex2DFormat_RGBA8, fa_loaded);
  Vec2S32 glyph_size = {16, 16};
  FNT_FontInfo *font_info = FNT_FontInfoMake(asset_state->arena, font_atlas, fa_size, glyph_size, 32, 126);
  font_init(font_info);
  
  
  //~ Shader setup
  {
    //- UI Shader 
    {
      String8 ui_vert_glsl = data_from_resource_filename(str8_lit("ui_vert.glsl"), AssetTag_Shader);
      String8 ui_frag_glsl = data_from_resource_filename(str8_lit("ui_frag.glsl"), AssetTag_Shader);
      
      GLuint vshad = ogl_make_shader(ui_vert_glsl, GL_VERTEX_SHADER);
      GLuint fshad = ogl_make_shader(ui_frag_glsl, GL_FRAGMENT_SHADER);
      
      
      GLuint shaders[2] =
      {
        vshad,
        fshad
      };
      
      GLuint program = ogl_make_program(shaders, 2);
      r_ogl_state->shaders[R_PassKind_UI] = program; 
      
    }
    
    //- Geo3D Shader 
    {
      String8 geo3d_vert_glsl = data_from_resource_filename(str8_lit("geo3d_vert.glsl"), AssetTag_Shader);
      String8 geo3d_frag_glsl = data_from_resource_filename(str8_lit("geo3d_frag.glsl"), AssetTag_Shader);
      
      GLuint vshad = ogl_make_shader(geo3d_vert_glsl, GL_VERTEX_SHADER);
      GLuint fshad = ogl_make_shader(geo3d_frag_glsl, GL_FRAGMENT_SHADER);
      
      GLuint shaders[2] =
      {
        vshad,
        fshad
      };
      
      GLuint program = ogl_make_program(shaders, 2);
      r_ogl_state->shaders[R_PassKind_Geo3D] = program;
    }
    
    
    //- TileGrid3D Shader 
    {
      String8 tilegrid3d_vert_glsl = data_from_resource_filename(str8_lit("tilegrid3d_vert.glsl"), AssetTag_Shader);
      String8 tilegrid3d_frag_glsl = data_from_resource_filename(str8_lit("tilegrid3d_frag.glsl"), AssetTag_Shader);
      
      GLuint vshad = ogl_make_shader(tilegrid3d_vert_glsl, GL_VERTEX_SHADER);
      GLuint fshad = ogl_make_shader(tilegrid3d_frag_glsl, GL_FRAGMENT_SHADER);
      
      GLuint shaders[2] =
      {
        vshad,
        fshad
      };
      
      GLuint program = ogl_make_program(shaders, 2);
      r_ogl_state->shaders[R_PassKind_TileGrid3D] = program;
    }
  }
  
  
  
  D_Init();
}

//~ Draw 3D

internal void
debug_draw_mesh_from_name(String8 name, Vec3F32 position, Vec3F32 scale)
{
  AssetID id = asset_id_from_name(name);
  Asset asset = asset_from_asset_id(id);
  R_OGL_Mesh3D *mesh = r_ogl_mesh3d_from_handle(asset.mesh_handle);
  
  if (MemoryIsZeroStruct(&mesh)) return;
  
  {
    glBindVertexArray(r_ogl_state->all_purpose_vao);
    glUseProgram(r_ogl_state->shaders[R_PassKind_Geo3D]);
    
    glBindBuffer(GL_ARRAY_BUFFER, r_ogl_state->shared_buffer_64mb.vtx_handle);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, r_ogl_state->shared_buffer_64mb.idx_handle);
    
    glEnableVertexAttribArray(0);
    glVertexAttribDivisor(0, 0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0);
    
    glEnableVertexAttribArray(1);
    glVertexAttribDivisor(1, 0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)OffsetOf(Vertex, normal));
    
    glEnableVertexAttribArray(2);
    glVertexAttribDivisor(2, 0);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)OffsetOf(Vertex, st));
    
    Vec3F32 rotation_axis = V3F32(1, 1, 1);
    
    Mat4x4F32 trs = {0};
    
    Mat4x4F32 t = MakeTranslate4x4F32(position);
    Mat4x4F32 r = MakeRotate4x4F32(rotation_axis, 0.f);
    Mat4x4F32 s = MakeScale4x4F32(scale);
    
    trs = Mul4x4F32(t, r);
    trs = Mul4x4F32(trs, s);
    
    glUniformMatrix4fv(glGetUniformLocation(r_ogl_state->shaders[R_PassKind_Geo3D], "u_transform"), 1, GL_FALSE, &trs.elements[0][0]);
    
    //- Optional Texture 
    {
      R_OGL_Tex2D *texture = 0; // optionally add texture
      GLuint texture_id = r_ogl_state->white_texture;
      
      if (texture)
      {
        texture_id = texture->id;
      }
      
      glActiveTexture(GL_TEXTURE0);
      glBindTexture(GL_TEXTURE_2D, texture_id);
      
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
      
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
      
      
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, 0); 
      glUniform1i(glGetUniformLocation(r_ogl_state->shaders[R_PassKind_Geo3D], "u_texture"), 0);
    }
  }
  
  Vec3F32 light_pos = V3F32(1.f, 2.f, 0.f);
  glUniform3fv(glGetUniformLocation(r_ogl_state->shaders[R_PassKind_Geo3D], "u_light_pos"), 1, &light_pos.v[0]);
  
  
  glDrawElementsBaseVertex(GL_TRIANGLES,
                           mesh->idx_count,
                           GL_UNSIGNED_INT, 
                           (void*)(sizeof(U32)*mesh->base_idx),
                           mesh->base_vtx);
}



//~ Draw Ops

internal void
DrawInit(void)
{
  Arena *arena = arena_alloc();
  DrawState *state = push_struct(arena, DrawState);
  state->arena = arena;
  U32 white_data = 0xffffffff;
  Vec2S32 size = { 1, 1 };
  state->white_texture = R_Tex2DAlloc(size, R_Tex2DFormat_RGBA8, &white_data);
  draw_state = state;
  
  Arena *ctx_arena = arena_alloc();
  DrawContext *ctx = push_struct(ctx_arena, DrawContext);
  ctx->arena = ctx_arena;
  ctx->top_bucket = 0;
  ctx->free_bucket = 0;
  draw_ctx = ctx;
}

internal void
font_init(FNT_FontInfo *default_font)
{
  default_font_info = default_font;
}

internal DrawBucket *
BucketMake(Arena *arena)
{
  DrawBucket *bucket =  push_array(arena, DrawBucket, 1);
  return bucket;
}

internal void
PushBucket(Arena *arena, DrawBucket *bucket)
{
  DrawBucketNode *node = draw_ctx->free_bucket;
  if (node != 0)
  {
    SLLStackPop(draw_ctx->free_bucket);
  }
  else
  {
    node = push_array(draw_ctx->arena, DrawBucketNode, 1);
  }
  node->arena = arena;
  node->bucket = bucket;
  SLLStackPush(draw_ctx->top_bucket, node);
}

internal void 
PopBucket(void)
{
  DrawBucketNode *node = draw_ctx->top_bucket;
  SLLStackPop(draw_ctx->top_bucket);
  SLLStackPush(draw_ctx->free_bucket, node);
}


internal DrawBucket * 
ActiveBucket()
{
  return draw_ctx->top_bucket->bucket; 
}
internal Arena * 
ActiveArena()
{
  return draw_ctx->top_bucket->arena;
}

internal void SubmitBucket(OS_Handle win, R_Handle gfx, DrawBucket *bucket)
{
  R_WindowSubmit(win, gfx, &bucket->passes);
}


internal R_Pass * PassFromBucket(Arena *arena, DrawBucket *bucket, R_PassKind kind)
{
  R_PassNode *node = bucket->passes.last;
  R_Pass *pass = 0;
  if (node == 0 || node->v.kind != kind)
  {
    pass = R_PassListPush(arena, &bucket->passes, kind);
  }
  else
  {
    pass = &node->v;
  }
  return pass;
}

internal R_Rect2DInst *
DrawRect2D_(Range2F32 rect, RectParams *p)
{
  
  Arena *arena = ActiveArena();
  DrawBucket *bucket = ActiveBucket();
  R_Pass *pass = PassFromBucket(arena, bucket, R_PassKind_UI);
  R_PassParams_UI *pass_params = pass->params_ui;
  R_RenderGroup2DNode *group = pass_params->rects.last;
  R_Handle texture = R_HandleMatch(p->texture, R_HandleZero()) ? draw_state->white_texture : p->texture;
  if(group == 0 ||
     (!R_HandleMatch(group->params.texture, texture)))
  {
    group = push_array(arena, R_RenderGroup2DNode, 1);
    SLLQueuePush(pass_params->rects.first, pass_params->rects.last, group);
    pass_params->rects.count += 1;
    group->params.texture = texture;
    group->params.texture_sample_kind = R_Tex2DSampleKind_Nearest;
    group->params.clip = R2F32P(0, 0, 0, 0);
    group->params.transparency = 0.0f;
    group->batches = R_BatchListMake(sizeof(R_Rect2DInst));
    
  }
  R_Rect2DInst *inst = R_BatchListPushInst(arena, &group->batches, 256);
  inst->dst_rect = rect;
  inst->src_rect = p->src_rect;
  inst->colors[0] = p->color;
  inst->colors[1] = p->color;
  inst->colors[2] = p->color;
  inst->colors[3] = p->color;
  
  inst->corner_radii[0] = p->radius;
  inst->corner_radii[1] = p->radius;
  inst->corner_radii[2] = p->radius;
  inst->corner_radii[3] = p->radius;
  
  inst->border_thickness = p->border_thickness;
  inst->softness = p->softness;
  inst->omit_texture = (F32)!!R_HandleIsZero(p->texture);
  
  return inst;
}

internal Vec2F32 
DrawText2D_(Vec2F32 pos, String8 string, Text2DParams *p)
{
  Vec2F32 trail = pos;
  
  U8 *cp = &string.str[0];
  for (U32 i = 0; i < string.size; i += 1)
  {
    Range2F32 src = FNT_R2F32FromCP(p->info, *cp);
    cp += 1;
    Vec2F32 dim = Dim2F32(src);
    Range2F32 dst = R2F32Rect(trail.x, trail.y, dim.x, dim.y);
    trail = Add2F32(trail, V2F32(dim.x, 0));
    DrawRect2D(dst, .color = p->color, .texture = p->info->atlas, .src_rect = src);
  }
  return trail;
};


//~ Debug helpers
internal void 
debug_toggle_wireframe(void)
{
	local_persist B32 wire_mode = 0;
  
	wire_mode = !wire_mode;
  
	if (wire_mode)
	{
		glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
	}
	else
	{
		glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
	}
}

internal void
debug_draw_text_slot(String8 string, S32 slot)
{
  slot = Clamp(0, slot, DEBUG_TEXT_SLOT_MAX);
  Vec2F32 pos = debug_text_slots[slot];
  D_PushText2D(pos, string);
}

internal void debug_draw_text_slot_colored(String8 string, S32 slot, Vec4F32 color)
{
  slot = Clamp(0, slot, DEBUG_TEXT_SLOT_MAX);
  Vec2F32 pos = debug_text_slots[slot];
  D_PushText2D(pos, string, .color = color);
}


internal void
KeyEvent(SDL_Keycode key, SDL_Keymod mod, bool down)
{
	switch(key)
	{
    case SDLK_A:
    case SDLK_LEFT:
    {
      g_state.dir_pressed[Dir3_Left] = down ? 1 : 0;
    }break;
    
    case SDLK_D:
    case SDLK_RIGHT:
    {
      g_state.dir_pressed[Dir3_Right] = down ? 1 : 0;
    }break;
    
    case SDLK_W:
    case SDLK_UP:
    {
      g_state.dir_pressed[Dir3_Forward] = down ? 1 : 0;
    }break;
    
    case SDLK_S:
    case SDLK_DOWN:
    {
      g_state.dir_pressed[Dir3_Backward] = down ? 1 : 0;
    }break;
    case SDLK_SPACE:
    {
      g_state.dir_pressed[Dir3_Up] = down ? 1 : 0;
    }break;
    case SDLK_LSHIFT:
    {
      g_state.dir_pressed[Dir3_Down] = down ? 1 : 0;
    }break;
    
		case SDLK_ESCAPE:
		{
			quit = 1;
		}break;
    
    case SDLK_F1:
    {
      if (down) g_state.mesh_index = MOD(g_state.mesh_index+1, AID_COUNT);
    }break;
    case SDLK_F2:
    {
      if (down) game_code = load_game_code();
    }break;
    case SDLK_F4:
    {
      if (down) { debug_toggle_wireframe(); }
    }break;
	}
} 

internal void 
MouseMotionEvent(F32 x, F32 y)
{
  g_state.current_mousepos.x = x;
  g_state.current_mousepos.y = y;
}


//~ Glyph & Font functios

#if 0
internal FontInfo * 
font_info_make(Arena* arena, R_Handle atlas, Vec2S32 size, Vec2S32 glyph_size, U8 first_cp, U8 last_cp)
{
  FontInfo *info = push_struct(arena, FontInfo);
  info->atlas = atlas;
  info->atlas_size = size;
  info->glyph_size = glyph_size;
  info->first_cp = first_cp;
  info->last_cp = last_cp;
  
  U8 opl = last_cp + 1;
  
  F32 x_shift_width = (F32)glyph_size.x;
  F32 y_shift_width = (F32)glyph_size.y;
  
  F32 x0 = 0.f;
  F32 y0 = 0.f;
  
  F32 x1 = x_shift_width;
  F32 y1 = y_shift_width;
  
  F32 max_width = (F32)size.x / (F32)glyph_size.x;
  F32 max_height = (F32)size.y / (F32)glyph_size.y;
  
  GlyphCoord *glyph_table = push_array(arena, GlyphCoord, opl);
  
  Range2F32 rng = R2F32P(x0, y0, x1, y1);
  
  F32 xoff = 0;
  F32 yoff = 0;
  
  
  for (U8 cp = first_cp; cp < opl; cp += 1)
  {
    
    Range2F32 r = Shift2F32(rng, Mul2F32(V2F32(x_shift_width, y_shift_width), V2F32(xoff, yoff)));
    glyph_table[cp].range = r;
    
    xoff += 1.f;
    if (xoff >= max_width)
    {
      xoff = 0.f;
      yoff += 1.f;
    }
  }
  
  info->glyph_table = glyph_table;
  
  return info;
}



internal Range2F32 
r2f32_from_cp(FontInfo *info, U8 cp)
{
  cp = Clamp(info->first_cp, cp, info->last_cp);
  return info->glyph_table[cp].range;
}

#endif


internal VertexIndexBufferPair 
vtx_idx_buffer_pair_from_obj_mesh_info(Arena *arena, OBJ_MeshInfo *info)
{
  Temp scratch = scratch_begin(&arena, 1);
  VertexIndexBufferPair vtx_idx_pair = {0};
  VertexArray vertex_array = {0};
  U32Array index_array = {0};
  
  
  U64 adjusted_idx_count = 0;
  
  
  for (U32 i = 0; i < info->face_count; i += 1)
  {
    U32 n = info->faces[i];
    U32 tris = n - 2;
    adjusted_idx_count += 3 * tris;
  }
  
  vertex_array.v = push_array(scratch.arena, Vertex, adjusted_idx_count);
  index_array.v = push_array(scratch.arena, U32, adjusted_idx_count);
  
  Vertex *vtx = vertex_array.v;
  U32 *idx = index_array.v;
  // OBJ_MeshInfo -> VertexArray & U32Array
  {
    Vec3F32 *positions = push_array(scratch.arena, Vec3F32, info->position_count);
    Vec3F32 *normals = push_array(scratch.arena, Vec3F32, info->normal_count);
    Vec2F32 *texcoords = push_array(scratch.arena, Vec2F32, info->texcoord_count);
    
    U32 poff = 0;
    for (int i = 0; i < info->position_count*3; i += 3)
    {
      
      /*       
            fprintf(stderr, "%f %f %f\n", 
                    info->positions[i+0],
                    info->positions[i+1],
                    info->positions[i+2]);
             */
      
      Vec3F32 pos = {0};
      
      pos.x = info->positions[i+0];
      pos.y = info->positions[i+1];
      pos.z = info->positions[i+2];
      
      positions[poff] = pos;
      poff += 1;
    }
    
    U32 noff = 0;
    for (int i = 0; i < info->normal_count*3; i += 3)
    {
      
      /*       
            fprintf(stderr, "%f %f %f\n", 
                    info->normals[i+0],
                    info->normals[i+1],
                    info->normals[i+2]);
             */
      
      Vec3F32 normal = {0};
      normal.x = info->normals[i+0];
      normal.y = info->normals[i+1];
      normal.z = info->normals[i+2];
      
      normals[noff] = normal;
      noff += 1;
    }
    
    U32 toff = 0;
    for (int i = 0; i < info->texcoord_count*2; i += 2)
    {
      
      /*       
            fprintf(stderr, "%f %f\n", 
                    info->texcoords[i+0],
                    info->texcoords[i+1]);
             */
      
      Vec2F32 st = {0};
      st.s = info->texcoords[i+0];
      st.t = info->texcoords[i+1];
      
      texcoords[toff] = st;
      toff += 1;
    }
    U32 voff = 0;
#if 0
    //- OLD 
    {
      voff = 0;
      for (U32 i = 0; i < info->index_count; i += 1)
      {
        Vertex v = {0};
        
        U32 p = info->indices[i].p;
        U32 t = info->indices[i].t;
        U32 n = info->indices[i].n;
        
        
        //fprintf(stderr, "%u/%u/%u\n", p, t, n);
        v.position = positions[p];
        v.normal = normals[n];
        v.st = texcoords[t];
        
        B32 dup_found = 0;
        U32 dup_idx = 0;
        for (U32 j = 0; j < voff; j += 1)
        {
          if (vtx[j].position.x == v.position.x &&
              vtx[j].position.y == v.position.y &&
              vtx[j].position.z == v.position.z &&
              vtx[j].normal.x == v.normal.x &&
              vtx[j].normal.y == v.normal.y &&
              vtx[j].normal.z == v.normal.z &&
              vtx[j].st.s == v.st.s &&
              vtx[j].st.t == v.st.t)
          {
            dup_idx = j;
            dup_found = 1;
            break;
          }
        }
        
        if (dup_found)
        {
          idx[i] = dup_idx;
        }
        else
        {
          vtx[voff] = v;
          idx[i] = voff;
          voff += 1;
        }
      }
    }
    
    for (U32 i = 0; i < info->index_count; i += 3)
    {
      Swap(U32, idx[i+1], idx[i+2]);
    }
#else
    //- NEW 
    {
      U32 base_idx = 0;
      U32 ioff = 0;
      voff = 0;
      for (U32 i = 0; i < info->face_count; i += 1)
      {
        for (U32 j = 1; j < info->faces[i] - 1; j += 1)
        {
          
          OBJ_Index adjusted_indices[3] = 
          {
            info->indices[base_idx+0],
            info->indices[base_idx+j+1],
            info->indices[base_idx+j],
          };
          
          
          
          for (U32 k = 0; k < 3; k += 1)
          {
            Vertex v = {0};
            
            U32 p = adjusted_indices[k].p;
            U32 t = adjusted_indices[k].t;
            U32 n = adjusted_indices[k].n;
            
            v.position = positions[p];
            v.normal = normals[n];
            v.st = texcoords[t];
            
            B32 dup_found = 0;
            U32 dup_idx = 0;
            for (U32 e = 0; e < voff; e += 1)
            {
              if (vtx[e].position.x == v.position.x &&
                  vtx[e].position.y == v.position.y &&
                  vtx[e].position.z == v.position.z &&
                  vtx[e].normal.x == v.normal.x &&
                  vtx[e].normal.y == v.normal.y &&
                  vtx[e].normal.z == v.normal.z &&
                  vtx[e].st.s == v.st.s &&
                  vtx[e].st.t == v.st.t)
              {
                dup_idx = e;
                dup_found = 1;
                break;
              }
            }
            
            if (dup_found)
            {
              idx[ioff] = dup_idx;
              ioff += 1;
            }
            else
            {
              vtx[voff] = v;
              idx[ioff] = voff;
              ioff += 1;
              voff += 1;
            }
          }
        }
        
        base_idx += info->faces[i];
      }
      
    }
#endif
    
    
    
    
    
    vertex_array.count = voff;
    index_array.count = info->index_count;
    
    vtx_idx_pair.vertices.v = push_array_no_zero(arena, Vertex, voff);
    vtx_idx_pair.vertices.count = voff;
    
    vtx_idx_pair.indices.v = push_array_no_zero(arena, U32, adjusted_idx_count);
    vtx_idx_pair.indices.count = adjusted_idx_count;
    
    MemoryCopy(vtx_idx_pair.vertices.v, vtx, vtx_idx_pair.vertices.count * sizeof(Vertex));
    MemoryCopy(vtx_idx_pair.indices.v, idx, vtx_idx_pair.indices.count * sizeof(U32));
  }
  
  return vtx_idx_pair;
}



//~ Hot Reloading
internal GameCode
load_game_code(void)
{
  Temp scratch = scratch_begin(0, 0);
  String8 path = str8f(scratch.arena, "%S/game.so", get_process_info()->binary_path);
  
  GameCode result = {0};
  
  
  result.update = (Update *)UpdateStub;
  
  Library game_lib = library_open(path);
  if (!MemoryIsZeroStruct(&game_lib))
  {
    result.update = (Update *)library_load_proc(game_lib, str8_lit("Update"));
    result.game_lib = game_lib;
  }
  
  
  scratch_end(scratch);
  return result;
}