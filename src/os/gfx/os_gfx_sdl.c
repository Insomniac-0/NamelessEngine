//~ @per_os_impl GFX

internal OS_Handle
OS_WindowOpen(OS_WindowFlags flags, Vec2S64 size, String8 title)
{
  // unpack flags 
  SDL_WindowFlags sdl_flags = 0;
  
  if (flags & OS_WindowFlag_Resizable)
  {
    sdl_flags |= SDL_WINDOW_RESIZABLE;
  }
  
  sdl_flags |= SDL_WINDOW_OPENGL;
  sdl_flags |= SDL_WINDOW_FULLSCREEN;
  
  
  SDL_Window *window = SDL_CreateWindow((const char*)title.str, size.x, size.y, sdl_flags);
  if (!window)
  {
    fprintf(stderr, "[SDL] %s\n", SDL_GetError());
  }
  
  
  
  OS_Handle result = {0};
  result.u64[0] = (U64)window;
  return result;
}

internal R_Handle
R_WindowEquip(OS_Handle window)
{
  
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
	SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
	SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 16);
  SDL_Window *sdl_win = (SDL_Window *)window.u64[0];
  SDL_GLContext gl_ctx = SDL_GL_CreateContext(sdl_win);
  
  if(!SDL_GL_MakeCurrent(sdl_win, gl_ctx))
  {
    fprintf(stderr, "[SDL]: %s\n", SDL_GetError());
  }
  if(!SDL_GL_SetSwapInterval(0))
  {
    fprintf(stderr, "[SDL]: %s\n", SDL_GetError());
  }
  
  
  R_Handle result = {0};
  result.u64[0] = (U64)gl_ctx;
  return result;
}

//- Acessors 
internal Range2F32 
OS_ClientRectFromWindow(OS_Handle window)
{
  Range2F32 result = {0};
  SDL_Window *win = (SDL_Window *)window.u64[0];
  
  int x, y, w, h = 0;
  
  SDL_GetWindowPosition(win, &x, &y);
  SDL_GetWindowSizeInPixels(win, &w, &h);
  
  result = R2F32Rect(x, y, w, h);
  return result;
}

internal Vec2F32
OS_MouseFromWindow(OS_Handle window)
{
  Vec2F32 result = {0};
  
  // TODO(Seppo): normally i would save mousepos in X11Window / Win32_Window struct etc 
  SDL_Window *win = (SDL_Window *)window.u64[0];
  
  result.x = mouse_input.x;
  result.y = mouse_input.y;
  
  return result;
}


internal void PollEvents()
{
	SDL_Event e;
	for(;SDL_PollEvent(&e) != 0;)
	{
		switch(e.type)
		{
			case SDL_EVENT_QUIT:{quit = 1;}break;
			case SDL_EVENT_KEY_DOWN:
			case SDL_EVENT_KEY_UP:
			{
				KeyEvent(e.key.key, e.key.mod, e.key.down);
			}break;
			case SDL_EVENT_WINDOW_RESIZED:
			{
				WindowResizeEvent(e.window.data1, e.window.data2);
			}break;
      case SDL_EVENT_MOUSE_MOTION:
      {
        MouseMotionEvent(e.motion.x, e.motion.y);
      }
      case SDL_EVENT_MOUSE_BUTTON_DOWN:
      case SDL_EVENT_MOUSE_BUTTON_UP:
      {
        
      }break;
		}
	}
}

