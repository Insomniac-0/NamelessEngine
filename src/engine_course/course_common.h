#ifndef COURSE_COMMON_H
#define COURSE_COMMON_H


//~ Resource/Asset Types
// TODO(Seppo): AssetBucket LOL, Just big blob of assets that can be used in a isolated env


typedef U64 AssetID;


// NOTE(Seppo): could make 0 index be fallback / default 0
enum
{
  AID_Cube_OBJ,
  AID_Suzanne_OBJ,
  AID_RetroKeyboard_OBJ,
  AID_RetroGameBoy_OBJ,
  AID_RetroMonitor_OBJ,
  
  AID_COUNT
};

// NOTE(Seppo): Could also do something like this for now.
/*
enum
{
  ASS_MeshID_Cube,
  ASS_MeshID_Suzanne,
  ASS_MeshID_RetroKeyboard,
  ASS_MeshID_RetroGameBoy,
  
};
enum
{
  ASS_TextureID_Cube,
  ASS_TextureID_Suzanne,
  ASS_TextureID_RetroKeyboard,
  ASS_TextureID_RetroGameBoy,
};
*/


typedef U64 AssetTag;
typedef enum AssetTags
{
  AssetTag_Texture2D    = (1 << 0),
  AssetTag_Mesh         = (1 << 1),
  AssetTag_Font         = (1 << 2),
  AssetTag_Shader       = (1 << 3),
  
  AssetTag_Atlas        = (1 << 4),
  AssetTag_DEBUG        = (1 << 5),
  AssetTag_Sprite3D     = (1 << 6),
  AssetTag_HotReload    = (1 << 7),
  
  AssetTag_COUNT
}
AssetTags;

typedef struct AssetLoadFile AssetLoadFile;
struct AssetLoadFile
{
  AssetID id;
  AssetTag tag;
  String8 default_name;
  String8 local_path;
};

typedef struct AssetLoadFileArray AssetLoadFileArray;
struct AssetLoadFileArray
{
  AssetLoadFile *v;
  U64 count;
};

typedef struct MeshData MeshData;
struct MeshData
{
  R_Handle vertex_buffer;
  R_Handle index_buffer;
  R_VertexAttribFlags flags; 
  U64 id;
  
  union
  {
    struct 
      
    {
      F32 *vertex_data;
      U64 vertex_count;
      F32 *index_data;
      U64 index_count;
    };
    VertexIndexBufferPair vtx_idx_pair;
  };
  
  
  U32 base_vtx;
  U32 base_idx;
  U64 idx_count;
};



typedef struct Asset Asset;
struct Asset
{
  AssetID id;
  AssetTag tags;
  String8 name;
  union
  {
    // NOTE(Seppo): the idea is to have a common format for all assets, "FAT STRUCT" 
    // might have to find a better way to hold the data and not use ptrs instead just embed the data
    // in the struct, this should make it easier to serialize.
    // that can also maybe be a packed asset type,
    // and also have a hot_reloadable asset type that is more for development
    // for now just keep a global asset load list and just put stuff there when i need it.
    
    void *raw_data;
    MeshData mesh_data;
  };
  union
  {
    R_Handle r_handle;
  };
};


typedef struct AssetFile AssetFile;
struct AssetFile
{
  Asset loaded_asset;
  String8 original_name;
  String8 name_override;
  U64 hash;
  FileInfo info;
};


typedef struct AssetNode AssetNode;
struct AssetNode
{
  AssetNode *next;
  Asset asset;
};



typedef struct AssetSlot AssetSlot;
struct AssetSlot
{
  AssetNode *first;
  AssetNode *last;
  U64 count;
};

typedef struct AssetTable AssetTable;
struct AssetTable
{
  U64 slots_count;
  AssetSlot *slots;
};



typedef struct AssetRegistry AssetRegistry;
struct AssetRegistry
{
  Arena *arena;
  Asset loaded_assets[AID_COUNT];
  AssetTable asset_table[AssetTag_COUNT];
  
  AssetNode *free_asset;
};

