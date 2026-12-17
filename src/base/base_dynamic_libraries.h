#ifndef BASE_DYNAMIC_LIBRARIES_H
#define BASE_DYNAMIC_LIBRARIES_H

typedef struct Library Library;
struct Library
{
  U64 u64[1];
};

//~ @per_os_impl Dynamically loaded libraries
internal Library library_open(String8 path);
internal void library_close(Library lib);
internal VoidProc *library_load_proc(Library lib, String8 name);


#endif //BASE_DYNAMIC_LIBRARIES_H
