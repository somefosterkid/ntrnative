#include "global.h"

#include "error_handling.h"
#include "heap.h"
#include "sprite_system.h"
#include "overlay_96_fall_sprites.h"

s32 ov96_021ED6E8(void);

Ov96FallSprites *ov96_021ED054(enum HeapID arg0, SpriteSystem *arg1, SpriteManager *arg2);

Ov96FallSprites *ov96_021ED054(enum HeapID heapID, SpriteSystem *arg1, SpriteManager *arg2) {
    Ov96FallSprites *dest;

    if (arg1 == 0) {
        GF_AssertFail();
    }
    if (arg2 == 0) {
        GF_AssertFail();
    }
    dest = Heap_Alloc(heapID, sizeof(Ov96FallSprites));
    MI_CpuFill8(dest, 0U, sizeof(Ov96FallSprites));
    dest->heapId = heapID;
    dest->spriteSystem = arg1;
    dest->spriteManager = arg2;
    dest->interval = ov96_021ED6E8();
    return dest;
}

#if defined(SDK_PORT) || defined(NONMATCHING)
void ov96_021ED09C(Ov96FallSprites *arg0);

void ov96_021ED09C(Ov96FallSprites *ptr) {
    ManagedSprite *managedSprite;
    s32 v0;
    Ov96FallEntry *v1;

    if (ptr == NULL) {
        GF_AssertFail();
    }
    v0 = 0;
    v1 = ptr->entries;
    do {
        managedSprite = v1->sprite;
        if (managedSprite != NULL) {
            Sprite_DeleteAndFreeResources(managedSprite);
            v1->sprite = NULL;
        }
        v0 += 1;
        v1++;
    } while (v0 < 0xF);
    Heap_Free(ptr);
}
#else
void ov96_021ED09C(void *arg0);

void ov96_021ED09C(void *ptr) {
    ManagedSprite *managedSprite;
    s32 v0;
    void *v1;

    if (ptr == NULL) {
        GF_AssertFail();
    }
    v0 = 0;
    v1 = ptr;
    do {
        managedSprite = *(ManagedSprite **)((u8 *)v1 + 4);
        if (managedSprite != NULL) {
            Sprite_DeleteAndFreeResources(managedSprite);
            *(ManagedSprite **)((u8 *)v1 + 4) = NULL;
        }
        v0 += 1;
        v1 += 0x18;
    } while (v0 < 0xF);
    Heap_Free(ptr);
}
#endif
