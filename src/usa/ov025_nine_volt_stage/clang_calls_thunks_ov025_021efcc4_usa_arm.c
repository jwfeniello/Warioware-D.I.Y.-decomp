/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define Thunk_DestructMicrogameRuntimeSceneDeleting_021efcc4 ov025_021efcc4_usa_virtual_thunk
#define Thunk_DestructMicrogameRuntimeScene_021efcd4 ov025_021efcd4_usa_virtual_thunk
#define Thunk_DeletingDestructNineVoltStage ov025_021efd04_usa_virtual_thunk
#define Thunk_DrawSceneControls_021efd14 ov025_021efd14_usa_virtual_thunk
#define Thunk_RunSceneControls_021efd24 ov025_021efd24_usa_virtual_thunk
#define Thunk_StartPlayScene_021efd34 ov025_021efd34_usa_virtual_thunk
#define Thunk_DestructNineVoltStage ov025_021efd44_usa_virtual_thunk
#define DestructMicrogameRuntimeScene target_021de8c8
#define DestructMicrogameRuntimeSceneDeleting target_021debd8
#define StartPlayScene target_021df1f8
#define RunSceneControls_021df210 target_021df210
#define DrawSceneControls_021df23c target_021df23c
#define DestructNineVoltStage target_021e846c
#define DeletingDestructNineVoltStage target_021e8864
/* NAMES END */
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
extern u32 RunSceneControls_021df210(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DrawSceneControls_021df23c(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DestructNineVoltStage(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DeletingDestructNineVoltStage(void *object, u32 arg1, u32 arg2, u32 arg3);

u32 Thunk_DestructMicrogameRuntimeSceneDeleting_021efcc4(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DestructMicrogameRuntimeSceneDeleting(ADJUSTED(object, -3), arg1, arg2, arg3);
}

u32 Thunk_DestructMicrogameRuntimeScene_021efcd4(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DestructMicrogameRuntimeScene(ADJUSTED(object, -3), arg1, arg2, arg3);
}

u32 Thunk_DeletingDestructNineVoltStage(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DeletingDestructNineVoltStage(ADJUSTED(object, -3), arg1, arg2, arg3);
}

u32 Thunk_DrawSceneControls_021efd14(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DrawSceneControls_021df23c(ADJUSTED(object, -8), arg1, arg2, arg3);
}

u32 Thunk_RunSceneControls_021efd24(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return RunSceneControls_021df210(ADJUSTED(object, -6), arg1, arg2, arg3);
}

u32 Thunk_StartPlayScene_021efd34(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return StartPlayScene(ADJUSTED(object, -4), arg1, arg2, arg3);
}

u32 Thunk_DestructNineVoltStage(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DestructNineVoltStage(ADJUSTED(object, -3), arg1, arg2, arg3);
}
