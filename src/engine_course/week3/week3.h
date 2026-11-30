#ifndef WEEK_3_H
#define WEEK_3_H

#define W_WIDTH 1280
#define W_HEIGHT 960

#define FOV 45.0f
#define ASPECT W_WIDTH / W_HEIGHT
#define NEAR_Z 0.1f
#define FAR_Z 100.0f


typedef struct DrawContext DrawContext;
struct DrawContext
{
  Arena *arena;
  U64 arena_frame_start;
};

typedef struct AppState AppState;
struct AppState
{
	Arena *arena;
	S32 window_x;
	S32 window_y;
	S32 window_w;
	S32 window_h;
};


typedef struct ResourceManager ResourceManager;
struct ResourceManager
{
  Arena *arena;
};

// asset struct sketching
typedef enum AssetKind
{
	AssetKind_Texture2D,
	AssetKind_Model3D,
	AssetKind_Audio,
  
	AssetKind_COUNT
}
AssetKind;

// asset path_prefix;
// asset file_ext;


struct Asset
{
	AssetKind kind;
	String8 asset_name;
	String8 asset_file_name;
  U64 handle[1];
};

typedef struct DBG_DevCtx DBG_DevCtx;
struct DBG_DevCtx
{
  Arena *file_arena;
  String8 shaders_dir_path;
  String8 textures_dir_path;
  String8 meshdata_dir_path;
};

//~ Globals
global DBG_DevCtx *dbg_dev_ctx = 0;
global AppState *app_state = 0;
global DrawContext *draw_ctx = 0;
global R_RenderGroup2D *ui_group;
global B32 quit = 0;

//- Week3 Scratch 

// NOTE(Seppo): TargetFormat
typedef struct VertexBuffer VertexBuffer;
struct VertexBuffer
{
  F32 *v;
  U64 count;
};

typedef struct IndexBuffer IndexBuffer;
struct IndexBuffer
{
  U32 *v;
  U64 count;
};

typedef struct VertexIndexBufferPair VertexIndexBufferPair;
struct VertexIndexBufferPair
{
  VertexBuffer vertices;
  IndexBuffer indices;
};

internal void dbg_dev_ctx_init();
internal VertexIndexBufferPair vtx_idx_buffer_pair_from_parsed_obj(Arena *arena, OBJ_ParseResult parsed, R_VertexAttribFlags flags);


internal void debug_draw_mesh_from_name(String8 name, Vec3F32 position, Vec3F32 scale);

//- Draw2D 


//- SDL 
internal void PollEvents();
internal void KeyEvent(SDL_Keycode key, SDL_Keymod mod, bool down);
internal void WindowResizeEvent(S32 w, S32 h);

// TODO(seppo): OBJ_ParseResult -> Mesh3D


typedef struct Mesh3D Mesh3D;
struct Mesh3D
{
	VertexBuffer vtx_buffer;
  IndexBuffer idx_buffer;
};



#endif // WEEK_3_H
