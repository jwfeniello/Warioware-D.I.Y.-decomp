/* Virtual calls that arrive through a secondary base of an object with a
 * virtual base: each adjusts `object` by the offset kept before its vtable
 * (word -3, -4, ... is the entry of the method) and goes on to the method. */
typedef unsigned int u32;
typedef int s32;

/* `object` seen as the class the method belongs to. */
#define ADJUSTED(object, entry) ((char *)(object) + (*(const s32 *const *)(object))[entry])

extern u32 DestructComicPlayer(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DeleteComicPlayer(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 InitSceneFadeAndResetPos_021de8dc(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 UpdateComicPlayer(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DrawSceneControls_021de968(void *object, u32 arg1, u32 arg2, u32 arg3);

u32 Thunk_DeleteComicPlayer(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DeleteComicPlayer(ADJUSTED(object, -3), arg1, arg2, arg3);
}

u32 Thunk_DrawSceneControls_021df8ec(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DrawSceneControls_021de968(ADJUSTED(object, -8), arg1, arg2, arg3);
}

u32 Thunk_UpdateComicPlayer(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return UpdateComicPlayer(ADJUSTED(object, -6), arg1, arg2, arg3);
}

u32 Thunk_InitSceneFadeAndResetPos(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return InitSceneFadeAndResetPos_021de8dc(ADJUSTED(object, -4), arg1, arg2, arg3);
}

u32 Thunk_DestructComicPlayer(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DestructComicPlayer(ADJUSTED(object, -3), arg1, arg2, arg3);
}
