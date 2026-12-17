internal FNT_FontInfo * 
FNT_FontInfoMake(Arena* arena,R_Handle atlas, Vec2S32 size, Vec2S32 glyph_size, U8 first_cp, U8 last_cp)
{
  FNT_FontInfo *info = push_struct(arena, FNT_FontInfo);
  info->atlas = atlas;
  info->atlas_size = size;
  info->glyph_size = glyph_size;
  info->first_cp = first_cp;
  info->last_cp = last_cp;
  
  U8 opl = last_cp + 1;
  
  F32 x_shift_width = (F32)glyph_size.x;
  F32 y_shift_width = (F32)glyph_size.y;
  
  F32 x0 = 0.f;
  F32 y0 = 0.f;
  
  F32 x1 = x_shift_width;
  F32 y1 = y_shift_width;
  
  F32 max_width = (F32)size.x / (F32)glyph_size.x;
  F32 max_height = (F32)size.y / (F32)glyph_size.y;
  
  FNT_GlyphCoord *glyph_table = push_array(arena, FNT_GlyphCoord, opl);
  
  Range2F32 rng = R2F32P(x0, y0, x1, y1);
  
  F32 xoff = 0;
  F32 yoff = 0;
  
  
  for (U8 cp = first_cp; cp < opl; cp += 1)
  {
    
    Range2F32 r = Shift2F32(rng, Mul2F32(V2F32(x_shift_width, y_shift_width), V2F32(xoff, yoff)));
    glyph_table[cp].range = r;
    
    xoff += 1.f;
    if (xoff >= max_width)
    {
      xoff = 0.f;
      yoff += 1.f;
    }
  }
  
  info->glyph_table = glyph_table;
  
  return info;
}

internal Range2F32 
FNT_R2F32FromCP(FNT_FontInfo *info, U8 cp)
{
  cp = Clamp(info->first_cp, cp, info->last_cp);
  return info->glyph_table[cp].range;
}