internal OS_EventList 
OS_GetEvents(Arena *arena)
{
  OS_EventList events = {0};
  
  SDL_Event e;
  for (;SDL_PollEvent(&e) != 0;)
  {
    switch(e.type)
    {
      
      case SDL_EVENT_QUIT: 
      {
        OS_Event *evt = push_struct(arena, OS_Event);
        evt->kind = OS_EventKind_WindowClose;
        events.count += 1;
        DLLPushBack(events.first, events.last, evt);
      }break;
      
      case SDL_EVENT_KEY_DOWN:
      case SDL_EVENT_KEY_UP:
      {
        OS_Event *evt = push_struct(arena, OS_Event);
        evt->kind = e.key.down ? OS_EventKind_Press : OS_EventKind_Release;
        evt->key = OS_Key_Null;
        
        switch(e.key.key)
        {
          case SDLK_ESCAPE: { evt->key = OS_Key_Esc; }break;
          case SDLK_F1:     { evt->key = OS_Key_F1;  }break;
          case SDLK_F2:     { evt->key = OS_Key_F2;  }break;
          case SDLK_F3:     { evt->key = OS_Key_F3;  }break;
          case SDLK_F4:     { evt->key = OS_Key_F4;  }break;
          case SDLK_F5:     { evt->key = OS_Key_F5;  }break;
          case SDLK_F6:     { evt->key = OS_Key_F6;  }break;
          case SDLK_F7:     { evt->key = OS_Key_F7;  }break;
          case SDLK_F8:     { evt->key = OS_Key_F8;  }break;
          case SDLK_F9:     { evt->key = OS_Key_F9;  }break;
          case SDLK_F10:    { evt->key = OS_Key_F10; }break;
          case SDLK_F11:    { evt->key = OS_Key_F11; }break;
          case SDLK_F12:    { evt->key = OS_Key_F12; }break;
          
          
          
          
          
          case SDLK_A: { evt->key = OS_Key_A; }break;
          case SDLK_B: { evt->key = OS_Key_B; }break;
          case SDLK_C: { evt->key = OS_Key_C; }break;
          case SDLK_D: { evt->key = OS_Key_D; }break;
          //... TODO
          
          case SDLK_Q: { evt->key = OS_Key_Q; }break;
          case SDLK_R: { evt->key = OS_Key_R; }break;
          case SDLK_S: { evt->key = OS_Key_S; }break;
          case SDLK_T: { evt->key = OS_Key_T; }break;
          case SDLK_U: { evt->key = OS_Key_U; }break;
          case SDLK_V: { evt->key = OS_Key_V; }break;
          case SDLK_W: { evt->key = OS_Key_W; }break;
          case SDLK_X: { evt->key = OS_Key_X; }break;
          case SDLK_Y: { evt->key = OS_Key_Y; }break;
          case SDLK_Z: { evt->key = OS_Key_Z; }break;
          
          
          case SDLK_SPACE:    { evt->key = OS_Key_Space; }break;
          case SDLK_KP_ENTER: { evt->key = OS_Key_Enter; }break;
          case SDLK_LCTRL:    { evt->key = OS_Key_Ctrl;  }break;
          case SDLK_LSHIFT:   { evt->key = OS_Key_Shift; }break;
          case SDLK_LALT:     { evt->key = OS_Key_Alt;   }break;
          
          case SDLK_UP:    { evt->key = OS_Key_Up;    }break;
          case SDLK_LEFT:  { evt->key = OS_Key_Left;  }break;
          case SDLK_DOWN:  { evt->key = OS_Key_Down;  }break;
          case SDLK_RIGHT: { evt->key = OS_Key_Right; }break;
          
        }
        
        
        
        
        if (e.key.mod & SDL_KMOD_CTRL)  { evt->modifiers |= OS_Modifier_Ctrl;  }
        if (e.key.mod & SDL_KMOD_SHIFT) { evt->modifiers |= OS_Modifier_Shift; }
        if (e.key.mod & SDL_KMOD_ALT)   { evt->modifiers |= OS_Modifier_Alt;   }
        
        
        events.count += 1;
        DLLPushBack(events.first, events.last, evt);
      }break;
      
      case SDL_EVENT_MOUSE_BUTTON_DOWN:
      case SDL_EVENT_MOUSE_BUTTON_UP:
      {
        OS_Event *evt = push_struct(arena, OS_Event);
        evt->key = OS_Key_Null;
        evt->kind = e.button.down ? OS_EventKind_Press : OS_EventKind_Release;
        switch(e.button.button)
        {
          case SDL_BUTTON_LEFT:   { evt->key = OS_Key_MouseLeft;   }break;
          case SDL_BUTTON_MIDDLE: { evt->key = OS_Key_MouseMiddle; }break;
          case SDL_BUTTON_RIGHT:  { evt->key = OS_Key_MouseRight;  }break;
        }
        events.count += 1;
        DLLPushBack(events.first, events.last, evt);
      }break;
      
      case SDL_EVENT_MOUSE_MOTION:
      {
        mouse_input.x = e.motion.x;
        mouse_input.y = e.motion.y;
        
        OS_Event *evt = push_struct(arena, OS_Event);
        evt->key = OS_Key_Null;
        evt->kind = OS_EventKind_MouseMove;
        evt->position = V2F32(e.motion.x, e.motion.y);
        events.count += 1;
        DLLPushBack(events.first, events.last, evt);
      }break;
    }
  }
  
  return events;
}



internal void
WindowResizeEvent(S32 w, S32 h)
{
	//glViewport(0, 0, w, h);
}


internal 
MouseInput GetMouseInput(void)
{
  return mouse_input;
}
