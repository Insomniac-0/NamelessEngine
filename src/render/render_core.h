#ifndef RENDER_CORE_H
#define RENDER_CORE_H

//~ Render Core Types
typedef union R_Handle R_Handle;
union R_Handle
{
	U64 u64[1];
	U32 u32[2];
	U16 u16[4];
};

//~ Texture Types
typedef enum R_Tex2DFormat
{
	R_Tex2DFormat_Null,
	R_Tex2DFormat_R8,
	R_Tex2DFormat_RGBA8,
	R_Tex2DFormat_COUNT
}
R_Tex2DFormat;

typedef enum R_Tex2DSampleKind
{
	R_Tex2DSampleKind_Nearest,
	R_Tex2DSampleKind_Linear,
	R_Tex2DSampleKind_COUNT
}
R_Tex2DSampleKind;

typedef struct R_Slice2F32 R_Slice2F32;
struct R_Slice2F32
{
  R_Handle texture;
  Range2F32 range;
};

typedef U32 R_BufferFlags;
enum
{
  R_BufferFlag_HintStatic     = (1 << 0),
  R_BufferFlag_HintDynamic    = (1 << 1),
  R_BufferFlag_HintStream     = (1 << 2),
  
  R_BufferFlag_VertexBuffer   = (1 << 3),
  R_BufferFlag_IndexBuffer    = (1 << 4),
  R_BufferFlag_InstanceBuffer = (1 << 5),
  
  R_BufferFlag_RenderTarget   = (1 << 6),
  R_BufferFlag_GBuffer        = (1 << 7)
};

typedef enum R_ResourceKind
{
  R_ResourceKind_Static,
  R_ResourceKind_Dynamic,
  R_ResourceKind_Stream,
  
  R_ResourceKind_COUNT
}R_ResourceKind;


typedef enum R_BlendMode
{
  R_BlendMode_Normal,
  R_BlendMode_Additive,
  
  R_BlendMode_COUNT
}
R_BlendMode;


//~ Instance Types
typedef struct R_Rect2DInst R_Rect2DInst;
struct R_Rect2DInst
{
	Range2F32 dst_rect;
	Range2F32 src_rect;
  Vec4F32 colors[4];
  F32 corner_radii[4];
  F32 border_thickness;
  F32 softness;
  F32 white_texture_override;
  F32 omit_texture;
};

typedef struct R_Mesh3DInst R_Mesh3DInst;
struct R_Mesh3DInst
{
	Mat4x4F32 matrix_transform;
  Range2F32 src_rect;
};

typedef struct R_DebugLine3DInst R_DebugLine3DInst;
struct R_DebugLine3DInst
{
  Vec4F32 p0;
  Vec4F32 p1;
  Vec4F32 c0;
  Vec4F32 c1;
};


//- 
typedef struct R_PackedMesh R_PackedMesh;
struct R_PackedMesh
{
  U64 base_vtx;
  U64 base_idx;
  U64 idx_count;
};

typedef struct R_Mesh3D R_Mesh3D;
struct R_Mesh3D
{
  R_Handle shared_buffer;
  Range1U64 vtx_range;
  Range1U64 idx_range;
};


//~ Batch Types

typedef struct R_Batch R_Batch;
struct R_Batch
{
	U8 *v;
	U64 byte_count;
	U64 byte_cap;
};

typedef struct R_BatchNode R_BatchNode;
struct R_BatchNode
{
  R_BatchNode *next;
  R_Batch v;
};

typedef struct R_BatchList R_BatchList;
struct R_BatchList
{
  R_BatchNode *first;
  R_BatchNode *last;
  U64 batch_count;
  U64 byte_count;
  U64 bytes_per_inst;
};

//~ RenderGroup Types

//- RenderGroup2D 
typedef struct R_RenderGroup2DParams R_RenderGroup2DParams;
struct R_RenderGroup2DParams
{
  R_Handle texture;
  R_Tex2DSampleKind texture_sample_kind;
  Range2F32 clip;
  F32 transparency;
};

typedef struct R_RenderGroup2DNode R_RenderGroup2DNode;
struct R_RenderGroup2DNode
{
  R_RenderGroup2DNode *next;
  R_BatchList batches;
  R_RenderGroup2DParams params;
};

typedef struct R_RenderGroup2DList R_RenderGroup2DList;
struct R_RenderGroup2DList
{
  R_RenderGroup2DNode *first;
  R_RenderGroup2DNode *last;
  U64 count;
};

//- RenderGroup3D 
typedef struct R_RenderGroup3DParams R_RenderGroup3DParams;
struct R_RenderGroup3DParams
{
  R_Handle mesh;
  R_Handle albedo_texture;
  R_Tex2DSampleKind texture_sample_kind;
  R_BatchList batches;
};

typedef struct R_RenderGroup3DNode R_RenderGroup3DNode;
struct R_RenderGroup3DNode
{
  R_RenderGroup3DNode *next;
  R_BatchList batches;
  R_RenderGroup3DParams params;
};

typedef struct R_RenderGroup3DList R_RenderGroup3DList;
struct R_RenderGroup3DList
{
  R_RenderGroup3DNode *first;
  R_RenderGroup3DNode *last;
  U64 count;
};

