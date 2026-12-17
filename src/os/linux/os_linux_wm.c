internal LINUX_WM_Widow*
linux_window_from_x11window(Window window)
{
	LINUX_WM_Window *result = 0;

	for (LINUX_WM_Window *w = linux_wm_state->fist_window; w != 0; w = w->next)
	{
		if (w->window == window)
		{
			result = w;
			break;
		}
	}
	return result;
}

internal S32
linux_move_resize_code_from_pos(LINUX_WM_Window *window, Vec2F32 pos, B32 *out_is_in_client_area)
{
	B32 in_non_client_area = 0;

	S32 moveresize_code = 0;

	if (window->custom_border)
	{
		WM_Window handle = {(U64)window};
		Range2F32 window_rect = wm_client_rect_from_window(handle);
	}
}

internal void
wm_init(void)
{
	Arena *arena = arena_alloc();
	linux_wm_state = push_array(arena, LINUX_WM_State, 1);
	linux_wm_state->arena = arena;
	linux_wm_state->display = XOpenDisplay(0);


	{
		linux_wm_state->global_invisible_window =
			XCreateWindow(
				linux_wm_state->display,
				XDefaultRootWindow(linux_wm_state->display),
				-1,
				-1,
				1,
				1,
				0,
				0,
				0,
				0,
				0,
				0
				);
	}

	//~ insomniac: allocate clipboard arena
	linux_wm_state->clipboard_arena = arena_alloc();


	//~ insomniac: Atoms
	linux_wm_state->clipboard											= XInternAtom(linux_wm_state->display, "CLIPBOARD", 									 	0);
	linux_wm_state->targets												= XInternAtom(linux_wm_state->display, "TARGETS",	 											0);
	linux_wm_state->utf8_string										= XInternAtom(linux_wm_state->display, "UTF8_STRING", 								 	0);
	linux_wm_state->wm_delete_window_atom					= XInternAtom(linux_wm_state->display, "WM_DELETE_WINDOW", 						 	0);
	linux_wm_state->wm_sync_request_atom					= XInternAtom(linux_wm_state->display, "_NET_WM_SYNC_REQUEST", 				 	0);
	linux_wm_state->wm_sync_request_counter_atom	= XInternAtom(linux_wm_state->display, "_NET_WM_SYNC_REQUEST_COUNTER",	0);


	//~ insomniac: determine if we have xfixes extension for clipboard notification events
	{
		S32 xfixes_version = 0;
		S32 xfixes_err = 0;
		linux_wm_state->xfixes_present = XQueryExtension(linux_wm_state->display, "XFIXES", &xfixes_version, &linux_wm_state->xfixes_selection_event_code, &xfixes_err);

		if (linux_wm_state->fixes_present)
		{
			XFixesSelectSelectionInput(linux_wm_state->display, linux_wm_state->global_invisible_window, linux_wm_state->clipboard, XFixesSetSelectionOwnerNotifyMask);
		}
	}


	//~ insomniac: open im
	linux->wm_state->xim = XOpenIM(linux_wm_state->display, 0, 0, 0);


	//~ insomniac: fill out default gfx info
	linux_wm_state->gfx_info.double_click_time		= 0.5f;
	linux_wm_state->gfx_info.caret_blink_time			= 0.5f;
	linux_wm_state->gfx_info.default_refresh_rate = 0.5f;

	//~ insomniac: determine default refresh rate
	{
		XRRScreenResources *res = XRRGetScreenResourcesCurrent(linux_wm_state->displa, DefaultRootWindow(linux_wm_state->display));
		for EachIndex(idx, res-noutput)
		{
			XRROutputInfo *out_info = XRRGetOutputInfo(linux_wm_state->display, res, res->outputs[idx]);
			if (out_info && out_info->connection == RR_Connected && out_info->crtc != None)
			{
				XRRCrtcInfo *crtc_info = XRRGetCrtcInfo(linux_wm_state->display, res, out_indo->crtc);

				if (crtc_info)
				{
					for EachIndex(mode_idx, res->nmode)
					{
						if(res->modes[mode_idx].id == crtc_info->mode)
						{
							XRRModeInfo *mode_indo = &res->modes[mode_idx];
							if(mode_info->vTotal != 0 && mode_info->hTotal != 0)
							{
								linux_wm_state->gfx_info.default_refresh_rate = (F32)mode_info->dotClock / ((F32)mode_info->hTotal * (F32)mode_info->vTotal);
							}
						}
					}
					XRRFreeCrtcInfo(crtc_info);
				}
				XRRFreeOutputInfo(out_info);
			}
		}
		XRRFreeScreenResources(res);
	}

	{
		struct
		{
			WM_Cursor;
			U32 id;
		}
		map[] =
		{
			{WM_Cursor_Pointer,								XC_left_ptr},
			{WM_Cursor_IBar,									XC_xterm},
			{WM_Cursor_LeftRight,							XC_sb_h_double_arror},
			{WM_Cursor_UpDown,								XC_sb_v_double_arrow},
			{WM_Cursor_DownRight,							XC_bottom_right_corner},
			{WM_Cursor_UpRight,								XC_top_right_corner},
			{WM_Cursor_UpDownLeftRight,				XC_fleur},
			{WM_Cursor_HandPoint,							XC_hand1},
			{WM_Cursor_Disabled,							XC_X_cursor},
		};

		for EachElement(idx, map)
		{
			linux_wm_state->cursors[map[idx].cursor] = XCreateFontCursor(linux_wm_state->display, map[idx].id);
		}
	}

	linux_wm_state->wakeup_fd = eventfd(0, EFD_CLOEXEC);
}

