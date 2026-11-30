#ifndef OBJ_LOADER_CORE_H
#define OBJ_LOADER_CORE_H


typedef U32 OBJ_ParseFlags;
enum
{
  OBJ_ParseFlag_RelativeIndices = (1 << 0),
  OBJ_ParseFlag_AbsoluteIndices = (1 << 1),
};

typedef enum OBJ_TokenLineKind
{
  OBJ_TokenLineKind_None,
  OBJ_TokenLineKind_V,
  OBJ_TokenLineKind_VT,
  OBJ_TokenLineKind_VN,
  OBJ_TokenLineKind_F,
  OBJ_TokenLineKind_Line,
  OBJ_TokenLineKind_O,
  OBJ_TokenLineKind_G,
  
  OBJ_TokenLineKind_COUNT
}
OBJ_TokenLineKind;

typedef struct OBJ_TokenLine OBJ_TokenLine;
struct OBJ_TokenLine
{
  OBJ_TokenLineKind kind;
  String8List strings;
};

typedef struct OBJ_TokenLineNode OBJ_TokenLineNode;
struct OBJ_TokenLineNode
{
  OBJ_TokenLineNode *next;
  OBJ_TokenLine line;
};

typedef struct OBJ_TokenLineList OBJ_TokenLineList;
struct OBJ_TokenLineList
{
  OBJ_TokenLineNode *first;
  OBJ_TokenLineNode *last;
  U64 count;
};

//~ Parsed Types
typedef struct OBJ_Index OBJ_Index;
struct OBJ_Index
{
  U32 p;
  U32 t;
  U32 n;
};

typedef struct OBJ_MeshInfo OBJ_MeshInfo;
struct OBJ_MeshInfo
{
  String8 name;
  F32 *positions;
  U64 position_count;
  
  F32 *texcoords;
  U64 texcoord_count;
  
  F32 *normals;
  U64 normal_count;
  
  OBJ_Index *indices;
  U64 index_count;
  
  U32 *faces;
  U64 face_count;
};

internal OBJ_TokenLineNode * obj_token_line_push(Arena *arena, OBJ_TokenLineList *list, OBJ_TokenLine line);
internal OBJ_MeshInfo * obj_mesh_info_from_memory(Arena *arena, String8 memory, B32 normalize_indices);


#endif //OBJ_LOADER_CORE_H
