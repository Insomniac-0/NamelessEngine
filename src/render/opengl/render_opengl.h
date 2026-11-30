#ifndef RENDER_OPENGL_H
#define RENDER_OPENGL_H


typedef struct R_OGL_Attribute R_OGL_Attribute;
struct R_OGL_Attribute
{
	U64 index;
	String8 name;
	GLenum type;
	U64 count;
};

typedef struct R_OGL_AttributeArray R_OGL_AttributeArray;
struct R_OGL_AttributeArray
{
	R_OGL_Attribute *v;
	U64 count;
};


typedef struct R_OGL_FlushBuffer R_OGL_FlushBuffer;
struct R_OGL_FlushBuffer
{
	R_OGL_FlushBuffer *next;
	GLuint id;
};

typedef struct R_OGL_FormatInfo R_OGL_FormatInfo;
struct R_OGL_FormatInfo
{
  GLint internal_format;
  GLenum format;
  GLenum base_type;
};

typedef struct R_OGL_Tex2D R_OGL_Tex2D;
struct R_OGL_Tex2D
{
  R_OGL_Tex2D *next;
  GLuint id;
  R_Tex2DFormat fmt;
  Vec2S32 size;
};



typedef struct R_OGL_SharedBuffer R_OGL_SharedBuffer;
struct R_OGL_SharedBuffer
{
  GLuint vtx_handle;
  GLuint idx_handle;
  
  U64 vtx_byte_offset;
  U64 idx_byte_offset;
  
  U64 base_vtx;
  U64 base_idx;
  
  U64 vtx_cap;
  U64 idx_cap;
  
  R_PackedMesh *packed_meshes;
};

//~ TODO(Seppo): Maybe in the future its worth looking into L1 cache size of 
// GPU and come up with a good size for a shared vertex buffer


typedef struct R_OGL_State R_OGL_State;
struct R_OGL_State
{
	Arena *arena;
  R_OGL_Tex2D *free_tex2d;
	GLuint all_purpose_vao;
  GLuint shaders[R_PassKind_COUNT];
	GLuint scratch_buffer_64kb;
  
  R_OGL_SharedBuffer shared_buffer_64mb;
  
  
  
  U64 vtx_write_offset;
  U64 idx_write_offset;
  
	GLuint white_texture;
	Arena *buffer_flush_arena;
	R_OGL_FlushBuffer *first_buffer_to_flush;
	R_OGL_FlushBuffer *last_buffer_to_flush;
};


global R_OGL_State *r_ogl_state = 0;


global R_OGL_Attribute r_ogl_ui_input_attributes[] =
{
	{0, str8_lit_comp("i2v_dst_rect"), GL_FLOAT, 4},
	{1, str8_lit_comp("i2v_src_rect"), GL_FLOAT, 4},
  {2, str8_lit_comp("i2v_colors_0"), GL_FLOAT, 4},
  {3, str8_lit_comp("i2v_colors_1"), GL_FLOAT, 4},
  {4, str8_lit_comp("i2v_colors_2"), GL_FLOAT, 4},
  {5, str8_lit_comp("i2v_colors_3"), GL_FLOAT, 4},
  {6, str8_lit_comp("i2v_corner_radii"), GL_FLOAT, 4},
  {7, str8_lit_comp("i2v_style"), GL_FLOAT, 4}
};

global R_OGL_Attribute r_ogl_geo3d_input_attributes[] = 
{
  {0, str8_lit_comp("i2v_position"),   GL_FLOAT, 3},
  {1, str8_lit_comp("i2v_normal"),     GL_FLOAT, 3},
  {2, str8_lit_comp("i2v_texcoord"),   GL_FLOAT, 2},
  {3, str8_lit_comp("i2v_color"),   GL_FLOAT, 3},
};

global R_OGL_Attribute r_ogl_geo3d_inst_attributes[] =
{
  {3, str8_lit_comp("i2v_matrix_transform"), GL_FLOAT, 4},
  {4, str8_lit_comp("i2v_matrix_transform"), GL_FLOAT, 4},
  {5, str8_lit_comp("i2v_matrix_transform"), GL_FLOAT, 4},
  {6, str8_lit_comp("i2v_matrix_transform"), GL_FLOAT, 4},
};

internal void r_ogl_load_functions();
internal void r_ogl_init(CmdLine *cmdline);


//~ Helpers

internal R_Handle r_ogl_handle_from_tex2d(R_OGL_Tex2D *tex);
internal R_OGL_Tex2D * r_ogl_tex2d_from_handle(R_Handle h);
internal R_OGL_FormatInfo r_ogl_format_info_from_tex2dformat(R_Tex2DFormat fmt);
internal GLuint r_ogl_instance_buffer_from_size(U64 size);


internal void ogl_error_logf(char *fmt, ...);

// shader helpers

internal GLuint ogl_make_shader(String8 src, GLenum kind);
internal GLuint ogl_make_program(GLuint *shaders, U32 count);
internal GLuint ogl_shader_from_name(String8 name, GLenum kind);

#define vshader_from_name(name) shader_from_name((name), (GL_VERTEX_SHADER))
#define fshader_from_name(name) shader_from_name((name), (GL_FRAGMENT_SHADER))




#define shader_source_from_file_path(arena, path)		data_from_file_path((arena), (path))

#define glUseProgramScope(...)              DeferLoop(glUseProgram(__VA_ARGS__), glUseProgram(0))
#define glBindBufferScope(target, ...)			DeferLoop(glBindBuffer((target), __VA_ARGS__), glBindBuffer((target), 0))
#define glBindVertexArrayScope(...)         DeferLoop(glBindVertexArray(__VA_ARGS__), glBindVertexArray(0))
#define glBindFramebufferScope(target, ...) DeferLoop(glBindFramebuffer((target), __VA_ARGS__), glBindFramebuffer((target), 0))
#define glBindTextureScope(target, ...)     DeferLoop(glBindTexture((target), __VA_ARGS__), glBindTexture((target), 0))
#define glEnableScope(...)                  DeferLoop(glEnable(__VA_ARGS__), glDisable(__VA_ARGS__))


internal void r_ogl_debug_message_callback(GLenum source, GLenum type, GLuint id, GLenum severity, GLsizei length, const GLchar *message, const void *userParam);


#endif // RENDER_OPENGL_H


// psudeo-code simple 2D draw
/*
internal void draw_rectangle(Range2F32 rect, F32 roundess, Vec3F32 color)
{
  params->instance
  push_instance
  
  push_rectangle(R_RenderGroup group, Rect2DInstance inst)
  
}


*/