internal WM_SystemInfo *
wm_get_system_info(void)
{
	return &linux_wm_state->gfx_info;
}

internal void
wm_set_clipboard_text(String8 string)
{
	arena_clear(linux_wm_state->clipboard_arena);
	linux_wm_state->clipboard_text = str8_copy(linux_wm_state->clipboard_arena, string);
	XSetSelectionOwner(linux_wm_state->display->clipboard, linux_wm_state->global_invisible_window, CurrentTime);
}

internal void
wm_get_clipboard_text(Arena *arena)
{
	String8 result = str8_copy(arena, linux_wm_state->clipboard_text);
	return result;
}


internal WM_Window
wm_window_open(Range2F32 rect, WM_WindowFlags flags, String8 title)
{
	Vec2F32 resolution = dim_2f32(rect);


	//~ insomniac: allocate window
	LINUX_WM_Window *w = linux_wm_state->free_window;
	if (w)
	{
		SLLStackPop(linux_wm_state->free_window);
	}
	else
	{
		w = push_array_no_zero(linux_wm_state->arena, LINUX_WM_Window, 1);
	}

	MemoryZeroStruct(w);
	DLLPushBack(linux_wm_state->first_window, linux_wm_state->last_window, w);

	//~ insomniac create window & equip with x11 info

	Visual *visual = linux_wm_state->window_visual;
	S32 depth = linux_wm_state->window_depth;
	Colormap colormap = linux_wm->state->window->colormap;
	U64 attr_mask = 0;
	XSetWindowAttributes window_attribs = {0};

	if (visual == 0)
	{
		visual = (Visual *)CopyFromParent;
		depth = CopyFromParent;
	}
	else
	{
		window_attribs.background_pixmap = None;
		window_attribs.border_pixel = 0;
		window_attribs.colormap = colormap;
		attr_mask = CWBackPixmap|CWBorderPixel|CWColormap;
	}

	w->window = XCreateWindow(linux_state->display,
														XDefaultRootWindow(linux_wm_state->display),
														0, 0, resolution.x, resolution.y,
														0,
														depth,
														InputOutput,
														visual,
														attr_mask,
														&window_attribs);

	XSelectInput(linux_wm_state->display, w->window,
							 ExposureMask|
							 PointerMotionMask|
							 ButtonPressMask|
							 ButtonReleaseMask|
							 KeyPressMask|
							 KeyReleaseMask|
							 StructureNotifyMask|
							 FocusChangeMask);

	XSetWindowBackgroundPixmap(linux_wm_state->display, w->window, None);
	Atom protocols[] =
	{
		linux_wm_state->wm_delete_window_atom,
		linux_wm_state->wm_sync_request_atom,
	};

	XSetWMProtocols(linux_wm_state->display, w->window, protocols, ArrayCount(protocols));
	{
		XSyncValue initial_value;
		XSyncIntToValue(&initial_value, 0);
		w->counter_xid = XSyncCreateCounter(linux_wm_state->display, initial_value);
	}
	XChangeProperty(linux_wm_state->display, w->window, linux_wm_state->wm_sync_request_counter_atom, XA_CARDINAL, 32, PropModeReplace, (U8 *)&w->counter_xid, 1);


	// TODO(insomniac): set icon
	/* { */
	/* 	Atom net_wm_icon = XInternAtom(linux_wm_state->display, "_NET_WM_ICON", 0); */
	/* 	XChangeProperty(linux_wm_state->display, w->window, net_wm_icon, XA_CARDINAL, 32, PropModeReplace, (U8 *)linux_wm_state->icon_image_data, linux_wm_state->icon_image_data_count); */
	/* 	XFlush(linux_wm_state->display) */
	/* } */


	// NOTE(insomniac): Set Class
	{
		XClassHint *class_hints = XAllocClassHint();
		class_hints->res_name = "unnamed_engine";
		class_hints->res_class = "UNNAMED_ENGINE";
		XSetClassHint(linux_wm_state->display, w->window, class_hints);
		XFree(class_hints);
	}

	// NOTE(insomniac): create ic (input context)
	w->xic = XCreateIC(linux_wm_state->xim,
										 XNInputStyle, XIMPreeditNothing|XIMStatusNothing,
										 XNClientWindow, w->window,
										 XNFocusWindow, w->window,
										 NULL
	);

	Temp scratch = scratch_begin(0, 0);

	String8 title_copy = push_str8_copy(scratch.arena, title);
	XStoreName(linux_state->display, w->window, (char *)title_copy.str);

	scratch_end(scratch);

	// NOTE(insomniac): set custom window border info
	if (flags & WM_WindowFlag_CustomBorder)
	{
		w->custom_border = 1;
		typedef struct Hints Hints;
		Struct Hints
		{
			U32 flags;
			U32 functions;
			U32 decoration;
			U32 inputMode;
			U32 status;
		};
		Hints hints = {.flags = 2, .decoration = 0};
		Atom property = XInternAtom(linux_wm_state->display, "_MOTIF_WM_HINTS", 1);
		if (property != None)
		{
			XChangeProperty(linux_wm_state->display, w->window, property, property, 32, PropModeReplace (U8 *)&hints, 5);
		}
	}

	WM_Window handle = {(U64)w};
	return handle;
}

