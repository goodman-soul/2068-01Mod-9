#ifndef BUFFER_OBJ_H
#define BUFFER_OBJ_H

#include <stddef.h>

typedef struct BufferObj BufferObj;

#define BUFOBJ_CLONE   0
#define BUFOBJ_DESTROY 1
#define BUFOBJ_PRINT   2
#define BUFOBJ_VTABLE_SIZE 3

typedef BufferObj* (*BufObj_Clone_Fn)(BufferObj*);
typedef void       (*BufObj_Destroy_Fn)(BufferObj*);
typedef void       (*BufObj_Print_Fn)(BufferObj*);

struct BufferObj {
    char*  data;
    size_t size;
    char   name[32];
    void (*vtable[BUFOBJ_VTABLE_SIZE])(void*);
};

BufferObj* BufferObj_New(const char* name, const char* data, size_t size);
BufferObj* BufferObj_Clone(BufferObj* self);
void       BufferObj_Transfer(BufferObj* src, BufferObj* dst);
void       BufferObj_Destroy(BufferObj* self);
void       BufferObj_Print(BufferObj* self);
int        BufferObj_IsValid(BufferObj* self);

#endif
