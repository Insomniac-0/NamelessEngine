internal void
r_ogl_load_functions()
{
	glewInit();
}

internal void
r_ogl_init(CmdLine *cmdline)
{
	glViewport(0, 0, 100, 100);
	glEnable(GL_DEPTH_TEST);
  
  
#if BUILD_DEBUG
	glEnable(GL_DEBUG_OUTPUT);
  glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
  glDebugMessageControl(GL_DEBUG_SOURCE_API, GL_DEBUG_TYPE_ERROR, GL_DEBUG_SEVERITY_HIGH, 0, 0, GL_TRUE);
  glDebugMessageCallback(r_ogl_debug_message_callback, 0);
#endif
  
	glEnable(GL_CULL_FACE);
	glCullFace(GL_BACK);
	glFrontFace(GL_CCW);
  
  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
  
	Arena *arena = arena_alloc();
	r_ogl_state = push_struct(arena, R_OGL_State);
	r_ogl_state->arena = arena;
  
  glGenVertexArrays(1, &r_ogl_state->all_purpose_vao);
  glBindVertexArray(r_ogl_state->all_purpose_vao);
  
  {
    glGenBuffers(1, &r_ogl_state->scratch_buffer_64kb);
    glBindBuffer(GL_ARRAY_BUFFER, r_ogl_state->scratch_buffer_64kb);
    glBufferData(GL_ARRAY_BUFFER, KB(64), 0, GL_DYNAMIC_DRAW);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
  }
  {
    glGenBuffers(1, &r_ogl_state->scratch_buffer_64mb);
    glBindBuffer(GL_ARRAY_BUFFER, r_ogl_state->scratch_buffer_64mb);
    glBufferData(GL_ARRAY_BUFFER, MB(64), 0, GL_DYNAMIC_DRAW);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
  }
  
  {
    glGenTextures(1, &r_ogl_state->white_texture);
    glBindTexture(GL_TEXTURE_2D, r_ogl_state->white_texture);
    U32 white_pixel = 0xffffffff;
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 1, 1, 0, GL_RGBA, GL_UNSIGNED_BYTE, &white_pixel);
  }
  
  //- Shared Buffer 
  {
    glGenBuffers(1, &r_ogl_state->shared_buffer_64mb.vtx_handle);
    glBindBuffer(GL_ARRAY_BUFFER, r_ogl_state->shared_buffer_64mb.vtx_handle);
    glBufferData(GL_ARRAY_BUFFER, MB(64), 0, GL_STATIC_DRAW);
    
    glGenBuffers(1, &r_ogl_state->shared_buffer_64mb.idx_handle);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, r_ogl_state->shared_buffer_64mb.idx_handle);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, KB(64), 0, GL_STATIC_DRAW);
    
    glEnableVertexAttribArray(10);
    glVertexAttribDivisor(10, 0);
    glVertexAttribPointer(10, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0);
    
    glEnableVertexAttribArray(11);
    glVertexAttribDivisor(11, 0);
    glVertexAttribPointer(11, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)OffsetOf(Vertex, normal));
    
    glEnableVertexAttribArray(12);
    glVertexAttribDivisor(12, 0);
    glVertexAttribPointer(12, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)OffsetOf(Vertex, st));
    
    
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
  }
}


// Shader helpers






internal GLuint
ogl_make_shader(String8 src, GLenum kind)
{
  Temp scratch = scratch_begin(0, 0);
  
  // create shaders
  GLuint shader = glCreateShader(kind);
	GLint size = src.size;
  
  glShaderSource(shader, 1, (char **)&src.str, &size);
  glCompileShader(shader);
  
  
  // check status
  GLint compile_status = 0;
  glGetShaderiv(shader, GL_COMPILE_STATUS, &compile_status);
  
  if (compile_status == 0)
  {
    {
      String8 log = {0};
      GLint info_log_length = 0;
      glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &info_log_length);
      if (info_log_length > 0)
      {
        U8 *buffer = push_array(scratch.arena, U8, info_log_length + 1);
        GLint length = 0;
        glGetShaderInfoLog(shader, info_log_length + 1, &length, (GLchar*)buffer);
        log = str8(buffer, length);   
      }
      const U8 *vendor = glGetString(GL_VENDOR);
      const U8 *renderer = glGetString(GL_RENDERER);
      const U8 *version = glGetString(GL_VERSION);
      const U8 *glsl_version = glGetString(GL_SHADING_LANGUAGE_VERSION);
      
      ogl_error_logf("%s\n%s\n%s\nShader Errors:\n%s\n",
                     vendor, renderer, version, glsl_version, log);
      
    }
    
    glDeleteShader(shader);
    shader = 0;
  }
  
  scratch_end(scratch);
  
  return shader;
}

