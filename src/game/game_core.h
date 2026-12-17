/* date = December 10th 2026 4:09 am */

#ifndef GAME_CORE_H
#define GAME_CORE_H



//~ Game Types 

typedef enum PlayerSlot
{
  PlayerSlot_0,
  PlayerSlot_1,
  PlayerSlot_COUNT
}
PlayerSlot;

typedef struct Player Player;
struct Player
{
  
};

typedef struct Entity Entity
struct Entity
{
  
};



typedef enum ControlSlot
{
  ControlSlot_MoveLeft,
  ControlSlot_MoveUp,
  ControlSlot_MoveRight,
  ControlSlot_MoveDown,
  ControlSlot_MoveForward,
  ControlSlot_MoveBackward,
  
  ControlSlot_COUNT
}
ControlSlot;

typedef struct ControlState ControlState;
struct ControlState
{
  F32 value;
  B32 down;
  B32 pressed;
  B32 released;
};

typedef struct ControlBinding ControlBinding;
struct ControlBinding
{
  OS_Key key;
  OS_Modifiers modifiers;
};

typedef struct ControlBindingState ControlBindingState;
struct ControlBindingState
{
  ControlBinding bindings[ControlSlot_COUNT];
};


typedef struct SharedState SharedState;
{
  Arena *arena;
  B32 should_quit;
  Vec2F32 last_mpos;
  Vec2F32 current_mpos;
  ControlBindingState control_bindings;
  OS_Handle win;
  R_Handle gfx
};


//~ Core 
typedef struct G_State G_State;
struct G_State
{
  Arena *arena;
  
  Arena *entity_arena;
  
  //- ControlSlots 
  ControlState control_slots[ControlSlot_COUNT];
  
  
  Camera camera[P];
};

//~ Globals

global SharedState shared_state = 0;


//~ Bindings

internal ControlBinding ControlBindingFromSlot(ControlSlot slot);
internal ControlSlot    ControlSlotFromKeyModifiers(OS_Key, OS_Modifiers mods);

#endif //GAME_CORE_H
