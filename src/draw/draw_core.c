//~ Core Functions

//- Buckets Functions 
internal void 
D_Init(void)
{
  if (d_state == 0)
  {
    Arena *arena = arena_alloc();
    d_state = push_struct(arena, D_State);
    d_state->arena = arena;
    U32 white_data = 0xffffffff;
    Vec2S32 size = { 1, 1 };
    d_state->white_texture = R_Tex2DAlloc(size, R_Tex2DFormat_RGBA8, &white_data);
    D_ThreadInit();
  }
}

internal void
D_ThreadInit(void)
{
  if (d_tctx == 0)
  {
    Arena *arena = arena_alloc();
    d_tctx = push_struct(arena, D_ThreadContext);
    d_tctx->arena = arena;
    d_tctx->fallback_arena = arena_alloc();
    d_tctx->fallback_bucket_select.arena = d_tctx->fallback_arena;
    d_tctx->fallback_bucket_select.bucket = &d_tctx->fallback_bucket;
    d_tctx->top_bucket = &d_tctx->fallback_bucket_select;
    
    d_tctx->param_stacks.fallback_sample.v = R_Tex2DSampleKind_Nearest;
    d_tctx->param_stacks.fallback_clip.v = R2F32P(0, 0, 0 ,0);
    d_tctx->param_stacks.fallback_transparency.v = 0.0f;
    
    d_tctx->param_stacks.top_sample = &d_tctx->param_stacks.fallback_sample;
    d_tctx->param_stacks.top_clip = &d_tctx->param_stacks.fallback_clip;
    d_tctx->param_stacks.top_transparency = &d_tctx->param_stacks.fallback_transparency;
    
  }
}


// Could use as hooks
internal void       
D_BeginFrame(void)
{
}
internal void       
D_EndFrame(void)
{
}


internal D_Bucket * 
D_BucketMake(Arena *arena)
{
  D_Bucket *bucket = push_struct(arena, D_Bucket);
  return bucket;
}

internal void
D_PushBucket(Arena *arena, D_Bucket *bucket)
{
  D_BucketSelectNode *node = d_tctx->free_bucket;
  if (node != 0)
  {
    SLLStackPop(d_tctx->free_bucket);
  }
  else
  {
    node = push_struct(d_tctx->arena, D_BucketSelectNode);
  }
  node->arena = arena;
  node->bucket = bucket;
  SLLStackPush(d_tctx->top_bucket, node);
}

internal void       
D_PopBucket(void)
{
  D_BucketSelectNode *node = d_tctx->top_bucket;
  if (node != &d_tctx->fallback_bucket_select)
  {
    SLLStackPop(d_tctx->top_bucket);
    SLLStackPush(d_tctx->free_bucket, node);
  }
  if (d_tctx->top_bucket == &d_tctx->fallback_bucket_select)
  {
    arena_clear(d_tctx->fallback_arena);
    MemoryZeroStruct(&d_tctx->fallback_bucket);
  }
}

internal D_Bucket * 
D_TopBucket(void)
{
  return d_tctx->top_bucket->bucket;
}

internal Arena *   
D_TopArena(void)
{
  return d_tctx->top_bucket->arena;
}
internal void       
D_SubmitBucket(OS_Handle win, R_Handle gfx, D_Bucket *bucket)
{
  R_WindowSubmit(win, gfx, &bucket->passes);
}


internal R_Pass * 
D_PassFromBucket(Arena *arena, D_Bucket *bucket, R_PassKind kind)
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



//- Draw API 

internal R_Rect2DInst * 
D_PushRect2D_(Range2F32 rect, D_Rect2DParams *p)
{
  Arena *arena = D_TopArena();
  D_Bucket *bucket = D_TopBucket();
  R_Pass *pass = D_PassFromBucket(arena, bucket, R_PassKind_UI);
  R_PassParams_UI *pass_params = pass->params_ui;
  R_RenderGroup2DNode *render_group = pass_params->rects.last;
  R_Handle texture = R_HandleMatch(p->texture, R_HandleZero()) ? d_state->white_texture : p->texture;
  
  
  if (render_group == 0 || 
      (!R_HandleMatch(render_group->params.texture,  texture) &&
       !R_HandleMatch(texture, d_state->white_texture)))
  {
    render_group = push_struct(arena, R_RenderGroup2DNode);
    SLLQueuePush(pass_params->rects.first, pass_params->rects.last, render_group);
    pass_params->rects.count += 1;
    render_group->params.texture = texture;
    render_group->params.texture_sample_kind = D_TopTex2DSampleKind();
    render_group->params.clip = D_TopClip();
    render_group->params.transparency = D_TopTransparency();
    render_group->batches = R_BatchListMake(sizeof(R_Rect2DInst));
  }
  R_Rect2DInst *inst = R_BatchListPushInst(arena, &render_group->batches, 256);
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
D_PushText2D_(Vec2F32 pos, String8 string, D_Text2DParams *p)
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
    D_PushRect2D(dst, .color = p->color, .texture = p->info->atlas, .src_rect = src);
  }
  return trail;
}