internal GLuint
ogl_make_program(GLuint *shaders, U32 count)
{
  Temp scratch = scratch_begin(0, 0);
  
  GLuint program = glCreateProgram();
  for (U32 i = 0; i < count; i += 1)
  {
    glAttachShader(program, shaders[i]);
  }
  
  
  glLinkProgram(program);
  
  GLint link_status = 0;
  glGetProgramiv(program, GL_LINK_STATUS, &link_status);
  
  // handle Errors
  if (link_status == 0)
  {
    {
      String8 log = {0};
      GLint info_log_length = 0;
      glGetProgramiv(program, GL_INFO_LOG_LENGTH, &info_log_length);
      if (info_log_length > 0)
      {
        U8 *buffer = push_array(scratch.arena, U8, info_log_length + 1);
        GLint length = 0;
        glGetProgramInfoLog(program, info_log_length + 1, &length, (GLchar*)buffer);
        log = str8(buffer, length);
        
      }
      
      const U8 *vendor = glGetString(GL_VENDOR);
      const U8 *renderer = glGetString(GL_RENDERER);
      const U8 *version = glGetString(GL_VERSION);
      const U8 *glsl_version = glGetString(GL_SHADING_LANGUAGE_VERSION);
      
      ogl_error_logf("%s\n%s\n%s\nShader Errors:\n%s",
                     vendor, renderer, version, glsl_version, log);
    }
    
    glDeleteProgram(program);
    program = 0;
  }
  
	glValidateProgram(program);
  scratch_end(scratch);
  return program;
}


internal GLuint shader_from_name(String8 name, GLenum kind)
{
  String8 kind_name = kind == GL_VERTEX_SHADER ? str8_lit("vert") : str8_lit("frag");
  
  Temp scratch = scratch_begin(0, 0);
  
  String8 shaders_dir_path = str8f(scratch.arena, "%S/data/shaders", get_process_info()->binary_path);
  String8 shader_file_path = str8f(scratch.arena, "%S/%S_%S.glsl", shaders_dir_path, name, kind_name);
  
  String8 shader_glsl = data_from_file_path(scratch.arena, shader_file_path);
  
  GLuint result = ogl_make_shader(shader_glsl, kind);
  return result;
  scratch_end(scratch);
}


internal void
r_ogl_debug_message_callback(GLenum source, GLenum type, GLuint id, GLenum severity, GLsizei length, const GLchar *message, const void *userParam)
{
	Temp scratch = scratch_begin(0, 0);
	fprintf(stderr, "[OpenGL] %.*s\n", (int)length, message);
}

internal void
ogl_error_logf(char *fmt, ...)
{
  Temp scratch = scratch_begin(0, 0);
  va_list args;
  va_start(args, fmt);
  String8 result = push_str8fv(scratch.arena, fmt, args);
  va_end(args);
  fprintf(stderr, "%s", result.str);
  scratch_end(scratch);
}


//~ Helpers

internal R_Handle
r_ogl_handle_from_tex2d(R_OGL_Tex2D *tex)
{
  R_Handle h = {(U64)tex};
  return h;
}

internal R_Handle 
r_ogl_handle_from_mesh3d(R_OGL_Mesh3D *mesh)
{
  R_Handle h = {(U64)mesh};
  return h;
}

internal R_OGL_Tex2D *
r_ogl_tex2d_from_handle(R_Handle h)
{
  R_OGL_Tex2D *t = (R_OGL_Tex2D *)h.u64[0];
  return t;
}

internal R_OGL_Mesh3D * 
r_ogl_mesh3d_from_handle(R_Handle h)
{
  R_OGL_Mesh3D *m = (R_OGL_Mesh3D *)h.u64[0];
  return m;
}

