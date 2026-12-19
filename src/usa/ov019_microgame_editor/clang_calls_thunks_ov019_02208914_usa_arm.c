/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define Thunk_DeletingDestructMicrogameEditorScene ov019_02208914_usa_virtual_thunk
#define Thunk_DrawSceneControls_02208924 ov019_02208924_usa_virtual_thunk
#define Thunk_UpdateMicrogameEditorFrame ov019_02208934_usa_virtual_thunk
#define Thunk_ExitEditorSceneAndCommitSave ov019_02208944_usa_virtual_thunk
#define Thunk_DestructMicrogameEditorScene ov019_02208954_usa_virtual_thunk
#define DestructMicrogameEditorScene_021df03c target_021df03c
#define DeletingDestructMicrogameEditorScene_021df938 target_021df938
#define ExitEditorSceneAndCommitSave_021e031c target_021e031c
#define UpdateMicrogameEditorFrame target_021e03a4
#define DrawSceneControls_021e06b4 target_021e06b4
/* NAMES END */
/* Virtual calls that arrive through a secondary base of an object with a
 * virtual base: each adjusts `object` by the offset kept before its vtable
 * (word -3, -4, ... is the entry of the method) and goes on to the method. */
typedef unsigned int u32;
typedef int s32;

/* `object` seen as the class the method belongs to. */
#define ADJUSTED(object, entry) ((char *)(object) + (*(const s32 *const *)(object))[entry])

extern u32 DestructMicrogameEditorScene_021df03c(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DeletingDestructMicrogameEditorScene_021df938(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 ExitEditorSceneAndCommitSave_021e031c(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 UpdateMicrogameEditorFrame(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DrawSceneControls_021e06b4(void *object, u32 arg1, u32 arg2, u32 arg3);

u32 Thunk_DeletingDestructMicrogameEditorScene(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DeletingDestructMicrogameEditorScene_021df938(ADJUSTED(object, -3), arg1, arg2, arg3);
}

u32 Thunk_DrawSceneControls_02208924(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DrawSceneControls_021e06b4(ADJUSTED(object, -8), arg1, arg2, arg3);
}

u32 Thunk_UpdateMicrogameEditorFrame(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return UpdateMicrogameEditorFrame(ADJUSTED(object, -6), arg1, arg2, arg3);
}

u32 Thunk_ExitEditorSceneAndCommitSave(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return ExitEditorSceneAndCommitSave_021e031c(ADJUSTED(object, -4), arg1, arg2, arg3);
}

u32 Thunk_DestructMicrogameEditorScene(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DestructMicrogameEditorScene_021df03c(ADJUSTED(object, -3), arg1, arg2, arg3);
}
