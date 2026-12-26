/* Virtual calls that arrive through a secondary base of an object with a
 * virtual base: each adjusts `object` by the offset kept before its vtable
 * (word -3, -4, ... is the entry of the method) and goes on to the method. */
typedef unsigned int u32;
typedef int s32;

/* `object` seen as the class the method belongs to. */
#define ADJUSTED(object, entry) ((char *)(object) + (*(const s32 *const *)(object))[entry])

extern u32 DestructMicrogameEditorScene(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DeletingDestructMicrogameEditorScene(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 ExitEditorSceneAndCommitSave(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 UpdateMicrogameEditorFrame(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DrawMicrogameEditorControls(void *object, u32 arg1, u32 arg2, u32 arg3);

u32 Thunk_DeletingDestructMicrogameEditorScene(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DeletingDestructMicrogameEditorScene(ADJUSTED(object, -3), arg1, arg2, arg3);
}

u32 Thunk_DrawMicrogameEditorControls(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DrawMicrogameEditorControls(ADJUSTED(object, -8), arg1, arg2, arg3);
}

u32 Thunk_UpdateMicrogameEditorFrame(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return UpdateMicrogameEditorFrame(ADJUSTED(object, -6), arg1, arg2, arg3);
}

u32 Thunk_ExitEditorSceneAndCommitSave(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return ExitEditorSceneAndCommitSave(ADJUSTED(object, -4), arg1, arg2, arg3);
}

u32 Thunk_DestructMicrogameEditorScene(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DestructMicrogameEditorScene(ADJUSTED(object, -3), arg1, arg2, arg3);
}