internal R_OGL_FormatInfo
r_ogl_format_info_from_tex2dformat(R_Tex2DFormat fmt)
{
  R_OGL_FormatInfo info = {0};
  switch(fmt)
  {
    default:{}break;
    case R_Tex2DFormat_RGBA8:
    {
      info.internal_format = GL_RGBA;
      info.format = GL_RGBA;
      info.base_type = GL_UNSIGNED_BYTE;
    }break;
    case R_Tex2DFormat_R8:
    {
      info.internal_format = GL_R8;
      info.format = GL_RED;
      info.base_type = GL_UNSIGNED_BYTE;
    }break;
  }
  return info;
}

internal GLuint
r_ogl_instance_buffer_from_size(U64 size)
{
  GLuint buffer = r_ogl_state->scratch_buffer_64kb;
  if (size > KB(64))
  {
    buffer = r_ogl_state->scratch_buffer_64mb;
  }
  
  return buffer;
}

internal B32
r_ogl_scissor(Range2F32 clip, Vec2F32 dim)
{
  S32 x0 = Clamp(0, (S32)FloorF32(clip.x0), (S32)dim.x);
  S32 y0 = Clamp(0, (S32)FloorF32(clip.y0), (S32)dim.y);
  S32 x1 = Clamp(0, (S32)CeilF32(clip.x1), (S32)dim.x);
  S32 y1 = Clamp(0, (S32)CeilF32(clip.y1), (S32)dim.y);
  
  S32 width  = x1 - x0;
  S32 height = y1 - y0;
  
  if (width > 0 && height > 0)
  {
    glScissor(x0, (S32)dim.y - y1, width, height);
  }
  else
  {
    glScissor(0, 0, 0 ,0);
  }
  
  return width > 0 || height > 0;
}

//~ @per_backedn_impl

internal R_Handle
R_Tex2DAlloc(Vec2S32 size, R_Tex2DFormat format, void *data)
{
  R_OGL_Tex2D *tex2d = r_ogl_state->free_tex2d;
  if (tex2d)
  {
    SLLStackPop(r_ogl_state->free_tex2d);
  }
  else
  {
    tex2d = push_struct(r_ogl_state->arena, R_OGL_Tex2D);
  }
  
  R_OGL_FormatInfo gl_fmt_info = r_ogl_format_info_from_tex2dformat(format);
  {
    glGenTextures(1, &tex2d->id);
    glBindTexture(GL_TEXTURE_2D, tex2d->id);
    glTexImage2D(GL_TEXTURE_2D, 0, gl_fmt_info.internal_format, size.x, size.y, 0, gl_fmt_info.format, gl_fmt_info.base_type, data);
    glBindTexture(GL_TEXTURE_2D, 0);
  }
  tex2d->fmt = format;
  tex2d->size = size;
  
  R_Handle result = r_ogl_handle_from_tex2d(tex2d);
  return result;
}

internal void
R_Tex2DRelease(R_Handle texture)
{
  R_OGL_Tex2D *t = r_ogl_tex2d_from_handle(texture);
  if (t != 0)
  {
    glDeleteTextures(1, &t->id);
    SLLStackPush(r_ogl_state->free_tex2d, t);
  }
}

//~ Backend Render 

internal R_Handle
R_Mesh3DAlloc(F32 *vertices, U64 vtx_count, U32 *indices, U64 idx_count)
{
  R_OGL_Mesh3D * mesh3d = r_ogl_state->free_mesh3d;
  if (mesh3d)
  {
    SLLStackPop(r_ogl_state->free_mesh3d);
  }
  else
  {
    mesh3d = push_struct(r_ogl_state->arena, R_OGL_Mesh3D);
  }
  
  R_OGL_SharedBuffer *buffer = &r_ogl_state->shared_buffer_64mb;
  
  
  U64 bytes_to_push = vtx_count * sizeof(F32)*8; // bytes_per_vertex;
  glBindBuffer(GL_ARRAY_BUFFER, buffer->vtx_handle);
  glBufferSubData(GL_ARRAY_BUFFER, buffer->vtx_byte_offset, bytes_to_push, (void *)(vertices));
  buffer->vtx_byte_offset += bytes_to_push;
  
  bytes_to_push = idx_count * sizeof(U32);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, buffer->idx_handle);
  glBufferSubData(GL_ELEMENT_ARRAY_BUFFER, buffer->idx_byte_offset,  bytes_to_push, (void *)(indices));
  buffer->idx_byte_offset += bytes_to_push;
  
  mesh3d->base_vtx = buffer->base_vtx;
  mesh3d->base_idx = buffer->base_idx;
  mesh3d->idx_count = idx_count;
  
  buffer->base_vtx += vtx_count;
  buffer->base_idx += idx_count;
  
  R_Handle result = r_ogl_handle_from_mesh3d(mesh3d);
  return result;
}