//~ Pass Types
//- NOTE(Seppo): TileGrid3D and DebugLine3D could fit into same pass as Geo3D just different shader 
typedef enum R_PassKind
{
  R_PassKind_UI,
  R_PassKind_Geo3D,
  R_PassKind_TileGrid3D,
  R_PassKind_DebugLine3D,
  
  R_PassKind_COUNT
}R_PassKind;

typedef struct R_PassParams_UI R_PassParams_UI;
struct R_PassParams_UI
{
  R_RenderGroup2DList rects;
};

typedef struct R_PassParams_Geo3D R_PassParams_Geo3D;
struct R_PassParams_Geo3D
{
  Range2F32 viewport;
  Mat4x4F32 matrix_view;
  Mat4x4F32 matrix_projection;
  R_RenderGroup3DList meshes;
};

typedef struct R_Pass R_Pass;
struct R_Pass
{
  R_PassKind kind;
  union
  {
    void *params;
    R_PassParams_UI *params_ui;
    R_PassParams_Geo3D *params_geo3d;
  };
};

typedef struct R_PassNode R_PassNode;
struct R_PassNode
{
  R_PassNode *next;
  R_Pass v;
};

typedef struct R_PassList R_PassList;
struct R_PassList
{
  R_PassNode *first;
  R_PassNode *last;
  U64 count;
};


//~ Vertex Types

// 256 bit VertexF256
typedef struct VertexF256 VertexF256;
struct VertexF256
{
  union
  {
    struct
    {
      Vec3F32 position;
      Vec3F32 normal;
      Vec2F32 st;
    };
    F32 v[8];
  };
};

typedef U32 R_VertexAttribFlags;
enum
{
	R_VertexAttribFlag_XYZ			= (1 << 0),
	R_VertexAttribFlag_Normals	= (1 << 1),
	R_VertexAttribFlag_TexCoord = (1 << 2),
	R_VertexAttribFlag_RGB			= (1 << 3),
	R_VertexAttribFlag_RGBA		 = (1 << 4),
	R_VertexAttribFlag_XYZW		 = (1 << 5)
};


typedef U32 R_VertexAttribFormat;
enum
{
	R_VertexAttribFormat_VNT = (R_VertexAttribFlag_XYZ |
															R_VertexAttribFlag_Normals |
															R_VertexAttribFlag_TexCoord)
};

// Omitted Format Wrappers
typedef VertexF256 Vertex;


typedef struct VertexArray VertexArray;
struct VertexArray
{
  Vertex *v;
  U64 count;
};

//~ VertexIndexArrayPair
typedef struct VertexIndexBufferPair VertexIndexBufferPair;
struct VertexIndexBufferPair
{
  VertexArray vertices;
  U32Array indices;
};


//~ Handle Helpers
internal R_Handle R_HandleZero(void);
internal B32 R_HandleMatch(R_Handle a, R_Handle b);
internal B32 R_HandleIsZero(R_Handle handle);

//~ Batch Type Functions
internal R_BatchList R_BatchListMake(U64 instance_size);
internal void * R_BatchListPushInst(Arena *arena, R_BatchList *list, U64 batch_inst_cap);
internal void * R_BatchListPush(Arena *arena, R_BatchList *list, U64 batch_inst_cap, U64 inst_size);


#define R_BatchListPushStruct(a, l, c, T) (T*)R_BatchListPush((a), (l), (c), sizeof(T))
// Pass Type Functions

internal R_Pass * R_PassListPush(Arena *arena, R_PassList *list, R_PassKind kind);


//~ @per_backedn_impl

// NOTE(Seppo): Top-level API will be have R_PascalCase naming convention
// NOTE(Seppo): could also make something that makes it easy to override names with macros / typdefs
// or something like how stb libraries lets you create custom markup for functions  

internal void r_init(CmdLine *cmdline);


//- Window Setup/Teardown 
internal R_Handle R_WindowEquip(OS_Handle window);
internal void R_WindowUnequip(OS_Handle window, R_Handle window_equip);

//- Textures 
internal R_Handle R_Tex2DAlloc(Vec2S32 size, R_Tex2DFormat format, void *data);
internal void R_Tex2DDRelease(R_Handle texture);

//- Buffers 
internal R_Handle R_BufferAlloc(R_BufferFlags flags, U64 size, void *data);
internal R_Handle R_SharedBufferFromSize(U64 size);

internal R_Handle R_Mesh3DAlloc(F32 *vtx_data, U64 vtx_count, U32 *idx_data, U64 idx_count);
internal void R_Mesh3DRelease(R_Handle mesh);

internal R_PackedMesh R_SharedBufferPush(R_Handle shared, U64 vtx_count, F32 *vtx_data, U64 idx_count, U32 *idx_data);

internal void R_BufferRelease(R_Handle buffer);

//- Frame Markers 
internal void R_BeginFrame(void);
internal void R_EndFrame(void);

internal void R_WindowBeginFrame(OS_Handle window, R_Handle r);
internal void R_WindowEndFrame(OS_Handle window, R_Handle r);

//- Pass Submition 
internal void R_WindowSubmit(OS_Handle window, R_Handle window_equip, R_PassList *passes);

#endif // RENDER_CORE_H