typedef struct AssetState AssetState;
struct AssetState
{
  Arena *arena;
  String8 shaders_path;
  String8 textures_path;
  String8 fonts_path;
  String8 meshes_path;
};


//~ AppInfo
typedef struct AppInfo AppInfo;
struct AppInfo
{
  Vec2F32 last_client_rect_dim;
  
  F64 last_frame_time;
  F64 dt;
};


//~ Game Types

typedef enum PlayerSlot
{
  PlayerSlot_0,
  PlayerSlot_1,
  
  PlayerSlot_COUNT
}
PlayerSlot;

typedef U64 EntityID;

typedef struct Entity Entity;
struct Entity
{
  EntityID id;
  Vec3F32 position;
  Vec3F32 scale;
  
  //- Render data 
  AssetID mesh;
  R_Handle texture;
  
};

typedef struct EntityNode EntityNode;
struct EntityNode
{
  EntityNode *next;
};

typedef struct EntityList EntityList;
struct EntityList
{
  EntityNode *first;
  EntityNode *last;
};

typedef struct Tick Tick;
struct Tick
{
  U64 timestamp_us;
  U64 duration_us;
  
  Vec3F32 camera_eye[PlayerSlot_COUNT];
  Vec3F32 camera_target[PlayerSlot_COUNT];
  
  EntityNode *first;
  EntityNode *last;
  U64 entity_count;
};



typedef struct G_State G_State;
struct G_State
{
  Vec2F32 last_mousepos;
  Vec2F32 current_mousepos;
  
  Vec2F32 last_mb_click_pos;
  Vec2F32 current_mb_click_pos;
  B32 mbutton_down[10];
  
  
  Vec2F32 last_viewport_dim;
  
  F32 scroll_delta;
  
  B32 dir_pressed[Dir3_COUNT];
};


typedef struct Camera Camera;
struct Camera
{
  EntityID id;
  
  F32 yaw;
  F32 pitch;
  F32 roll;
};

//- Scene Descriptor 

// Entity
// Terrain
// Skybox / Sun / Fog etc.

typedef enum SceneEntryKind
{
  SceneEntryKind_Entity,
  SceneEntryKind_WorldGeometry,
  SceneEntryKind_Environment,
  
  SceneEntryKind_COUNT
}
SceneEntryKind;

typedef struct SceneEntry SceneEntry;
struct SceneEntry
{
  SceneEntryKind kind;
  union
  {
    Entity entity;
  };
};

typedef struct Scene Scene;
struct Scene
{
  
};


//~ Glyph & Font types


typedef struct GlyphCoord GlyphCoord;
struct GlyphCoord
{
  Range2F32 range;
};

typedef struct FontInfo FontInfo;
struct FontInfo
{
  R_Handle atlas;
  Vec2S32 atlas_size;
  Vec2S32 glyph_size;
  GlyphCoord *glyph_table;
  U8 first_cp;
  U8 last_cp;
};



//~ Draw Types

typedef struct DrawBucket DrawBucket;
struct DrawBucket
{
  R_PassList passes;
};

typedef struct DrawBucketNode DrawBucketNode;
struct DrawBucketNode
{
  DrawBucketNode *next;
  DrawBucket *bucket;
  Arena *arena;
};

typedef struct DrawContext DrawContext;
struct DrawContext
{
  Arena *arena;
  DrawBucketNode *top_bucket;
  DrawBucketNode *free_bucket;
};

typedef struct DrawState DrawState;
struct DrawState
{
  Arena *arena;
  R_Handle white_texture;
};

typedef struct RectParams RectParams;
struct RectParams
{
  Vec4F32 color;
  union
  {
    F32 corner_radius;
    F32 corner;
    F32 radius;
    F32 r;
  };
  union
  {
    F32 border_thickness;
    F32 border;
    F32 thickness;
    F32 b;
  };
  union
  {
    F32 softness;
    F32 soft;
  };
  union
  {
    struct
    {
      R_Handle texture;
      Range2F32 src_rect;
    };
  };
};

typedef struct Text2DParams Text2DParams;
struct Text2DParams
{
  FontInfo *info;
  Vec4F32 color;
};

