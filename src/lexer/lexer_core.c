
internal void 
lex_token_chunk_list_push(Arena *arena, LEX_TokenChunkList *list, U64 cap, LEX_Token token)
{
  LEX_TokenChunkNode *node = list->last;
  if (node == 0 || node->count >= node->cap)
  {
    node = push_struct(arena, LEX_TokenChunkNode);
    node->cap = cap;
    node->v = push_array_no_zero(arena, LEX_Token, cap);
    SLLQueuePush(list->first, list->last, node);
    list->chunk_count += 1;
  }
  MemoryCopyStruct(&node->v[node->count], &token);
  node->count += 1;
  list->total_token_count += 1;
}

internal LEX_TokenArray 
lex_token_array_from_chunk_list(Arena *arena, LEX_TokenChunkList *chunks)
{
  LEX_TokenArray result = {0};
  result.count = chunks->total_token_count;
  result.v = push_array_no_zero(arena, LEX_Token, result.count);
  U64 write_idx = 0;
  for (LEX_TokenChunkNode *n = chunks->first; n != 0; n = n->next)
  {
    MemoryCopy(result.v+write_idx, n->v, sizeof(LEX_Token)*n->count);
    write_idx += n->count;
  }
  return result;
}
internal LEX_TokenArray
lex_tokenize_text(Arena *arena, String8 text, LEX_TokenizerParams *params)
{
  Temp scratch = scratch_begin(&arena, 1);
  
  LEX_TokenChunkList tokens = {0};
  U8 *byte_first = text.str;
  U8 *byte_opl = byte_first + text.size;
  U8 *byte = byte_first;
  
  for (; byte < byte_opl;)
  {
    LEX_TokenFlags token_flags = 0;
    U8 *token_start = 0;
    U8 *token_opl = 0;
    
    //- Whitespace 
    if (token_flags == 0 && (*byte == ' ' || *byte == '\t' || *byte == '\v' || *byte == '\r'))
    {
      token_flags = LEX_TokenFlag_Whitespace;
      token_start = byte;
      token_opl = byte;
      byte += 1;
      for (;byte <= byte_opl; byte += 1)
      {
        token_opl += 1;
        if (byte == byte_opl || (*byte != ' ' || *byte != '\t' || *byte != '\v' || *byte != '\r'))
        {
          break;
        }
      }
    }
    
    //- Newline 
    if (token_flags == 0 && *byte == '\n')
    {
      token_flags = LEX_TokenFlag_Newline;
      token_start = byte;
      token_opl = byte+1;
      byte += 1;
    }
    
    
    //- Comments 
    
    if (token_flags == 0 && params != 0 && params->comment_style != 0)
    {
      switch(params->comment_style)
      {
        case LEX_CommentStyle_HashSymbol:
        {
          if (*byte == '#')
          {
            token_flags = LEX_TokenFlag_Comment;
            token_start = byte;
            token_opl = byte+1;
            byte += 1;
            for (;byte <= byte_opl; byte += 1)
            {
              token_opl += 1;
              if (byte == byte_opl) { break; }
              if (*byte == '\n') { break; }
            }
          }
        }break;
        case LEX_CommentStyle_C:
        {
          if (byte+1 < byte_opl && *byte == '/' && byte[1] == '/')
          {
            token_flags = LEX_TokenFlag_Comment;
            token_start = byte;
            token_opl = byte +1;
            byte += 1;
            for (;byte <= byte_opl; byte += 1)
            {
              token_opl += 1;
              if (byte == byte_opl) { break; }
              if (*byte == '\n') { break; }
            }
          }
        }break;
        default:{ byte += 1; }break;
      }
    }
    
    //- Identifiers 
    
    if (token_flags == 0 && (('A' <= *byte && *byte <= 'Z') ||
                             ('a' <= *byte && *byte <= 'z') ||
                             *byte == '_'))
    {
      token_flags = LEX_TokenFlag_Identifier;
      token_start = byte;
      token_opl = byte;
      byte += 1;
      for (;byte <= byte_opl; byte += 1)
      {
        token_opl += 1;
        if (byte == byte_opl ||
            (!('A' <= *byte && *byte <= 'Z') &&
             !('a' <= *byte && *byte <= 'z') &&
             !('0' <= *byte && *byte <= '9') &&
             *byte != '_'))
        {
          break;
        }
      }
    }
    
    //- Numerics 
    if (token_flags == 0 && (('0' <= *byte && *byte <= '9') ||
                             (*byte == '.' && byte+1 < byte_opl && '0' <= byte[1] && byte[1] <= '9') ||
                             (*byte == '-' && byte+1 < byte_opl && '0' <= byte[1] && byte[1] <= '9')))
    {
      token_flags = LEX_TokenFlag_Numeric;
      token_start = byte;
      token_opl = byte;
      byte += 1;
      for (;byte <= byte_opl; byte += 1)
      {
        token_opl += 1;
        if (byte == byte_opl ||
            (!('A' <= *byte && *byte <= 'Z') &&
             !('a' <= *byte && *byte <= 'z') &&
             !('0' <= *byte && *byte <= '9') &&
             *byte != '_' &&
             *byte != '.'))
        {
          break;
        }
      }
    }
    
    //- Reserved Symbols // TODO(Seppo): 
    
    
    //- Symbols 
    if (token_flags == 0 && (*byte == '~' || *byte == '!' || *byte == '$' || *byte == '%' || *byte == '^' ||
                             *byte == '&' || *byte == '*' || *byte == '-' || *byte == '=' || *byte == '+' ||
                             *byte == '<' || *byte == '.' || *byte == '>' || *byte == '/' || *byte == '?' ||
                             *byte == '|' || *byte == '{' || *byte == '}' || *byte == '(' || *byte == ')' ||
                             *byte == '[' || *byte == ']' || *byte == '#' || *byte == ',' || *byte == '\\'||
                             *byte == ':' || *byte == ':' || *byte == ';' || *byte == '@'))
    {
      token_flags = LEX_TokenFlag_Symbol;
      token_start = byte;
      token_opl = byte+1;
      byte += 1;
    }
    
    
    
    if (token_flags != 0 && token_start != 0 && token_opl > token_start)
    {
      LEX_Token token = { {(U64)(token_start - byte_first), (U64)(token_opl - byte_first)}, token_flags };
      lex_token_chunk_list_push(scratch.arena, &tokens, 4096, token);
    }
    
  }
  
  LEX_TokenArray result = {0};
  result = lex_token_array_from_chunk_list(arena, &tokens);
  
  scratch_end(scratch);
  return result;
}