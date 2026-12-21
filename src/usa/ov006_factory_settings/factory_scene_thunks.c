/* Virtual calls that arrive through a secondary base of an object with a
 * virtual base: each adjusts `object` by the offset kept before its vtable
 * (word -3, -4, ... is the entry of the method) and goes on to the method. */
typedef unsigned int u32;
typedef int s32;

/* `object` seen as the class the method belongs to. */
#define ADJUSTED(object, entry) ((char *)(object) + (*(const s32 *const *)(object))[entry])

extern u32 DestructFactoryScene(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DeleteFactoryScene(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 StartFactoryScene(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 UpdateFactoryScene(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DrawSceneControls_021deb18(void *object, u32 arg1, u32 arg2, u32 arg3);

u32 Thunk_DeleteFactoryScene(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DeleteFactoryScene(ADJUSTED(object, -3), arg1, arg2, arg3);
}

u32 Thunk_DrawSceneControls_021e130c(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DrawSceneControls_021deb18(ADJUSTED(object, -8), arg1, arg2, arg3);
}

u32 Thunk_UpdateFactoryScene(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return UpdateFactoryScene(ADJUSTED(object, -6), arg1, arg2, arg3);
}

u32 Thunk_StartFactoryScene(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return StartFactoryScene(ADJUSTED(object, -4), arg1, arg2, arg3);
}

u32 Thunk_DestructFactoryScene(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DestructFactoryScene(ADJUSTED(object, -3), arg1, arg2, arg3);
}