internal R_Mesh3DInst * 
D_PushMesh3D_(Vec3F32 pos, D_Mesh3DParams *p)
{
  
  Arena *arena = D_TopArena();
  D_Bucket *bucket = D_TopBucket();
  R_Pass *pass = D_PassFromBucket(arena, bucket, R_PassKind_Geo3D);
  R_PassParams_Geo3D *pass_params = pass->params_geo3d;
  R_RenderGroup3DNode *render_group = pass_params->meshes.last;
  R_Handle mesh = R_HandleIsZero(p->mesh) ? R_HandleZero() : p->mesh; // TODO(Seppo): make fallback mesh
  R_Handle texture = R_HandleIsZero(p->texture) ? d_state->white_texture : p->texture;
  
  if (render_group == 0 ||
      !R_HandleMatch(texture, p->texture) ||
      !R_HandleMatch(render_group->params.mesh, mesh))
  {
    render_group = push_struct(arena, R_RenderGroup3DNode);
    SLLQueuePush(pass_params->meshes.first, pass_params->meshes.last, render_group);
    pass_params->meshes.count += 1;
    render_group->params.mesh = mesh;
    render_group->params.albedo_texture = texture;
    render_group->params.texture_sample_kind = D_TopTex2DSampleKind();
    
    render_group->batches = R_BatchListMake(sizeof(R_Mesh3DInst));
  }
  R_Mesh3DInst *inst = R_BatchListPushInst(arena, &render_group->batches, 256);
  
  Mat4x4F32 trs = {0};
  
  Mat4x4F32 t = MakeTranslate4x4F32(pos);
  //Mat4x4F32 r = Mat4x4FromQuatF32(p->qxform);
  Mat4x4F32 r = MakeRotate4x4F32(V3F32(0, 1, 0), 0);
  Mat4x4F32 s = MakeScale4x4F32(p->scale);
  
  trs = Mul4x4F32(t, r);
  trs = Mul4x4F32(trs, s);
  
  inst->matrix_transform = trs;
  inst->src_rect = p->src_rect;
  
  return inst;
}


//- Stack Helpers TODO 


internal R_Tex2DSampleKind
D_PushTex2DSampleKind(R_Tex2DSampleKind kind)
{
  D_Tex2DSampleKindNode *node = d_tctx->param_stacks.free_sample;
  
  if (node != 0)
  {
    SLLStackPop(d_tctx->param_stacks.free_sample);
  }
  else
  {
    node = push_struct(d_tctx->arena, D_Tex2DSampleKindNode);
  }
  node->v = kind;
  SLLStackPush(d_tctx->param_stacks.top_sample, node);
  return kind;
}

internal Range2F32
D_PushClip(Range2F32 clip)
{
  D_ClipNode *node = d_tctx->param_stacks.free_clip;
  if (node != 0)
  {
    SLLStackPop(d_tctx->param_stacks.free_clip);
  }
  else
  {
    node = push_struct(d_tctx->arena, D_ClipNode);
  }
  node->v = clip;
  SLLStackPush(d_tctx->param_stacks.top_clip, node);
  return clip;
}

internal F32
D_PushTransparency(F32 v)
{
  D_TransparencyNode *node = d_tctx->param_stacks.free_transparency;
  if (node != 0)
  {
    SLLStackPop(d_tctx->param_stacks.free_transparency);
  }
  else
  {
    node = push_struct(d_tctx->arena, D_TransparencyNode);
  }
  node->v = v;
  SLLStackPush(d_tctx->param_stacks.top_transparency, node);
  return v;
}



internal void 
D_PopTex2DSampleKind(void)
{
  D_Tex2DSampleKindNode *node = d_tctx->param_stacks.top_sample;
  if (node != &d_tctx->param_stacks.fallback_sample)
  {
    SLLStackPop(d_tctx->param_stacks.top_sample);
    SLLStackPush(d_tctx->param_stacks.free_sample, node);
  }
}

internal void
D_PopClip(void)
{
  D_ClipNode *node = d_tctx->param_stacks.top_clip;
  if (node != &d_tctx->param_stacks.fallback_clip)
  {
    SLLStackPop(d_tctx->param_stacks.top_clip);
    SLLStackPush(d_tctx->param_stacks.free_clip, node);
  }
}

internal void
D_PopTransparency(void)
{
  D_TransparencyNode *node = d_tctx->param_stacks.top_transparency;
  if (node != &d_tctx->param_stacks.fallback_transparency)
  {
    SLLStackPop(d_tctx->param_stacks.top_transparency);
    SLLStackPush(d_tctx->param_stacks.free_transparency, node);
  }
}

internal R_Tex2DSampleKind
D_TopTex2DSampleKind(void)
{
  return d_tctx->param_stacks.top_sample->v;
}

internal Range2F32
D_TopClip(void)
{
  return d_tctx->param_stacks.top_clip->v;
}

internal F32
D_TopTransparency(void)
{
  return d_tctx->param_stacks.top_transparency->v;
}
