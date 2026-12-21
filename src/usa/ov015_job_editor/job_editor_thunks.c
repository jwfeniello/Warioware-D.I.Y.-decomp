/* Virtual calls that arrive through a secondary base of an object with a
 * virtual base: each adjusts `object` by the offset kept before its vtable
 * (word -3, -4, ... is the entry of the method) and goes on to the method. */
typedef unsigned int u32;
typedef int s32;

/* `object` seen as the class the method belongs to. */
#define ADJUSTED(object, entry) ((char *)(object) + (*(const s32 *const *)(object))[entry])

extern u32 DestructJobEditor(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DestructJobEditorDeleting(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 InitializeJobEditor(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 UpdateJobEditor(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DrawSceneControls_021dedd0(void *object, u32 arg1, u32 arg2, u32 arg3);

u32 Thunk_DestructJobEditorDeleting(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DestructJobEditorDeleting(ADJUSTED(object, -3), arg1, arg2, arg3);
}

u32 Thunk_DrawSceneControls_021e1a80(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DrawSceneControls_021dedd0(ADJUSTED(object, -8), arg1, arg2, arg3);
}

u32 Thunk_UpdateJobEditor(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return UpdateJobEditor(ADJUSTED(object, -6), arg1, arg2, arg3);
}

u32 Thunk_InitializeJobEditor(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return InitializeJobEditor(ADJUSTED(object, -4), arg1, arg2, arg3);
}

u32 Thunk_DestructJobEditor(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DestructJobEditor(ADJUSTED(object, -3), arg1, arg2, arg3);
}
