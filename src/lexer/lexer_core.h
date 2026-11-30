#ifndef LEXER_CORE_H
#define LEXER_CORE_H


typedef U32 LEX_TokenRuleFlags;
enum
{
  LEX_TokenRuleFlag_Comment,
  LEX_TokenRuleFlag_ProvdeBlockComment,
  LEX_TokenRuleFlag_ProvideReservedSymbol,
};

typedef U32 LEX_TokenFlags;
enum
{
  LEX_TokenFlag_None         = (0 << 0),
  LEX_TokenFlag_Identifier   = (1 << 1),
  LEX_TokenFlag_Numeric      = (1 << 2),
  LEX_TokenFlag_Symbol       = (1 << 3),
  LEX_TokenFlag_Comment      = (1 << 4),
  LEX_TokenFlag_BlockComment = (1 << 5),
  LEX_TokenFlag_Whitespace   = (1 << 6),
  LEX_TokenFlag_Newline      = (1 << 7),
  LEX_TokenFlag_BadCharacter = (1 << 8),
};

typedef enum LEX_CommentStyle
{
  LEX_CommentStlye_None = 0,
  LEX_CommentStyle_C,
  LEX_CommentStyle_HashSymbol,
  
  LEX_CommentStyle_COUNT
}
LEX_CommentStyle;

typedef struct LEX_TokenRules LEX_TokenRules;
struct LEX_TokenRules
{
  String8 comment;
  String8 block_comment_start;
  String8 block_comment_end;
  String8 reserved_symbols;
};

typedef struct LEX_Token LEX_Token;
struct LEX_Token
{
  Range1U64 range;
  LEX_TokenFlags flags;
};


typedef struct LEX_TokenChunkNode LEX_TokenChunkNode;
struct LEX_TokenChunkNode
{
  LEX_TokenChunkNode *next;
  LEX_Token *v;
  U64 count;
  U64 cap;
};

typedef struct LEX_TokenChunkList LEX_TokenChunkList;
struct LEX_TokenChunkList
{
  LEX_TokenChunkNode *first;
  LEX_TokenChunkNode *last;
  U64 chunk_count;
  U64 total_token_count;
};

typedef struct LEX_TokenArray LEX_TokenArray;
struct LEX_TokenArray
{
  LEX_Token *v;
  U64 count;
};

typedef U32 LEX_TokenizerParamFlags;
enum
{
  LEX_TokenizerParamFlags_SkipWhitespaces = (1 << 0),
};
typedef struct LEX_TokenizerParams LEX_TokenizerParams;
struct LEX_TokenizerParams
{
  LEX_CommentStyle comment_style;
  String8 block_comment_start;
  String8 block_comment_end;
  String8 reserved_symbols;
  LEX_TokenizerParamFlags flags;
};

internal void lex_token_chunk_list_push(Arena *arena, LEX_TokenChunkList *list, U64 cap, LEX_Token token);
internal LEX_TokenArray lex_token_array_from_chunk_list(Arena *arena, LEX_TokenChunkList *chunks);
internal LEX_TokenArray lex_tokenize_text(Arena *arena, String8 text, LEX_TokenizerParams *params);


#endif //LEXER_CORE_H
