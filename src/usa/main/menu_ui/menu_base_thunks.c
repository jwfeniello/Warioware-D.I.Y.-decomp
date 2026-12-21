/* Virtual calls that arrive through a secondary base of an object with a
 * virtual base: each adjusts `object` by the offset kept before its vtable
 * (word -3, -4, ... is the entry of the method) and goes on to the method. */
typedef unsigned int u32;
typedef int s32;

/* `object` seen as the class the method belongs to. */
#define ADJUSTED(object, entry) ((char *)(object) + (*(const s32 *const *)(object))[entry])

extern u32 DestructMenuBase(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DeleteMenuBase(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 StartSceneBase(void *object, u32 arg1, u32 arg2, u32 arg3);

u32 Thunk_DeleteMenuBase(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DeleteMenuBase(ADJUSTED(object, -3), arg1, arg2, arg3);
}

u32 Thunk_StartSceneBase(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return StartSceneBase(ADJUSTED(object, -4), arg1, arg2, arg3);
}

u32 Thunk_DestructMenuBase(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DestructMenuBase(ADJUSTED(object, -3), arg1, arg2, arg3);
}