typedef struct SampleKindNode SampleKindNode;
struct SampleKindNode
{
  SampleKindNode *next;
  R_Tex2DSampleKind kind;
};




typedef enum DEBUG_TEXT_SLOT
{
  DEBUG_TEXT_SLOT_0,
  DEBUG_TEXT_SLOT_1,
  DEBUG_TEXT_SLOT_2,
  DEBUG_TEXT_SLOT_3,
  DEBUG_TEXT_SLOT_4,
  DEBUG_TEXT_SLOT_MAX = DEBUG_TEXT_SLOT_4
}
DEBUG_TEXT_SLOT;


//~ @globals

global B32 quit = 0;

global DrawState *draw_state = 0;
global DrawContext *draw_ctx = 0;

global AssetState *asset_state = 0;
global AssetRegistry *asset_registry = 0;

global FontInfo *default_font_info = 0;

global G_State g_state = {0};

// NOTE(Seppo): Could later make it so I save the first file name as and use that as my hash_string later.



//~ DevTools 
global AssetLoadFile asset_load_files[AID_COUNT] = 
{
  { AID_Cube_OBJ, AssetTag_Mesh, str8_lit_comp("Cube"), str8_lit_comp("Cube.obj") },
  { AID_Suzanne_OBJ, AssetTag_Mesh, str8_lit_comp("Suzanne"), str8_lit_comp("Suzanne.obj") },
  { AID_RetroKeyboard_OBJ,  AssetTag_Mesh, str8_lit_comp("RetroKeyboard"), str8_lit_comp("RetroKeyboard.obj") },
  { AID_RetroGameBoy_OBJ,  AssetTag_Mesh, str8_lit_comp("RetroGameBoy"), str8_lit_comp("RetroGameBoy.obj") },
  { AID_RetroMonitor_OBJ,  AssetTag_Mesh, str8_lit_comp("RetroMonitor"), str8_lit_comp("RetroMonitor.obj") },
  
};



global R_PackedMesh mesh_cache[AID_COUNT] = {0};

global Vec2F32 debug_text_slots[5] =
{
  {5, 5},
  {5, 25},
  {5, 45},
  {5, 65},
  {5, 85},
};





//~ @Mesh3DTypes

//- NOTE(Seppo):  Maybe create a list of all assets that will be appart of the app / scene / group 
// During initialization load all those files from disk if they are not cached as internal format in the 
// "thing_db" - good name from instructo bots, or maybe just entity_db

// thing/entity db could be stuff that has already been imported to the project.
// so for example all meshes with same vertex layout could be grouped together,
// and share one large vbo/ebo, you then "compile" the list
// and fist make them all sequential with offsets into the buffer,
// so when you call rendermesh for example the handle you have is the packed
// mesh and just draw that mesh instanced.
// and you could even do the lookup with string hases first
// but then when you get the hash you have the ability to get 
// quick lookup into slots
// where those packed meshes are
// and you just use string to make the actuall drawcall if you would like to
// the thing will just hash and get slot idx, and collisions could jus be handled with linked lists
// but preferably you save the hash so you can just use that one instead
// so many different entities can share the same mesh and just say the entities
// pushes their mesh to render to the correct bucket
// and that can maybe even be used to discard batches depending on their space in the world 
// giving you some sort of frustum culling, how you actually use it is up to you.
// maybe entities store their handle to buckets that are sorted/divided up by their spatial partition
// for phyics queries

// 

// Anything that share the same layout would be the same kind
// or maybe even allow grouping of slightly different layouts if it can be
// channel mapped to fit
// essentially all meshes with the same kind can be used to make one draw call with instance data for all of them

typedef enum R_MeshKind
{
  R_MeshKind_Model,
  R_MeshKind_Terrain,
  R_MeshKind_GridLines,
  R_MeshKind_Debug,
  
  R_MeshKind_COUNT
}
R_MeshKind;