internal void 
R_Mesh3DRelease(R_Handle mesh)
{
  // NOTE(Seppo): just for api completion, right now meshes dont really get released,
  // all mesh data share vertex buffer and i just store offsets on cpu,
  // how I'm planning on doing things for now is just on startup is to just upload all data to the gpu
  // and work with a handle that internally keeps the offsets, in the buffer
  // If i want to support hot reloading for the actual mesh data, i'll do something else
  // hot reloading mesh on some entiy should be easy just get another mesh handle,
  // also the asset file will just have a zero handle but on startup it will get compiled and the runtime asset type will have the handle
  
}

//- Buffers TODO 
internal R_Handle
R_BufferAlloc(R_BufferFlags flags, U64 size, void *data)
{
  
  //- unpack flags
  B32 is_packed_buffer = (flags & R_BufferFlag_VertexBuffer) && (flags & R_BufferFlag_IndexBuffer);
  GLenum usage = 0;
  B32 is_instance_buffer = (flags & R_BufferFlag_InstanceBuffer);
  R_OGL_SharedBuffer *shared_buffer = 0;
  
  
  if (flags & R_BufferFlag_HintStatic)  { usage = GL_STATIC_DRAW; }
  if (flags & R_BufferFlag_HintDynamic) { usage = GL_DYNAMIC_DRAW; }
  if (flags & R_BufferFlag_HintStream)  { usage = GL_STREAM_DRAW; }
  
  if (is_packed_buffer)
  {
    shared_buffer = push_struct(r_ogl_state->arena, R_OGL_SharedBuffer);
    glGenBuffers(1, &shared_buffer->vtx_handle);
    glBindBuffer(GL_ARRAY_BUFFER, shared_buffer->vtx_handle);
    glBufferData(GL_ARRAY_BUFFER, size, (void *)(data), GL_STATIC_DRAW);
    
  }
  
  
  R_Handle result = {0};
  result.u64[0] = (U64)shared_buffer;
  return result;
  
}

internal R_Handle 
R_SharedBufferFromSize(U64 size)
{
  R_Handle result = {0};
  R_OGL_SharedBuffer *buffer = 0;
  if (size < MB(64))
  {
    buffer = &r_ogl_state->shared_buffer_64mb;
  }
  else
  {
    NotImplemented;
  }
  result.u64[0] = (U64)buffer;
  return result;
  
}

internal R_PackedMesh
R_SharedBufferPushMesh(R_Handle shared_buffer, F32 *vertices, U64 vtx_count, U32 *indices, U64 idx_count)
{
  R_PackedMesh result = {0};
  U64 vtx_offset = 0;
  U64 idx_offset = 0;
  
  R_OGL_SharedBuffer *buffer = (R_OGL_SharedBuffer *)shared_buffer.u64[0];
  vtx_offset = buffer->vtx_byte_offset;
  idx_offset = buffer->idx_byte_offset;
  
  
  
  U64 bytes_to_push = vtx_count * sizeof(F32)*8; // bytes_per_vertex;
  glBindBuffer(GL_ARRAY_BUFFER, buffer->vtx_handle);
  glBufferSubData(GL_ARRAY_BUFFER, buffer->vtx_byte_offset, bytes_to_push, (void *)(vertices));
  buffer->vtx_byte_offset += bytes_to_push;
  
  bytes_to_push = idx_count * sizeof(U32);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, buffer->idx_handle);
  glBufferSubData(GL_ELEMENT_ARRAY_BUFFER, buffer->idx_byte_offset,  bytes_to_push, (void *)(indices));
  buffer->idx_byte_offset += bytes_to_push;
  
  result.base_vtx = buffer->base_vtx;
  result.base_idx = buffer->base_idx;
  result.idx_count = idx_count;
  
  buffer->base_vtx += vtx_count;
  buffer->base_idx += idx_count;
  
  return result;
}

