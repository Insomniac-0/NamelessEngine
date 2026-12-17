#ifndef UI_CORE_H
#define UI_CORE_H

//~ TODO:
//- [ ] Button 
//- [ ] Slider 
//- [ ] Toggle 
//- [ ] Scroll Bar 
//- [ ] Text Field 
//- [ ] Radio 

// NOTE:
//- Active: is being interacted with, for example 
//  a button being active means we clicked it

//- Hot: something that is able to be interacted with, for example 
//  a button would be hot if mouse is hovering it,
//  it does not refer to current frame it means if mouse is hovering a button,
//  we set it to be hot, so next frame will be able to "Activate it"


typedef struct UI_Key UI_Key;
struct UI_Key
{
  U64 u64[1];
};


enum UI_SizeKind
{
  UI_SizeKind_Null,
  UI_SizeKind_Pixels,
  UI_SizeKind_TextContent,
  UI_SizeKind_PercentOfParent,
  UI_SizeKind_ChildrenSum,
};

typedef struct UI_Size UI_Size;
struct UI_Size
{
  UI_SizeKind kind;
  F32 value;
};

typedef enum UI_TextAlignment
{
  UI_TextAlignment_Left,
  UI_TextAlignment_Center,
  UI_TextAlignment_Right,
  
  UI_TextAlignment_COUNT
}
UI_TextAlignment;

typedef struct UI_Widget UI_Widget;
struct UI_Widget
{
  UI_Size semantic_size[Axis2_COUNT];
  
  F32 computed_relative_position[Axis2_COUNT];
  F32 computed_size[Axis2_COUNT];
  Range2F32 rect;
};

typedef enum UI_ControlSlot
{
  UI_ControlSlot_Null,
  UI_ControlSlot_Cancel,
  UI_ControlSlot_Accept,
  UI_ControlSlot_Edit,
  UI_ControlSlot_Navigate,
  UI_ControlSlot_COUNT
}
UI_ControlSlot;

typedef enum UI_EventKind
{
  UI_EventKind_Null,
  UI_EventKind_Press,
  UI_EventKind_Release,
  UI_EventKind_Text,
  UI_EventKind_Scroll,
  UI_EventKind_COUNT
}
UI_EventKind;

typedef U32 UI_EventFlags;


typedef struct UI_Event UI_Event
struct UI_Event
{
  UI_EventKind kind;
  UI_EventFlags flags;
  UI_ControlSlot control_slot;
  OS_Key key;
  OS_Modifiers modifiers;
  Vec2F32 v2f32;
  Vec2F32 delta_v2f32;
  Vec2S64 delta;
  String8 string;
};

typedef struct UI_EventNode UI_EventNode;
struct UI_EventNode
{
  UI_EventNode *next;
  UI_EventNode *prev;
  UI_Event v;
};

typedef struct UI_EventList UI_EventList;
struct UI_EventList
{
  UI_EventNode *first;
  UI_EventNode *last;
  U64 count;
};

typedef U32 UI_BoxFlags;
enum
{
  // NOTE(Seppo): Giving some room for additional flags so i dont have to redo the bit shifts
  // 8 bits for interaction, 8 bits for layout, and 16 bits for appearance
  
  //- Interaction 
  UI_BoxFlag_Disabled          = (1 << 0),
  UI_BoxFlag_MouseClickable    = (1 << 1),
  UI_BoxFlag_KeyboardClickable = (1 << 2),
  UI_BoxFlag_FocusHot          = (1 << 3),
  UI_BoxFlag_FocusActive       = (1 << 4),
  
  //- Layout 
  UI_BoxFlag_FloatingX         = (1 << 8),
  UI_BoxFlag_FloatingY         = (1 << 9),
  UI_BoxFLag_OverFlowX         = (1 << 10),
  UI_BoxFlag_OverFlowY         = (1 << 11),
  
  //- Appearance 
  UI_BoxFLag_Clip              = (1 << 16),
  UI_BoxFlag_DrawText          = (1 << 17),
  UI_BoxFlag_DrawBorder        = (1 << 18),
  UI_BoxFlag_DrawOverlay       = (1 << 19),
  UI_BoxFlag_DrawBackgroun     = (1 << 20),
  UI_BoxFlag_DrawBucket        = (1 << 21),
  
  UI_BoxFlag_Floating  = UI_BoxFlag_FloatingX | UI_BoxFlag_FloatingY,
  UI_BoxFlag_Clickable = UI_BoxFlag_MouseClickable | UI_BoxFlag_KeyboardClickable,
};



typedef struct UI_Box UI_Box;
typedef void UI_BoxCustomDrawFunctionType(UI_Box *box);
#define UI_CUSTOM_DRAW_FUNCTION(name) void name(UI_Box *box)


typedef struct UI_BoxTextExt UI_BoxTextExt;
struct UI_BoxTextExt
{
  UI_TextAlignment text_align;
  F32 text_edge_padding;
  FNT_FontInfo font_info;
  Vec4F32 text_color;
  String8 string;
};

