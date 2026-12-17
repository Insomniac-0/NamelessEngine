#ifndef DRAW_CORE_H
#define DRAW_CORE_H

typedef struct D_Tex2DSampleKindNode D_Tex2DSampleKindNode;
struct D_Tex2DSampleKindNode
{
  D_Tex2DSampleKindNode *next;
  R_Tex2DSampleKind v;
};

typedef struct D_ClipNode D_ClipNode;
struct D_ClipNode
{
  D_ClipNode *next;
  Range2F32 v;
};

typedef struct D_TransparencyNode D_TransparencyNode;
struct D_TransparencyNode
{
  D_TransparencyNode *next;
  F32 v;
};

typedef struct D_ParamStacks D_ParamStacks;
struct D_ParamStacks
{
  D_Tex2DSampleKindNode *top_sample;
  D_ClipNode *top_clip;
  D_TransparencyNode *top_transparency;
  
  D_Tex2DSampleKindNode *free_sample;
  D_ClipNode *free_clip;
  D_TransparencyNode *free_transparency;
  
  D_Tex2DSampleKindNode fallback_sample;
  D_ClipNode fallback_clip;
  D_TransparencyNode fallback_transparency;
};

typedef struct D_Bucket D_Bucket;
struct D_Bucket
{
  R_PassList passes;
};

typedef struct D_State D_State;
struct D_State
{
  Arena *arena;
  R_Handle white_texture;
};

typedef struct D_BucketSelectNode D_BucketSelectNode;
struct D_BucketSelectNode
{
  D_BucketSelectNode* next;
  D_Bucket *bucket;
  Arena *arena;
};

typedef struct D_ThreadContext D_ThreadContext;
struct D_ThreadContext
{
  Arena *arena;
  Arena *fallback_arena;
  D_Bucket fallback_bucket;
  D_BucketSelectNode fallback_bucket_select;
  D_BucketSelectNode *top_bucket;
  D_BucketSelectNode *free_bucket;
  
  D_ParamStacks param_stacks;
};

typedef struct D_Mesh3DParams D_Mesh3DParams;
struct D_Mesh3DParams
{
  R_Handle mesh;
  QuatF32 qxform;
  Vec3F32 scale;
  union
  {
    // R_TextureSlice
    struct
    {
      R_Handle texture;
      Range2F32 src_rect;
    };
  };
};

typedef struct D_Rect2DParams D_Rect2DParams;
struct D_Rect2DParams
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
    F32 s;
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


typedef struct D_Text2DParams D_Text2DParams;
struct D_Text2DParams
{
  FNT_FontInfo *info;
  Vec4F32 color;
};


global D_State *d_state;
thread_static D_ThreadContext *d_tctx;


//~ Core Functions

//- Buckets Functions 
internal void       D_Init(void);
internal void       D_ThreadInit(void);
internal void       D_BeginFrame(void);
internal void       D_EndFrame(void);
internal D_Bucket * D_BucketMake(Arena *arena);
internal void       D_PushBucket(Arena *arena, D_Bucket *bucket);
internal void       D_PopBucket(void);
internal D_Bucket * D_TopBucket(void);
internal Arena    * D_TopArena(void);
internal void       D_SubmitBucket(OS_Handle win, R_Handle gfx, D_Bucket *bucket);

#define D_BucketScope(arena, bucket) DeferLoop(D_PushBucket((arena), (bucket)), D_PopBucket())


internal R_Pass * D_PassFromBucket(Arena *arena, D_Bucket *bucket, R_PassKind kind);


//- Draw API 

internal R_Rect2DInst      * D_PushRect2D_(Range2F32 rect, D_Rect2DParams *p);
internal Vec2F32             D_PushText2D_(Vec2F32 pos, String8 string, D_Text2DParams *p);
internal R_Mesh3DInst      * D_PushMesh3D_(Vec3F32 pos, D_Mesh3DParams *p);

//- Debug Draw 
internal R_DebugLine3DInst * D_PushDebugLine3D(Vec3F32 p0, Vec3F32 p1, Vec4F32 color0, Vec4F32 color1);
internal void D_PushDebugCube3D(Vec3F32 range, Vec4F32 color);
internal void D_PushDebugSphere3D(Vec3F32 center, F32 radius, Vec4F32 color);

// More to add:
// TileGrids, DebugLine, DebugSphere, DebugCube, Sprite2D, Sprite3D



#define D_PushRect2D(rect, ...)        D_PushRect2D_((rect), &(D_Rect2DParams){.color = {1, 1, 1, 1}, __VA_ARGS__})
#define D_PushText2D(pos, string, ...) D_PushText2D_((pos), (string),  &(D_Text2DParams){.info = default_font_info, .color = {1, 1, 1, 1}, __VA_ARGS__})
#define D_PushMesh3D(mesh, pos, ...) D_PushMesh3D_((pos), &(D_Mesh3DParams){.mesh = (mesh), .qxform = {0, 0, 0, 0}, .scale = {1, 1, 1}, __VA_ARGS__})

//- Stack Helpers TODO 
//internal R_BlendMode        D_PushBlendMode(R_BlendMode mode);

internal R_Tex2DSampleKind  D_PushTex2DSampleKind(R_Tex2DSampleKind kind);
internal Range2F32          D_PushClip(Range2F32 range);
internal F32                D_PushTransparency(F32 v);

//internal void D_PopBlendMode(void);

internal void D_PopTex2DSampleKind(void);
internal void D_PopClip(void);
internal void D_PopTransparency(void);

//internal R_BlendMode        D_TopBlendMode(void);
internal R_Tex2DSampleKind  D_TopTex2DSampleKind(void);
internal Range2F32          D_TopClip(void);
internal F32                D_TopTransparency(void);


#endif //DRAW_CORE_H