//- Building the Mesh3DBundle 
// 1. Gather a large collecion of VertexIndexBufferPairs.
// 2. push them to the MeshBundle keep track of a offset, when a new mesh is 
// added the with the current offset, the offset bumps forward with the count of vertices
// the next time a pair is pushed you add the offset to all indices and just push them again and repeat
// this should make the element buffer already have the global indices to the vertex buffer
// 3. Push instance data uniforms etc etc..


// So far all i have been working with is R_MeshKind_Model

// Packed Should maybe even not need reference
// to the bundle because the bundle itself holds all the packed meshes

// actually it might only need 2 fields

// with current buffer format
// in 64kb there can be 2000 unique vertices since there is
// 8 F32 in one vertex Vec3F32 + Vec3F32 + Vec2F32 so 8*sizeof(F32) = 32
// 64000/32 = 2000

// 

// and the bucket/bundle/group should hold the packed meshes as a group
// parameter similar to how the group paramters for 2D is just a batchlist of rects
// funny Immediate Geometry? ImGeo3D, you call just like with DrawRect2D
// and where a texture would go for 2D a PackedMesh go, passparams for 3D
// could just be a large list of different BatchGroups3D / RenderGroup3D

// with some small considerations
// push as much common stuff as possible to a stack
// so when you pop it later those parmeters will not be in use when they are not calling for it
// the list can get a bit unorderd but concat all lists that are out of order
// and finally submit the batches that should be rendered to the actuall rendering routine
// R_WindowSubmit(R_Handle gfx, R_PassList *list)

// [ PackedMeshBuffer | PackedIndexBuffer ]
// [ index_count, idx_offset

//~ Common Init
internal void course_common_init(CmdLine  *cmdline);


//~ Draw 3D

internal void debug_draw_mesh_from_name(String8 name, Vec3F32 position, Vec3F32 scale);



// Draw Ops
internal void DrawInit(void);



internal DrawBucket * BucketMake(Arena *arena);
internal void PushBucket(Arena *arena, DrawBucket *bucket);
internal void PopBucket(void);
internal DrawBucket * ActiveBucket(void);
internal Arena * ActiveArena(void);

internal void SubmitBucket(OS_Handle win, R_Handle gfx, DrawBucket *bucket);
internal R_Pass * PassFromBucket(Arena *arena, DrawBucket *bucket, R_PassKind kind);


//- Draw Calls 
internal R_Rect2DInst * DrawRect2D_(Range2F32 rect, RectParams *p);
#define DrawRect2D(rect, ...) DrawRect2D_((rect), &(RectParams){.color = {1, 1, 1, 1}, __VA_ARGS__})

internal Vec2F32 DrawText2D_(Vec2F32 pos, String8 string, Text2DParams *p);
#define DrawText2D(pos, string, ...) DrawText2D_((pos), (string), &(Text2DParams){.info = default_font_info, .color = {1, 1, 1, 1}, __VA_ARGS__});




//~ Asset helpers
internal void asset_init(void);
internal void asset_registry_init(void);

internal String8 data_from_resource_filename(String8 file_name, AssetTag tag);
internal String8 path_from_resource_filename(Arena *arena, String8 file_name, AssetTag tags);

internal AssetID asset_id_from_name(String8 name);
internal Asset asset_from_asset_id(AssetID id);
internal MeshData asset_mesh_from_id(AssetID id);





internal void resources_load_mesh_asset(String8 file_name);


internal void font_init(FontInfo *default_info);


//~ Debug helpers

internal void debug_toggle_wireframe(void);
internal void debug_draw_text_slot(String8 string, S32 slot);
internal void debug_draw_text_slot_colored(String8 string, S32 slot, Vec4F32 color);


//~ Glyph functions

internal FontInfo * font_info_make(Arena* arena,R_Handle atlas, Vec2S32 size, Vec2S32 glyph_size, U8 first_cp, U8 last_cp);
internal Range2F32 r2f32_from_cp(FontInfo *info, U8 cp);



//~ Mesh3D
internal VertexIndexBufferPair vtx_idx_buffer_pair_from_obj_mesh_info(Arena *arena, OBJ_MeshInfo *info);

#endif //COURSE_COMMON_H