internal void R_BufferRelease(R_Handle buffer);
//- Frame Markers 
internal void R_BeginFrame(void);
internal void R_EndFrame(void);

internal void R_WindowBeginFrame(OS_Handle window, R_Handle r);
internal void R_WindowEndFrame(OS_Handle window, R_Handle r);

//- Pass Submition 
internal void
R_WindowSubmit(OS_Handle window, R_Handle window_equip, R_PassList *passes)
{
  
  Range2F32 viewport_rect = OS_ClientRectFromWindow(window);
  Vec2F32 viewport_dim = Dim2F32(viewport_rect);
  
  for EachNode(pass_n, R_PassNode, passes->first)
  {
    R_Pass *pass = &pass_n->v;
    
    switch(pass->kind)
    {
      default:{}break;
      
      //~ UI PASS
      
      case R_PassKind_UI:
      {
        R_PassParams_UI *params = pass->params_ui;
        R_RenderGroup2DList *ui_render_groups = &params->rects;
        
        glBindVertexArray(r_ogl_state->all_purpose_vao);
        GLuint shader = r_ogl_state->shaders[R_PassKind_UI];
        glUseProgram(shader);
        {
          for EachNode(group_n, R_RenderGroup2DNode, ui_render_groups->first)
          {
            R_BatchList *batches = &group_n->batches;
            R_RenderGroup2DParams *group_params = &group_n->params;
            
            R_Tex2DFormat texture_fmt = R_Tex2DFormat_RGBA8;
            GLuint texture_id = r_ogl_state->white_texture;
            
            R_OGL_Tex2D *texture = r_ogl_tex2d_from_handle(group_params->texture);
            if (texture)
            {
              texture_id = texture->id;
              texture_fmt = texture->fmt;
            }
            
            
            
            //- Fill buffer  
            GLuint buffer = r_ogl_instance_buffer_from_size(batches->byte_count);
            {
              glBindBuffer(GL_ARRAY_BUFFER, buffer);
              U64 off = 0;
              for EachNode(batch_n, R_BatchNode, batches->first)
              {
                glBufferSubData(GL_ARRAY_BUFFER, off, batch_n->v.byte_count, batch_n->v.v);
                off += batch_n->v.byte_count;
              }
            }
            
            //- Bind input attributes 
            {
              R_OGL_AttributeArray inputs = { r_ogl_ui_input_attributes, ArrayCount(r_ogl_ui_input_attributes) };
              U64 off = 0;
              for EachIndex(idx, inputs.count)
              {
                glEnableVertexAttribArray(inputs.v[idx].index);
                glVertexAttribDivisor(inputs.v[idx].index, 1);
                glVertexAttribPointer(inputs.v[idx].index, inputs.v[idx].count, inputs.v[idx].type, GL_FALSE, sizeof(R_Rect2DInst), (void *)(off));
                off += inputs.v[idx].count*sizeof(inputs.v[idx].type);
              }
            }
            
            // Bind texture
            {
              glActiveTexture(GL_TEXTURE0);
              glBindTexture(GL_TEXTURE_2D, texture_id);
              
              glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
              glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
              
              switch(group_params->texture_sample_kind)
              {
                default:
                case R_Tex2DSampleKind_Nearest:
                {
                  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
                  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
                }break;
                case R_Tex2DSampleKind_Linear:
                {
                  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
                  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
                }break;
              }
              glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, 0);
              glUniform1i(glGetUniformLocation(shader, "u_texture"), 0);
            }
            
            // Fill uniforms
            {
              glUniform2f(glGetUniformLocation(shader, "u_viewport_size_px"), viewport_dim.x, viewport_dim.y);
              glUniform1f(glGetUniformLocation(shader, "u_opacity"), 1.0f - group_params->transparency);
            }
            
            
            
            if (group_params->clip.x0 != 0 ||
                group_params->clip.x1 != 0 ||
                group_params->clip.y0 != 0 ||
                group_params->clip.y1 != 0)
            {
              if (r_ogl_scissor(group_params->clip, viewport_dim))
              {
                glEnable(GL_SCISSOR_TEST);
              }
            }
            
            //- Draw Call 
            glDepthFunc(GL_ALWAYS);
            glDrawArraysInstanced(GL_TRIANGLE_STRIP, 0, 4, batches->byte_count / batches->bytes_per_inst);
            glDepthFunc(GL_LESS);
            glDisable(GL_SCISSOR_TEST);
          }
        }
      }break;
      //~ 3D PASS 
      case  R_PassKind_Geo3D:
      {
        R_PassParams_Geo3D *params = pass->params_geo3d;
        Mat4x4F32 matrix_view = params->matrix_view;
        Mat4x4F32 matrix_projection = params->matrix_projection;
        R_RenderGroup3DList *geo3d_render_groups = &params->meshes;
        
        
        glBindVertexArray(r_ogl_state->all_purpose_vao);
        GLuint shader = r_ogl_state->shaders[R_PassKind_Geo3D];
        glUseProgram(shader);
        {
          for EachNode(group_n, R_RenderGroup3DNode, geo3d_render_groups->first)
          {
            R_BatchList *batches = &group_n->batches;
            R_RenderGroup3DParams *group_params = &group_n->params;
            
            
            
            R_OGL_Mesh3D *mesh = r_ogl_mesh3d_from_handle(group_params->mesh);
            
            
            R_Tex2DFormat texture_fmt = R_Tex2DFormat_RGBA8;
            GLuint texture_id = r_ogl_state->white_texture;
            
            R_OGL_Tex2D *texture = r_ogl_tex2d_from_handle(group_params->albedo_texture);
            if (texture)
            {
              texture_id = texture->id;
              texture_fmt = texture->fmt;
            }
            
            
            
            GLuint buffer = r_ogl_instance_buffer_from_size(batches->byte_count);
            
            //- Fill buffer 
            {
              glBindBuffer(GL_ARRAY_BUFFER, buffer);
              U64 off = 0;
              for EachNode(batch_n, R_BatchNode, batches->first)
              {
                glBufferSubData(GL_ARRAY_BUFFER, off, batch_n->v.byte_count, batch_n->v.v);
                off += batch_n->v.byte_count;
              }
            }
            
            
            //- Bind input attributes 
            {
              R_OGL_AttributeArray inputs = { r_ogl_geo3d_inst_attributes, ArrayCount( r_ogl_geo3d_inst_attributes) };
              U64 off = 0;
              for EachIndex(idx, inputs.count)
              {
                glEnableVertexAttribArray(inputs.v[idx].index);
                glVertexAttribDivisor(inputs.v[idx].index, 1);
                glVertexAttribPointer(inputs.v[idx].index, inputs.v[idx].count, inputs.v[idx].type, GL_FALSE, sizeof(R_Mesh3DInst), (void *)(off));
                off += inputs.v[idx].count*sizeof(inputs.v[idx].type);
              }
            }
            
            //- Bind Texture
            {
              glActiveTexture(GL_TEXTURE0);
              glBindTexture(GL_TEXTURE_2D, texture_id);
              
              glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
              glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
              
              switch(group_params->texture_sample_kind)
              {
                default:
                case R_Tex2DSampleKind_Nearest:
                {
                  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
                  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
                }break;
                case R_Tex2DSampleKind_Linear:
                {
                  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
                  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
                }break;
              }
              glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, 0);
              glUniform1i(glGetUniformLocation(shader, "u_texture"), 0);
            }
            
            //- Fill uniforms 
            {
              glUniformMatrix4fv(glGetUniformLocation(r_ogl_state->shaders[R_PassKind_Geo3D], "u_view"), 1, GL_FALSE, &matrix_view.elements[0][0]);
              glUniformMatrix4fv(glGetUniformLocation(r_ogl_state->shaders[R_PassKind_Geo3D], "u_projection"), 1, GL_FALSE, &matrix_projection.elements[0][0]);
            }
            
            glDrawElementsInstancedBaseVertex(GL_TRIANGLES,
                                              mesh->idx_count,
                                              GL_UNSIGNED_INT,
                                              (void*)(sizeof(U32)*mesh->base_idx),
                                              batches->byte_count / batches->bytes_per_inst,
                                              mesh->base_vtx);
          }
        }
      }break;
    }
  }
}