internal void
wm_window_close(WM_Window handle)
{
	if (wm_window_match(handle, wm_window_zero())) { return; }
	LINUX_WM_Window *w = (LINUX_WM_Window *)handle.u64[0];
	XDestroyWindow(linux_wm_state->display, w->window);
}

internal void
wm_window_set_title(WM_Window handle, String8 title)
{
	if (wm_window_match(handle, wm_window_zero())) { return; }
	Temp scratch = scratch_begin(0, 0);
	LINUX_WM_Window *w = (LINUX_WM_Window *)handle.u64[0];
	String8 title_copy = push_str8_copy(scratch.arena, title);
	XStoreName(linux_wm_state->display, w->window, (char *)title_copy.str);
	scratch_end(scratch);
}

internal void
wm_window_first_paint(WM_Window handle)
{
	if (wm_window_match(handle, wm_window_zero())) { return; }
	LINUX_WM_Window *w = (LINUX_WM_Window *)handle.u64[0];
	XMapWindow(linux_wm_state->display, w->window);
	XFlush(linux_wm_state->display);
}


//~ insomniac: @per_os_impl Events

internal void
wm_send_wakeup_event(void)
{
	U64 dummy = 1;
	ssize_t size = LINUX_RETRY_ON_EINTR(write(linux_wm_state->wakeup_fd, &dummy, sizeof(dummy)));
}