typedef struct UI_BoxRectStyleExt UI_BoxRectStyleExt;
struct UI_BoxRectStyleExt
{
  F32 corner_radii[4];
  F32 border_thickness;
  Vec4F32 background_color;
  Vec4F32 border_color;
  Vec4F32 overlay_color;
};

typedef struct UI_BoxBucketExt UI_BoxBucketExt;
struct UI_BoxBucketExt
{
  D_Bucket *bucket;
};


typedef struct UI_BoxCustomDrawExt UI_BoxCustomDrawExt;
struct UI_BoxCustomDrawExt
{
  void *custom_draw_user_data;
  UI_BoxCustomDrawFunctionType *CustomDraw;
};


struct UI_Box
{
  UI_Box *hash_next;
  UI_Box *hash_prev;
  
  //- Tree links
  
  // list of childre
  UI_Box *first;
  UI_Box *last;
  
  // links to sibblings
  UI_Box *next;
  UI_Box *prev;
  
  UI_Box *parent; // link to parent
  
  U64 child_count;
  
  UI_Key key;
  
  UI_BoxFlags flags;
  Axis2 child_layout_axis;
  F32 opacity;
  UI_BoxTextExt       *text_ext;
  UI_BoxRectStyleExt  *rect_style_ext;
  UI_BoxBucketExt     *bucket_ext;
  UI_BoxCustomDrawExt *custom_draw_ext;
  
  Vec2F32 calc_size;
  Vec2F32 calc_relative_pos;
  
  Range2F32 relative_rect;
  Range2F32 rect;
};

typedef U32 UI_SignalFlags;
enum
{
  UI_SignalFlag_PressedLeft    = (1 << 0),
  UI_SignalFlag_PressedMiddle  = (1 << 1),
  UI_SignalFlag_PressedRight   = (1 << 2),
  UI_SignalFlag_ReleasedLeft   = (1 << 3),
  UI_SignalFlag_ReleasedMiddle = (1 << 4),
  UI_SignalFlag_ReleasedRight  = (1 << 5),
  UI_SignalFlag_ClickedLeft    = (1 << 6),
  UI_SignalFlag_ClickedMiddle  = (1 << 7),
  UI_SignalFlag_ClickedRight   = (1 << 8),
  UI_SignalFlag_DraggingLeft   = (1 << 9),
  UI_SignalFlag_DraggingMiddle = (1 << 10),
  UI_SignalFlag_DraggingRight  = (1 << 11),
  UI_SignalFlag_Hovering       = (1 << 12),
  UI_SignalFlag_MouseIsOver    = (1 << 13),
};

typedef struct UI_Signal UI_Signal;
struct UI_Signal
{
  UI_Box *box;
  OS_Modifiers modifiers;
  union
  {
    UI_SignalFlags flags;
    struct
    {
      B32 pressed_left    : 1;
      B32 pressed_middle  : 1;
      B32 pressed_right   : 1;
      
      B32 released_left   : 1;
      B32 released_middle : 1;
      B32 released_right  : 1;
      
      B32 clicked_left    : 1;
      B32 clicked_middle  : 1;
      B32 clicked_right   : 1;
      
      B32 dragging_left   : 1;
      B32 dragging_middle : 1;
      B32 dragging_right  : 1;
      
      B32 hovering        : 1;
      B32 mouse_is_over   : 1;
    };
  };
};

typedef struct UI_BoxSlot UI_BoxSlot;
struct UI_BoxSlot
{
  UI_Box *first;
  UI_Box *last;
};

typedef struct UI_State UI_State;
struct UI_State
{
  Arena *arena;
  
  Arena *build_arenas[2];
  Vec2F32 mouse;
  UI_Key hot_key;
  UI_Key active_key;
  
  UI_Box *first_free_box;
  U64 free_box_list_count;
  
  UI_BoxSlot *box_table;
  U64 box_table_size;
  
  OS_Handle window;
  UI_EventList *events;
  F32 dt;
  UI_Box *root;
  
};


//~ Keys
internal UI_Key UI_KeyZero(void);
internal UI_Key UI_KeyFromString(UI_Key seed, String8 string);
internal UI_Key UI_KeyFromStringF(UI_Key seed, char *fmt, ...);
internal B32    UI_KeyMatch(UI_Key a, UI_Key b);


//~ Frame Markers
internal UI_BeginFrame(F32 delta_time);
internal UI_EndFrame(void);

//~ State Allocation & Selection
internal UI_State * UI_StateAlloc(void);
internal void       UI_StateRelease(UI_State *state);
internal void       UI_SelectState(UI_State *state);
internal UI_State * UI_SelectedState(void);




//~ 

internal B32 UI_Button_(String8 key, );

//~ Top-level API

#define UI_Button(String8 key, ...)
#define UI_SliderF32(String8 key, ...)
#define UI_ToggleB32(String8 key, ...)

#endif //UI_CORE_H
