
//~ Handle Helpers
internal R_Handle
R_HandleZero(void)
{
  R_Handle result = {0};
  return result;
}

internal B32
R_HandleMatch(R_Handle a, R_Handle b)
{
  return a.u64[0] == b.u64[0];
}

internal B32
R_HandleIsZero(R_Handle handle)
{
  return R_HandleMatch(handle, R_HandleZero());
}




//~ Batch Type Functions

internal R_BatchList
r_batch_list_make(U64 instance_size)
{
  R_BatchList result = {0};
  result.bytes_per_inst = instance_size;
  return result;
}

internal void * 
r_batch_list_push_inst(Arena *arena, R_BatchList *list, U64 batch_inst_cap)
{
  void *inst = 0;
  {
    R_BatchNode *n = list->last;
    if (n == 0 || n->v.byte_count+list->bytes_per_inst > n->v.byte_cap)
    {
      n = push_struct(arena, R_BatchNode);
      n->v.byte_cap = batch_inst_cap*list->bytes_per_inst;
      n->v.v = push_array_no_zero(arena, U8, n->v.byte_cap);
      SLLQueuePush(list->first, list->last, n);
      list->batch_count += 1;
    }
    inst = n->v.v + n->v.byte_count;
    n->v.byte_count += list->bytes_per_inst;
    list->byte_count += list->bytes_per_inst;
  } 
  return inst;
}
internal void * 
R_BatchListPush(Arena *arena, R_BatchList *list, U64 batch_inst_cap, U64 inst_size)
{
  if (list->bytes_per_inst == 0 || 
      list->bytes_per_inst != inst_size)
  {
    list->bytes_per_inst = inst_size;
  }
  return r_batch_list_push_inst(arena, list, batch_inst_cap);
}

internal R_Pass * 
R_PassListPush(Arena *arena, R_PassList *list, R_PassKind kind)
{
  R_PassNode *node = push_array(arena, R_PassNode, 1);
  SLLQueuePush(list->first, list->last, node);
  list->count += 1;
  R_Pass *pass = &node->v;
  pass->kind = kind;
  switch(kind)
  {
    default:{}break;
    case R_PassKind_UI:    { pass->params_ui    = push_array(arena, R_PassParams_UI, 1);    } break;
    case R_PassKind_Geo3D: { pass->params_geo3d = push_array(arena, R_PassParams_Geo3D, 1); } break;
  }
  return pass;
}

