
internal OBJ_TokenLineNode * 
obj_token_line_push(Arena *arena, OBJ_TokenLineList *list, OBJ_TokenLine line)
{
  OBJ_TokenLineNode *node = push_array_no_zero(arena, OBJ_TokenLineNode, 1);
  
  SLLQueuePush(list->first, list->last, node);
  list->count += 1;
  node->line = line;
  
  return node;
}

internal OBJ_MeshInfo * 
obj_mesh_info_from_memory(Arena *arena, String8 memory, B32 normalize_indices)
{
  Temp scratch = scratch_begin(&arena, 1);
  
  
  LEX_TokenizerParams params = {0};
  params.comment_style = LEX_CommentStyle_HashSymbol;
  
  LEX_TokenArray tokens = lex_tokenize_text(scratch.arena, memory, &params);
  
  LEX_Token *token_first = tokens.v;
  LEX_Token *token_opl = token_first + tokens.count;
  LEX_Token *token = token_first;
  
  OBJ_TokenLineList lines = {0};
  
  String8 obj_name = {0};
  
  U64 position_count = 0;
  U64 normal_count = 0;
  U64 texcoord_count = 0;
  U64 total_index_count = 0;
  U64 index_count = 0;
  U64 face_count = 0;
  
  U32 sub = (U32)normalize_indices;
  // Generic Tokens -> OBJ Token Lines
  for (;token < token_opl;)
  {
    String8 token_string = str8_copy(scratch.arena, str8_substr(memory, token->range));
    OBJ_TokenLineKind current_line = OBJ_TokenLineKind_None;
    
    
    //- Look for OBJ identifier 
    if (token->flags & LEX_TokenFlag_Identifier)
    {
      
      if (str8_match(token_string, str8_lit("v"), 0)) 
      {
        current_line = OBJ_TokenLineKind_V;
      }
      else if (str8_match(token_string, str8_lit("vt"), 0))
      {
        current_line = OBJ_TokenLineKind_VT;
      }
      else if (str8_match(token_string, str8_lit("vn"), 0))
      {
        current_line = OBJ_TokenLineKind_VN;
      }
      else if (str8_match(token_string, str8_lit("f"), 0))
      {
        current_line = OBJ_TokenLineKind_F;
      }
      else if (str8_match(token_string, str8_lit("o"), 0))
      {
        current_line = OBJ_TokenLineKind_O;
      }
      else
      {
        goto end_consume;
      }
    }
    
    switch (current_line)
    {
      case OBJ_TokenLineKind_V:
      case OBJ_TokenLineKind_VT:
      case OBJ_TokenLineKind_VN:
      {
        OBJ_TokenLine line = {0};
        line.kind = current_line;
        
        if (current_line == OBJ_TokenLineKind_V)  { position_count += 1; } 
        if (current_line == OBJ_TokenLineKind_VT) { texcoord_count += 1; } 
        if (current_line == OBJ_TokenLineKind_VN) { normal_count   += 1; } 
        
        token += 1;
        
        for (;token < token_opl; token += 1)
        {
          if (token->flags & LEX_TokenFlag_Numeric)
          {
            str8_list_push(scratch.arena, &line.strings, str8_substr(memory, token->range));
          }
          if (token->flags & LEX_TokenFlag_Newline) 
          { 
            obj_token_line_push(scratch.arena, &lines, line);
            goto end_consume;
          }
        }
      }break;
      case OBJ_TokenLineKind_F:
      {
        OBJ_TokenLine line = {0};
        line.kind = current_line;
        
        face_count += 1;
        token += 1;
        
        for (;token < token_opl; token += 1)
        {
          if (token->flags & LEX_TokenFlag_Numeric)
          {
            str8_list_push(scratch.arena, &line.strings, str8_substr(memory, token->range));
            total_index_count += 1;
          }
          if (token->flags & LEX_TokenFlag_Newline)
          {
            obj_token_line_push(scratch.arena, &lines, line);
            goto end_consume;
          }
        }
      }break;
      case OBJ_TokenLineKind_O:
      {
        OBJ_TokenLine line = {0};
        line.kind = current_line;
        
        token += 1;
        
        for (;token < token_opl; token += 1)
        {
          if (token->flags & LEX_TokenFlag_Identifier)
          {
            str8_list_push(scratch.arena, &line.strings, str8_substr(memory, token->range));
            goto end_consume;
          }
          if (token->flags & LEX_TokenFlag_Newline)
          {
            str8_list_push(scratch.arena, &line.strings, str8_lit("NONE"));
            goto end_consume;
          }
        }
      }break;
      default:{}break;
    }
    
    end_consume:;
    token += 1;
  }
  
  index_count = total_index_count / 3;
  
  /*   
    fprintf(stderr, "positions_count: %lu\n", position_count);
    fprintf(stderr, "texcoords_count: %lu\n", texcoord_count);
    fprintf(stderr, "normals_count: %lu\n", normal_count);
    fprintf(stderr, "index_count: %lu\n", index_count);
    fprintf(stderr, "face_count %lu\n", face_count);
    
    fprintf(stderr, "token lines: %lu\n", lines.count);
     */
  
  
  //- Fill in mesh info meta data 
  OBJ_MeshInfo *info = push_array(arena, OBJ_MeshInfo, 1);
  info->name = str8_copy(arena, obj_name);
  info->position_count = position_count;
  info->normal_count = normal_count;
  info->texcoord_count = texcoord_count;
  info->index_count = index_count;
  info->face_count = face_count;
  
  
  //- Allocate and fill data 
  
  info->positions = push_array_no_zero(arena, F32, info->position_count * 3);
  info->normals = push_array_no_zero(arena, F32, info->normal_count * 3);
  info->texcoords = push_array_no_zero(arena, F32, info->texcoord_count * 2);
  info->indices = push_array_no_zero(arena, OBJ_Index, info->index_count);
  info->faces = push_array_no_zero(arena, U32, info->face_count);
  
  U32 *indices = push_array_no_zero(scratch.arena, U32, total_index_count);
  
  U64 p_write_idx = 0;
  U64 n_write_idx = 0;
  U64 t_write_idx = 0;
  U64 f_write_idx = 0;
  U64 i_write_idx = 0;
  
  for EachNode(line_n, OBJ_TokenLineNode, lines.first)
  {
    OBJ_TokenLine line = line_n->line;
    switch(line.kind)
    {
      case OBJ_TokenLineKind_V:
      {
        for EachNode(str_n, String8Node, line.strings.first)
        {
          F32 f = (F32)f64_from_str8(str_n->string);
          info->positions[p_write_idx] = f;
          p_write_idx += 1;
        }
      }break;
      case OBJ_TokenLineKind_VN:
      {
        for EachNode(str_n, String8Node, line.strings.first)
        {
          F32 f = (F32)f64_from_str8(str_n->string);
          
          info->normals[n_write_idx] = f;
          n_write_idx += 1;
        }
      }break;
      case OBJ_TokenLineKind_VT:
      {
        for EachNode(str_n, String8Node, line.strings.first)
        {
          F32 f = (F32)f64_from_str8(str_n->string);
          
          info->texcoords[t_write_idx] = f;
          t_write_idx += 1;
        }
      }break;
      case OBJ_TokenLineKind_F :
      {
        info->faces[f_write_idx] = line.strings.node_count / 3;
        f_write_idx += 1;
        for EachNode(str_n, String8Node, line.strings.first)
        {
          U32 u = u32_from_str8(str_n->string, 10);
          indices[i_write_idx] = u - sub;
          i_write_idx += 1;
        }
      }break;
      default:{}break;
    }
  }
  
  MemoryCopy(info->indices, indices, total_index_count * sizeof(U32));
  
  scratch_end(scratch);
  return info;
}