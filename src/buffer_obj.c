#include "buffer_obj.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static BufferObj* clone_impl(BufferObj* self) {
    return BufferObj_Clone(self);
}

static void destroy_impl(BufferObj* self) {
    BufferObj_Destroy(self);
}

static void print_impl(BufferObj* self) {
    BufferObj_Print(self);
}

BufferObj* BufferObj_New(const char* name, const char* data, size_t size) {
    BufferObj* self = (BufferObj*)malloc(sizeof(BufferObj));
    if (!self) return NULL;

    strncpy(self->name, name, sizeof(self->name) - 1);
    self->name[sizeof(self->name) - 1] = '\0';
    self->size = size;

    if (size > 0 && data) {
        self->data = (char*)malloc(size);
        if (!self->data) {
            free(self);
            return NULL;
        }
        memcpy(self->data, data, size);
    } else {
        self->data = NULL;
        self->size = 0;
    }

    self->vtable[BUFOBJ_CLONE]   = (void (*)(void*))clone_impl;
    self->vtable[BUFOBJ_DESTROY] = (void (*)(void*))destroy_impl;
    self->vtable[BUFOBJ_PRINT]   = (void (*)(void*))print_impl;

    return self;
}

BufferObj* BufferObj_Clone(BufferObj* self) {
    if (!self) return NULL;
    return BufferObj_New(self->name, self->data, self->size);
}

void BufferObj_Transfer(BufferObj* src, BufferObj* dst) {
    if (!src || !dst) return;

    if (dst->data) {
        free(dst->data);
        dst->data = NULL;
    }

    strncpy(dst->name, src->name, sizeof(dst->name) - 1);
    dst->name[sizeof(dst->name) - 1] = '\0';
    dst->size = src->size;
    dst->data = src->data;

    src->data = NULL;
    src->size = 0;
    src->name[0] = '\0';

    dst->vtable[BUFOBJ_CLONE]   = (void (*)(void*))clone_impl;
    dst->vtable[BUFOBJ_DESTROY] = (void (*)(void*))destroy_impl;
    dst->vtable[BUFOBJ_PRINT]   = (void (*)(void*))print_impl;
}

void BufferObj_Destroy(BufferObj* self) {
    if (!self) return;
    if (self->data) {
        free(self->data);
        self->data = NULL;
    }
    self->size = 0;
    free(self);
}

void BufferObj_Print(BufferObj* self) {
    if (!self) {
        printf("  [null]\n");
        return;
    }
    if (self->data && self->size > 0) {
        printf("  \"%s\" | 缓冲区: %zu 字节, 内容: \"%.*s\"\n",
               self->name, self->size, (int)self->size, self->data);
    } else {
        printf("  \"%s\" | 缓冲区: 已转移 (空)\n", self->name[0] ? self->name : "(无名)");
    }
}

int BufferObj_IsValid(BufferObj* self) {
    if (!self) return 0;
    return self->data != NULL && self->size > 0;
}
