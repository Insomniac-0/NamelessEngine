/* date = November 18th 2026 10:42 pm */

#ifndef OS_GFX_SDL_H
#define OS_GFX_SDL_H


typedef struct MouseInput MouseInput;
struct MouseInput
{
  F32 x;
  F32 y;
  F32 scroll_delta;
};

typedef struct KeyboardInput KeyboardInput;
struct KeyboardInput
{
  B32 dir_is_down[Dir3_COUNT];
};

global MouseInput mouse_input = {0};
global KeyboardInput kb_input = {0};



//- SDL 
internal void AppInit(S32 width, S32 height);

//~ Events
internal void PollEvents();
internal void KeyEvent(SDL_Keycode key, SDL_Keymod mod, bool down);
internal void MouseMotionEvent(F32 x, F32 y);

internal void WindowResizeEvent(S32 w, S32 h);

internal MouseInput GetMouseInput(void);


#endif //OS_GFX_SDL_H
