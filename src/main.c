#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "shape.h"
#include "circle.h"
#include "buffer_obj.h"

static void print_separator(const char* title) {
    printf("\n══════════════════════════════════════════════\n");
    printf("  %s\n", title);
    printf("══════════════════════════════════════════════\n");
}

int main() {
    printf("╔══════════════════════════════════════════════╗\n");
    printf("║   C语言实现C++类封装 & 克隆/所有权转移演示   ║\n");
    printf("╚══════════════════════════════════════════════╝\n");

    print_separator("[1] 基类 Shape 测试");
    Shape s;
    Shape_Init(&s, 10, 20);
    Shape_Draw(&s);
    printf("面积: %.2f\n", Shape_Area(&s));

    print_separator("[2] 派生类 Circle 测试 (多态)");
    Circle c;
    Circle_Init(&c, 5, 5, 10);
    Shape* poly = (Shape*)&c;
    printf("通过 Shape* 调用方法 (多态性检查):\n");
    Shape_Draw(poly);
    printf("面积: %.2f (预期值 ~314.16)\n", Shape_Area(poly));

    print_separator("[3] 克隆 (Clone) — 深拷贝演示");
    printf("创建原始对象 original:\n");
    const char* payload = "Hello, Clone World!";
    BufferObj* original = BufferObj_New("original", payload, strlen(payload));
    BufferObj_Print(original);

    printf("\n通过虚表调用 Clone 生成副本 cloned:\n");
    BufObj_Clone_Fn clone_fn = (BufObj_Clone_Fn)original->vtable[BUFOBJ_CLONE];
    BufferObj* cloned = clone_fn(original);
    BufferObj_Print(cloned);

    printf("\n修改 cloned 的缓冲区内容 (追加字符)...\n");
    const char* new_payload = "Hello, Clone World! [已修改]";
    free(cloned->data);
    cloned->data = (char*)malloc(strlen(new_payload));
    memcpy(cloned->data, new_payload, strlen(new_payload));
    cloned->size = strlen(new_payload);

    printf("修改后各对象状态:\n");
    printf("  original (应保持不变):\n");
    BufferObj_Print(original);
    printf("  cloned   (应已修改):\n");
    BufferObj_Print(cloned);

    printf("\n所有权说明: original 和 cloned 各自拥有独立的缓冲区。\n");
    printf("  → 释放责任: 需分别 Destroy original 和 cloned。\n");

    BufObj_Destroy_Fn destroy_fn;

    destroy_fn = (BufObj_Destroy_Fn)cloned->vtable[BUFOBJ_DESTROY];
    destroy_fn(cloned);
    printf("\ncloned 已销毁，original 仍可用:\n");
    BufferObj_Print(original);

    print_separator("[4] 所有权转移 (Transfer) — Move 语义演示");
    printf("创建源对象 src 和目标对象 dst:\n");
    const char* move_data = "Important Data Payload";
    BufferObj* src = BufferObj_New("src", move_data, strlen(move_data));
    BufferObj* dst = BufferObj_New("dst", "placeholder", strlen("placeholder"));

    printf("  转移前:\n");
    printf("    src:"); BufferObj_Print(src);
    printf("    dst:"); BufferObj_Print(dst);

    printf("\n执行 BufferObj_Transfer(src → dst)...\n");
    BufferObj_Transfer(src, dst);

    printf("  转移后:\n");
    printf("    src:"); BufferObj_Print(src);
    printf("    dst:"); BufferObj_Print(dst);

    printf("\n验证原对象可用状态:\n");
    printf("  src 是否有效: %s\n", BufferObj_IsValid(src) ? "是" : "否");
    printf("  dst 是否有效: %s\n", BufferObj_IsValid(dst) ? "是" : "否");
    printf("  src 可安全销毁 (data=NULL, 不会 double-free)\n");

    printf("\n重新赋值 src 以展示转移后可复用:\n");
    if (src->data) free(src->data);
    const char* reuse_data = "Reused Buffer";
    src->data = (char*)malloc(strlen(reuse_data));
    memcpy(src->data, reuse_data, strlen(reuse_data));
    src->size = strlen(reuse_data);
    strncpy(src->name, "src-reused", sizeof(src->name) - 1);
    printf("    src:"); BufferObj_Print(src);

    printf("\n所有权说明:\n");
    printf("  → 转移前: src 拥有缓冲区A, dst 拥有缓冲区B\n");
    printf("  → 转移后: src 放弃所有权 (data=NULL), dst 接管缓冲区A\n");
    printf("  → dst 原缓冲区B 在 Transfer 中自动释放\n");
    printf("  → 释放责任: 只需 Destroy dst 和 src (此时 src 有新数据)\n");

    destroy_fn = (BufObj_Destroy_Fn)src->vtable[BUFOBJ_DESTROY];
    destroy_fn(src);
    destroy_fn = (BufObj_Destroy_Fn)dst->vtable[BUFOBJ_DESTROY];
    destroy_fn(dst);

    destroy_fn = (BufObj_Destroy_Fn)original->vtable[BUFOBJ_DESTROY];
    destroy_fn(original);

    print_separator("[5] 所有权框架总结");
    printf("  规则1: BufferObj_New 返回的对象由调用方负责 Destroy\n");
    printf("  规则2: Clone 产生独立副本，调用方负责 Destroy 副本\n");
    printf("  规则3: Transfer 后 src 放弃所有权 (data=NULL, size=0)\n");
    printf("         dst 接管资源，只需 Destroy dst\n");
    printf("  规则4: 转移后 src 处于有效但空状态，可安全 Destroy 或复用\n");
    printf("  规则5: 通过虚表调用 Destroy 保证多态析构的正确性\n");
    printf("\n══════════════════════════════════════════════\n");
    printf("  所有对象已正确销毁，无内存泄漏\n");
    printf("══════════════════════════════════════════════\n");

    return 0;
}
