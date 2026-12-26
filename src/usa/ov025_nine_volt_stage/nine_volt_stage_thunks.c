/* Virtual calls that arrive through a secondary base of an object with a
 * virtual base: each adjusts `object` by the offset kept before its vtable
 * (word -3, -4, ... is the entry of the method) and goes on to the method. */
typedef unsigned int u32;
typedef int s32;

/* `object` seen as the class the method belongs to. */
#define ADJUSTED(object, entry) ((char *)(object) + (*(const s32 *const *)(object))[entry])

extern u32 DestructMicrogameRuntimeScene(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DestructMicrogameRuntimeSceneDeleting(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 StartPlayScene(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 RunMicrogamePlayControls(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DrawMicrogamePlayControls(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DestructNineVoltStage(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DeletingDestructNineVoltStage(void *object, u32 arg1, u32 arg2, u32 arg3);

u32 Thunk_DestructMicrogameRuntimeSceneDeleting_ov025(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DestructMicrogameRuntimeSceneDeleting(ADJUSTED(object, -3), arg1, arg2, arg3);
}

u32 Thunk_DestructMicrogameRuntimeScene_ov025(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DestructMicrogameRuntimeScene(ADJUSTED(object, -3), arg1, arg2, arg3);
}

u32 Thunk_DeletingDestructNineVoltStage(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DeletingDestructNineVoltStage(ADJUSTED(object, -3), arg1, arg2, arg3);
}

u32 Thunk_DrawMicrogamePlayControls_ov025(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DrawMicrogamePlayControls(ADJUSTED(object, -8), arg1, arg2, arg3);
}

u32 Thunk_RunMicrogamePlayControls_ov025(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return RunMicrogamePlayControls(ADJUSTED(object, -6), arg1, arg2, arg3);
}

u32 Thunk_StartPlayScene_ov025(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return StartPlayScene(ADJUSTED(object, -4), arg1, arg2, arg3);
}

u32 Thunk_DestructNineVoltStage(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DestructNineVoltStage(ADJUSTED(object, -3), arg1, arg2, arg3);
}
