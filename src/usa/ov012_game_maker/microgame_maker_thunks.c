/* Virtual calls that arrive through a secondary base of an object with a
 * virtual base: each adjusts `object` by the offset kept before its vtable
 * (word -3, -4, ... is the entry of the method) and goes on to the method. */
typedef unsigned int u32;
typedef int s32;

/* `object` seen as the class the method belongs to. */
#define ADJUSTED(object, entry) ((char *)(object) + (*(const s32 *const *)(object))[entry])

extern u32 DestructMicrogameMaker(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DeleteMicrogameMaker(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 StartMicrogameMaker(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 UpdateMicrogameMaker(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DrawSceneControls_021dfd2c(void *object, u32 arg1, u32 arg2, u32 arg3);

u32 Thunk_DeleteMicrogameMaker(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DeleteMicrogameMaker(ADJUSTED(object, -3), arg1, arg2, arg3);
}

u32 Thunk_DrawSceneControls_021ea11c(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DrawSceneControls_021dfd2c(ADJUSTED(object, -8), arg1, arg2, arg3);
}

u32 Thunk_UpdateMicrogameMaker(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return UpdateMicrogameMaker(ADJUSTED(object, -6), arg1, arg2, arg3);
}

u32 Thunk_StartMicrogameMaker(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return StartMicrogameMaker(ADJUSTED(object, -4), arg1, arg2, arg3);
}

u32 Thunk_DestructMicrogameMaker(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DestructMicrogameMaker(ADJUSTED(object, -3), arg1, arg2, arg3);
}
