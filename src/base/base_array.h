#ifndef ARRAY_LIST_H
#define ARRAY_LIST_H


typedef struct PushBuffer PushBuffer;
struct PushBuffer
{
  Arena *arena;
  void *buffer;
  U64 size;
  U64 cap;
};

#define push

typedef struct DynamicArray DynamicArray;
struct DynamicArray
{
  Arena *arena;
  void *base;
  U64 count;
  U64 cap;
};


internal void

#endif // ARENA_ARRAY_H