/* Virtual calls that arrive through a secondary base of an object with a
 * virtual base: each adjusts `object` by the offset kept before its vtable
 * (word -3, -4, ... is the entry of the method) and goes on to the method. */
typedef unsigned int u32;
typedef int s32;

/* `object` seen as the class the method belongs to. */
#define ADJUSTED(object, entry) ((char *)(object) + (*(const s32 *const *)(object))[entry])

extern u32 DestructMainMenuScene(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DeleteMainMenuScene(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 EnterMainMenu(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 UpdateMainMenuScene(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DrawSceneControls_021dea58(void *object, u32 arg1, u32 arg2, u32 arg3);

u32 Thunk_DeleteMainMenuScene(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DeleteMainMenuScene(ADJUSTED(object, -3), arg1, arg2, arg3);
}

u32 Thunk_DrawSceneControls_021e02f8(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DrawSceneControls_021dea58(ADJUSTED(object, -8), arg1, arg2, arg3);
}

u32 Thunk_UpdateMainMenuScene(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return UpdateMainMenuScene(ADJUSTED(object, -6), arg1, arg2, arg3);
}

u32 Thunk_EnterMainMenu(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return EnterMainMenu(ADJUSTED(object, -4), arg1, arg2, arg3);
}

u32 Thunk_DestructMainMenuScene(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DestructMainMenuScene(ADJUSTED(object, -3), arg1, arg2, arg3);
}
