/* Virtual calls that arrive through a secondary base of an object with a
 * virtual base: each adjusts `object` by the offset kept before its vtable
 * (word -3, -4, ... is the entry of the method) and goes on to the method. */
typedef unsigned int u32;
typedef int s32;

/* `object` seen as the class the method belongs to. */
#define ADJUSTED(object, entry) ((char *)(object) + (*(const s32 *const *)(object))[entry])

extern u32 DestructMakerMaticScene(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DestructMakerMaticSceneDeleting(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 EnterMakerMatic(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 UpdateMakerMaticFrame(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DrawSceneControls_021ded20(void *object, u32 arg1, u32 arg2, u32 arg3);

u32 Thunk_DestructMakerMaticSceneDeleting(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DestructMakerMaticSceneDeleting(ADJUSTED(object, -3), arg1, arg2, arg3);
}

u32 Thunk_DrawSceneControls_021e3758(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DrawSceneControls_021ded20(ADJUSTED(object, -8), arg1, arg2, arg3);
}

u32 Thunk_UpdateMakerMaticFrame(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return UpdateMakerMaticFrame(ADJUSTED(object, -6), arg1, arg2, arg3);
}

u32 Thunk_EnterMakerMatic(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return EnterMakerMatic(ADJUSTED(object, -4), arg1, arg2, arg3);
}

u32 Thunk_DestructMakerMaticScene(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DestructMakerMaticScene(ADJUSTED(object, -3), arg1, arg2, arg3);
}
