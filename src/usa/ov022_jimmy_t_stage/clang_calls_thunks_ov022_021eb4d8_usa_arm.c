/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define Thunk_DestructMicrogameRuntimeSceneDeleting_021eb4d8 ov022_021eb4d8_usa_virtual_thunk
#define Thunk_DestructMicrogameRuntimeScene_021eb4e8 ov022_021eb4e8_usa_virtual_thunk
#define Thunk_DeletingDestructJimmyTStage ov022_021eb518_usa_virtual_thunk
#define Thunk_DrawSceneControls_021eb528 ov022_021eb528_usa_virtual_thunk
#define Thunk_RunSceneControls_021eb538 ov022_021eb538_usa_virtual_thunk
#define Thunk_StartPlayScene_021eb548 ov022_021eb548_usa_virtual_thunk
#define Thunk_DestructJimmyTStage ov022_021eb558_usa_virtual_thunk
#define DestructMicrogameRuntimeScene target_021de8c8
#define DestructMicrogameRuntimeSceneDeleting target_021debd8
#define StartPlayScene target_021df1f8
#define RunSceneControls_021df210 target_021df210
#define DrawSceneControls_021df23c target_021df23c
#define DestructJimmyTStage target_021e8250
#define DeletingDestructJimmyTStage target_021e8428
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
extern u32 DestructJimmyTStage(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DeletingDestructJimmyTStage(void *object, u32 arg1, u32 arg2, u32 arg3);

u32 Thunk_DestructMicrogameRuntimeSceneDeleting_021eb4d8(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DestructMicrogameRuntimeSceneDeleting(ADJUSTED(object, -3), arg1, arg2, arg3);
}

u32 Thunk_DestructMicrogameRuntimeScene_021eb4e8(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DestructMicrogameRuntimeScene(ADJUSTED(object, -3), arg1, arg2, arg3);
}

u32 Thunk_DeletingDestructJimmyTStage(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DeletingDestructJimmyTStage(ADJUSTED(object, -3), arg1, arg2, arg3);
}

u32 Thunk_DrawSceneControls_021eb528(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DrawSceneControls_021df23c(ADJUSTED(object, -8), arg1, arg2, arg3);
}

u32 Thunk_RunSceneControls_021eb538(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return RunSceneControls_021df210(ADJUSTED(object, -6), arg1, arg2, arg3);
}

u32 Thunk_StartPlayScene_021eb548(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return StartPlayScene(ADJUSTED(object, -4), arg1, arg2, arg3);
}

u32 Thunk_DestructJimmyTStage(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DestructJimmyTStage(ADJUSTED(object, -3), arg1, arg2, arg3);
}
