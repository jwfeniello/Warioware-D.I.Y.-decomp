/* Virtual calls that arrive through a secondary base of an object with a
 * virtual base: each adjusts `object` by the offset kept before its vtable
 * (word -3, -4, ... is the entry of the method) and goes on to the method. */
typedef unsigned int u32;
typedef int s32;

/* `object` seen as the class the method belongs to. */
#define ADJUSTED(object, entry) ((char *)(object) + (*(const s32 *const *)(object))[entry])

extern u32 InitGameStartup(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 UpdateGameApp(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DrawGameApp(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 StepGameApp(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DrawGameAppSelf(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DeleteGameApp(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DestructGameApp(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DestructBootScene(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DeleteBootScene(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 StartBootScene(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 UpdateBootScene(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DrawBootScene(void *object, u32 arg1, u32 arg2, u32 arg3);

u32 Thunk_DeleteGameApp(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DeleteGameApp(ADJUSTED(object, -3), arg1, arg2, arg3);
}

u32 Thunk_DrawGameApp(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DrawGameApp(ADJUSTED(object, -9), arg1, arg2, arg3);
}

u32 Thunk_DrawGameAppSelf(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DrawGameAppSelf(ADJUSTED(object, -8), arg1, arg2, arg3);
}

u32 Thunk_UpdateGameApp(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return UpdateGameApp(ADJUSTED(object, -7), arg1, arg2, arg3);
}

u32 Thunk_StepGameApp(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return StepGameApp(ADJUSTED(object, -6), arg1, arg2, arg3);
}

u32 Thunk_InitGameStartup(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return InitGameStartup(ADJUSTED(object, -4), arg1, arg2, arg3);
}

u32 Thunk_DestructGameApp(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DestructGameApp(ADJUSTED(object, -3), arg1, arg2, arg3);
}

u32 Thunk_DeleteBootScene(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DeleteBootScene(ADJUSTED(object, -3), arg1, arg2, arg3);
}

u32 Thunk_DrawBootScene(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DrawBootScene(ADJUSTED(object, -8), arg1, arg2, arg3);
}

u32 Thunk_UpdateBootScene(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return UpdateBootScene(ADJUSTED(object, -6), arg1, arg2, arg3);
}

u32 Thunk_StartBootScene(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return StartBootScene(ADJUSTED(object, -4), arg1, arg2, arg3);
}

u32 Thunk_DestructBootScene(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DestructBootScene(ADJUSTED(object, -3), arg1, arg2, arg3);
}
