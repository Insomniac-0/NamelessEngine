#ifndef OS_LINUX_WM_H
#define OS_LINUX_WM_H


//~ includes

#include <X11/Xlib.h>
#include <X11/Xatom.h>
#include <X11/cursorfont.h>
/* #include <X11/keysym.h> */
/* #include <X11/keysymdef.h> */


//~ NOTE(Insomniac): X definitions

#define _NET_WM_MOVERESIZE_SIZE_TOPLEFT      0
#define _NET_WM_MOVERESIZE_SIZE_TOP          1
#define _NET_WM_MOVERESIZE_SIZE_TOPRIGHT     2
#define _NET_WM_MOVERESIZE_SIZE_RIGHT        3
#define _NET_WM_MOVERESIZE_SIZE_BOTTOMRIGHT  4
#define _NET_WM_MOVERESIZE_SIZE_BOTTOM       5
#define _NET_WM_MOVERESIZE_SIZE_BOTTOMLEFT   6
#define _NET_WM_MOVERESIZE_SIZE_LEFT         7
#define _NET_WM_MOVERESIZE_MOVE              8   /* movement only */
#define _NET_WM_MOVERESIZE_SIZE_KEYBOARD     9   /* size via keyboard */
#define _NET_WM_MOVERESIZE_MOVE_KEYBOARD    10   /* move via keyboard */
#define _NET_WM_MOVERESIZE_CANCEL           11   /* cancel operation */


typedef struct LINUX_WM_WindowClientArea LINUX_WM_WindowClientArea;
struct LINUX_WM_WindowClientArea
{
	LINUX_WM_WindowClientArea *next;
	Range2F32 rect;
};



typedef struct LINUX_WM_Window LINUX_WM_Window;
struct LINUX_WM_Window
{
	LINUX_WM_WINDOW *next;
	LINUX_WM_WINDOW *prev;
	Window window;
	XIC xic;
	XID counter_xid;
	U64 counter_value;
	B32 resize_draw;
	Range2F32 last_synced_rect;
	B32 waiting_for_resize;
	B32 custom_border;
	F32 custom_title_bar_thickness;
	F32 custom_edge_thickness;
	LINUX_WM_WindowClientArea *first_client_area;
	LINUX_WM_WindowClientArea *last_client_area;
};

typedef struct LINUX_WM_State LINUX_WM_State;
struct LINUX_WM_State
{
	Arena *arena;
	Display *display;
	Window global_invisible_window;
	Arena *clipboard_arena;
	String8 clipboard_text;
	XIM xim;
	LINUX_WM_Window *first_window;
	LINUX_WM_Window *last_window;
	LINUX_WM_Window *free_window;
    
	Atom clipboard;
	Atom targets;
	Atom utf8_string;
	Atom wm_delete_window_atom;
	Atom wm_sync_request_atom;
	Atom wm_sync_request_counter_atom;
	B32 xfixes_present;
	S32 xfixes_selection_event_code;
	Cursor cursors[WM_Cursor_COUNT];
	WM_Cursor last_set_cursor;
	WM_SystemInfo gfx_info;
	S32 wakeup_fd;
	Visual *window_visual;
	S32 window_depth;
	Colormap window_colormap;
	LINUX_WM_WindowClientArea *free_client_area;
	S64 *icon_image_data;
	U64 icon_image_data_count;
	WM_Modifiers modifier_state;
	U64 key_down_state[(WM_Key_COUNT+63)/64];
};


// Globals

global LINUX_WM_State *linux_wm_state = 0;


// Helpers

internal LINUX_WM_Widow *linux_window_from_x11window(Window window);
internal S32 linux_moveresize_code_from_pos(LINUX_WM_Window *window, Vec2 pos, B32 *out_is_in_client_area);
internal KeySym linux_wm_keysym_from_key(WM_Key key);
internal WM_Key linux_wm_key_from_keysym(KeySym ks, B32 *out_is_right_sided);


#endif // OS_LINUX_WM_H
