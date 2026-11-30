// stub function for now because the ordering of glfw and glew 
internal void
r_init(CmdLine *cmdline)
{
}


internal void dbg_dev_ctx_init()
{
  Arena *arena = arena_alloc();
  
  DBG_DevCtx *ctx = push_struct(arena, DBG_DevCtx);
  ctx->file_arena = arena;
  ctx->shaders_dir_path  = str8f(ctx->file_arena, "%S/data/shaders", get_process_info()->binary_path);
  ctx->textures_dir_path = str8f(ctx->file_arena, "%S/data/textures", get_process_info()->binary_path);
  ctx->meshdata_dir_path = str8f(ctx->file_arena, "%S/data/meshdata", get_process_info()->binary_path);
  
  dbg_dev_ctx = ctx;
}


internal VertexIndexBufferPair
vtx_idx_buffer_pair_from_parsed_obj(Arena *arena, OBJ_ParseResult parsed, R_VertexAttribFlags flags)
{
  Temp scratch = scratch_begin(&arena, 1);
  VertexBuffer result = {0};
  
  // unpack flags
  U64 bytes_per_vertex = 0;
  
  if (flags & R_VertexAttribFlag_XYZ)      { bytes_per_vertex += sizeof(F32)*3; }
  if (flags & R_VertexAttribFlag_Normals)  { bytes_per_vertex += sizeof(F32)*3; }
  if (flags & R_VertexAttribFlag_TexCoord) { bytes_per_vertex += sizeof(F32)*2; }
  
  Vec3F32 *positions = parsed.positions.v;
  Vec3F32 *normals = parsed.normals.v;
  Vec2F32 *texcoords = parsed.uvs.v;
  OBJ_PolygonFace *faces = parsed.faces.v;
  
  U64 num_faces = parsed.faces.count;
  U64 indices_per_face = 3;
  U64 total_indices = num_faces * indices_per_face;
  
  VertexF256 *vertices = push_array_no_zero(scratch.arena, VertexF256, total_indices);
  U32 *indices = push_array_no_zero(scratch.arena, U32, total_indices);
  
  U64 vtx_off = 0;
  U64 idx_off = 0;
  U32 next_new_index = 0;
  U64 total_duplicates_stripped = 0;
  
  for EachIndex(idx, num_faces)
  {
    OBJ_PolygonFace face = faces[idx];
    for (U32 i = 0; i < 3; i += 1)
    {
      U32 p_idx = face.v[i].p;
      U32 t_idx = face.v[i].t;
      U32 n_idx = face.v[i].n;
      
      
      Vec3F32 position = positions[p_idx];
      Vec3F32 normal = normals[n_idx];
      Vec2F32 uv = texcoords[t_idx];
      U32 new_index = next_new_index;
      B32 unique_vertex = 1;
      for (U32 j = 0; j < vtx_off; j += 1)
      {
        if ((EqualV3(vertices[j].position, position)) &&
            (EqualV3(vertices[j].normal, normal)) &&
            (EqualV2(vertices[j].st, uv)))
        {
          
          new_index = j;
          unique_vertex = 0;
          break;
        }
      }
      
      if (unique_vertex)
      {
        VertexF256 v = {0};
        v.position = position;
        v.normal = normal;
        v.st = uv;
        vertices[vtx_off] = v;
        vtx_off += 1;
        next_new_index += 1;
      }
      
      indices[idx_off] = new_index;
      idx_off += 1;
    }
  }
  
  U64 vtx_count = vtx_off;
  
  VertexBuffer vtx_buffer = {0};
  IndexBuffer idx_buffer = {0};
  
  vtx_buffer.count = vtx_count * 8;
  vtx_buffer.v = push_array_no_zero(arena, F32, vtx_buffer.count);
  MemoryCopy(vtx_buffer.v, vertices, vtx_count*sizeof(VertexF256));
  
  idx_buffer.count = total_indices;
  idx_buffer.v = push_array_no_zero(arena, U32, total_indices);
  MemoryCopy(idx_buffer.v, indices, sizeof(U32)*total_indices);
  
  VertexIndexBufferPair pair = {0};
  pair.vertices = vtx_buffer;
  pair.indices = idx_buffer;
  
  return pair;
  scratch_end(scratch);
}

internal void
draw_rect(Range2F32 range, Vec4F32 color, F32 corner_radius, F32 border_thickness)
{
  Arena *arena = draw_ctx->arena;
  R_BatchList *batches = &ui_group->batches;
  
  R_Rect2DInst *rect =(R_Rect2DInst *)r_batch_list_push_inst(arena, batches, 256);
  rect->dst_rect = range;
  rect->src_rect = R2F32P(0, 0, 0, 0);
  rect->colors[0] = color;
  rect->colors[1] = color;
  rect->colors[2] = color;
  rect->colors[3] = color;
  
  rect->corner_radii[0] = corner_radius;
  rect->corner_radii[1] = corner_radius;
  rect->corner_radii[2] = corner_radius;
  rect->corner_radii[3] = corner_radius;
  rect->border_thickness = border_thickness;
  
  rect->softness = 0.0f;
  rect->white_texture_override = 1.0f;
}

internal void 
draw_image(Range2F32 dst, Range2F32 src, R_Handle texture, Vec4F32 color, F32 corner_radius,  F32 border_thickness)
{
  Arena *arena = draw_ctx->arena;
  R_BatchList *batches = &ui_group->batches;
  
  R_Rect2DInst *rect =(R_Rect2DInst *)r_batch_list_push_inst(arena, batches, 256);
  rect->dst_rect = dst;
  rect->src_rect = src;
  rect->colors[0] = color;
  rect->colors[1] = color;
  rect->colors[2] = color;
  rect->colors[3] = color;
  
  rect->corner_radii[0] = corner_radius;
  rect->corner_radii[1] = corner_radius;
  rect->corner_radii[2] = corner_radius;
  rect->corner_radii[3] = corner_radius;
  rect->border_thickness = border_thickness;
  
  rect->softness = 0.0f;
  rect->white_texture_override = 0.0f;
}

internal void
draw_begin_frame()
{
  if (draw_ctx == 0)
  {
    Arena *arena = arena_alloc();
    draw_ctx = push_struct(arena, DrawContext);
    draw_ctx->arena = arena;
    draw_ctx->arena_frame_start = arena_pos(arena);
  }
  arena_pop_to(draw_ctx->arena, draw_ctx->arena_frame_start);
}

internal void
AppInit(S32 width, S32 height)
{
	Arena *arena = arena_alloc();
  
	AppState *state = push_struct(arena, AppState);
  
	state->arena = arena;
	state->window_x = 0;
	state->window_y = 0;
	state->window_w = width;
	state->window_h = height;
  
	app_state = state;
}