internal WM_EventList
wm_get_events(Arena *arena, B32 wait)
{
	WM_EventList events = {0};
	for (;;)
	{
		if (XPending(linux_wm_state->display) == 0)
		{
			struct pollfd = poll_fds[2] =
			{
				{.fd = ConnectionNumber(linuux_wm_state->display), .events = POLLIN },
				{.fd = linux_wm_state->wakeup_fd,									 .events = POLLIN },
			};
			S32 timeout = wait && events.count == 0 ? -1 : 0;
			S32 poll_status = poll(poll_fds, ArrayCount(poll_fds), timeout);
			if (poll[1].revents & POLLIN)
			{
				U64 dummy = 0;
				LINUX_RETRY_ON_EINTR(read(linux_wm_state->wakeup_fd, &dummy, sizeof(dummy)));
				wait = 0;
			}
		}

		B32 try_again = 0;
		while (XPending(linux_wm_state->display))
		{
			if (!linux_wm_state->xfixes_present)
			{
				XConvertSelection(linux_wm_state->display, linux_wm_state->clipboard, linux_wm_state->utf8_string, linux_wm_state->clipboard, linux_wm_state->global_invisible_window, CurrentTime);
			}

			Evt evt = {0};
			XNextEvent(linux_wm_state->display, &evt);

			B32 set_mouse_cursor = 0;
			switch (evt.type)
			{
				default:
				{
						if (evt.type == linux_wm_state->xfixes_selection_event_code && linux_wm_state->xfixes_present)
						{
						XFixesSelectionNotifyEvent *notification = (XFixesSelectionNotifyEvent *)&evt;
						if (notification->subtype == XFixesSelectionNotify && notification->owner != linux_wm_state->global_invisible_window)
						{
								XConvertSelection(linux_wm_state->display, linux_wm_state->clipboard, linux_wm_state->utf8_string, linux_wm_state->clipboard, linux_wm_state->global_invisible_window, CurrentTime);
						}
						}
				}break;

				case SelectionRequest:
				{
					XSelectionRequestEvent *req = &evt.xselectionrequest;
					Atom targets = linux_wm_state->targets;
					Atom utf8_string = linux_wm_state->utf8_string;
					Atom dst_property = req->property == None ? req->target : req->property;
	
	
					if (req->target == targets)
					{
						Atom formats[] =
						{
							linux_wm_state->utf8_string,
							XA_STRING,
						};
						XChangeProperty(req->display, req->requestor, req->property, XA_ATOM, 32, PropModeReplace, (U8 *)formats, ArrayCount(formats));
					}
					else if (req->target == utf8_string || req->target == XA_STRING)
					{
						XChangeProperty(req->display, req->requestor, req->property, req->target, 8, PropModeReplace, linux_wm_state->clipboard_text.str, linux_wm_state->clipboard_text.size);
					}
	
	
					Evt response;
					MemoryZeroStruct(&response);
					response.type = SelectionNotify;
					response.xselection.display		= req->display;
					response.xselection.requestor = req->requestor;
					response.xselection.selection = req->selection;
					response.xselection.target 		= req->target;
					response.xselection.time			= req->time;
					response.xselection.property	= dst_property;
					XSendEvent(req->display, req->requestor, 1, 0, &response);
					XFlush(req->display);
	
					try_again = 1;
				} break;
				case SelectionNotify:
				{
					// Unpack property
					Atom type = 0;
					S32 fmt = 0;
					U64 num_items = 0;
					U64 bytes_left = 0;
					U8 *data = 0;
					S32 result = XGetWindowProperty(linux_wm_state->display,
																					linux_wm_state->global_invisible_window,
																					linux_wm_state->clipboard,
																					0, MB(256), 0,
																					linux_wm_state->utf8_string,
																					&type, &fmt, &num_items, &bytes_left, &data
					);
	
					if (result == Succes && fmt == 8)
					{
						arena_clear(linux_wm_state->clipboard_arena);
						XFree(data);
						XDeleteProperty(linux_wm_state->display, linux_wm_state->global_invisible_window, linux_wm_state->clipboard);
					}
	
					try_again = 1;
				} break;

				case KeyPress:
				case KeyRelease:
				{
	
					WM_Modifiers modifiers = 0;
					if (evt.xkey.state & ShiftMask)		{ modifiers |= WM_Modifier_Shift; }
					if (evt.xkey.state & ControlMask)	{ modifiers |= WM_Modifier_Ctrl;  }
					if (evt.xkey.state & Mod1Mask)			{ modifiers |= WM_Modifier_Alt;   }
	
					LINUX_WM_Window *window = linux_window_from_x11window(evt.xkey.window);
					KeySym keysym = 0;
					U8 text[256] = {0};
					U64 text_size = Xutf8LookupString(window->xic, &evt.xkey, (char *)text, sizeof(text), &keysym, 0);
	
					// map keysym -> WM_Key
	
					B32 is_right_sided = 0;
					WM_Key key = linux_wm_key_from_keysym(keysym, &is_right_sided);
	
					if (evt.type == KeyPress)
					{
					linux_wm_state->modifier_state |= modifiers;
					linux_wm_state->key_down_state[key/64] |= (1ll<<(key%64));
					}
					else
					{
					linux_wm_state->modifier_state &= ~modifiers;
					linux_wm_state->key_down_state[key/64] &= ~(1ull<<(key%64));
					}
	
					if (evt.type == KeyPress && text_size != 0)
					{
						for (U64 off = 0; off < text_size;)
						{
								UnicodeDecode decode = utf8_decode(text+off, text_size-off);
								if (decode.codepoint != 0 && decode.codepoint != 127 && decode.codepoint >= 32)
								{
								WM_Event *e = wm_event_list_push_new(arena, &events, WM_EventKind_Text);
								e->window.u64[0] = (U64)window;
								e->character = decode.codepoint;
								}
								if (decode.inc == 0) { break; }
								off += decode.inc;
						}
					}

					{
						WM_Event *e = wm_event_list_push_new(arena, &events, evt.type == KeyPress ? WM_EventKind_Press : WM_EventKind_Release);
						e->window.u64[0] = (U64)window;
						e->modifiers = modifiers;
						e->key = key;
						e->right_sided = is_right_sided;
					}

				} break;

				case ButtonPress:
				case ButtonRelease:
				{
					// TODO
				} break;

				case MotionNotify:
				{
					// TODO
				} break;

				case FocusIn:
				{
				} break;

				case FocusOut:
				{
				} break;

				case ConfigureNotify:
				{
					LINUX_WM_Window *window = linux_window_from_x11window(evt.xconfigure.window);
					if (!window->resize_draw)
					{
						window->last_synced_rect = r2f32p((F32)evt.xconfigure.x, (F32)evt.xconfigure.y, (F32)evt.xconfigure.x + (F32)evt.xconfigure.width, (F32)evt.xconfigure.y + (F32)evt.xconfigure.height);
					}
				} break;

				case Expose:
				{
					LINUX_WM_Window *window = linux_window_from_x11window(evt.xexpose.window);
					if (XPending(linux_wm_state->display) == 0)
					{
						window->resize_draw = window->waiting_for_resiz;
						update();
						window->resize_draw = 0;


						if (window->waiting_for_resize)
						{
							XSyncValue sync_value;
							XSyncIntsToValue(&sync_value, window->counter_value & 0xffffffffu, (int)((window->counter_value & ‎0xffffffff00000000ull) >> 32));
							XSyncSetCounter(linux_wm_state->display, window->counter_xid, sync_value);
							XFlush(linux_wm_state->display);
						}
					}
				} break;

				case ClientMessage:
				{
					// TODO
				} break;
			}
		}

		if (!try_again && (events.count > 0 || (wait == 0 && events.count == 0))) { break; }
	}
	return events;
}

internal WM_Modifiers
wm_get_modifiers(void)
{
	WM_Modifiers mods = linux_wm_state->modifier_state;
	return mods;
}

internal B32
wm_key_is_down(WM_Key key)
{
	B32 result = !!(linux_wm_state->key_down_state[key/64] & (1ull<<(key%64)));
	return result;
}

internal Vec2F32
wm_mouse_from_window(WM_Window window)
{
	return V2(0.0f, 0.0f);
}
