#ifndef FONT_CORE_H
#define FONT_CORE_H



typedef struct FNT_GlyphCoord FNT_GlyphCoord;
struct FNT_GlyphCoord
{
  Range2F32 range;
};

typedef struct FNT_FontInfo FNT_FontInfo;
struct FNT_FontInfo
{
  R_Handle atlas;
  Vec2S32 atlas_size;
  Vec2S32 glyph_size;
  FNT_GlyphCoord *glyph_table;
  U8 first_cp;
  U8 last_cp;
};

internal FNT_FontInfo * FNT_FontInfoMake(Arena* arena,R_Handle atlas, Vec2S32 size, Vec2S32 glyph_size, U8 first_cp, U8 last_cp);
internal Range2F32 FNT_R2F32FromCP(FNT_FontInfo *info, U8 cp);


#endif //FONT_CORE_H
