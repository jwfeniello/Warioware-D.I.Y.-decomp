/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define Thunk_DestructMicrogameRuntimeSceneDeleting_021ec854 ov026_021ec854_usa_virtual_thunk
#define Thunk_DestructMicrogameRuntimeScene_021ec864 ov026_021ec864_usa_virtual_thunk
#define Thunk_DeletingDestructTvStage ov026_021ec894_usa_virtual_thunk
#define Thunk_DrawSceneControls_021ec8a4 ov026_021ec8a4_usa_virtual_thunk
#define Thunk_RunSceneControls_021ec8b4 ov026_021ec8b4_usa_virtual_thunk
#define Thunk_StartPlayScene_021ec8c4 ov026_021ec8c4_usa_virtual_thunk
#define Thunk_DestructTvStage ov026_021ec8d4_usa_virtual_thunk
#define DestructMicrogameRuntimeScene target_021de8c8
#define DestructMicrogameRuntimeSceneDeleting target_021debd8
#define StartPlayScene target_021df1f8
#define RunSceneControls_021df210 target_021df210
#define DrawSceneControls_021df23c target_021df23c
#define DestructTvStage target_021e82cc
#define DeletingDestructTvStage target_021e8508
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
extern u32 DestructTvStage(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DeletingDestructTvStage(void *object, u32 arg1, u32 arg2, u32 arg3);

u32 Thunk_DestructMicrogameRuntimeSceneDeleting_021ec854(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DestructMicrogameRuntimeSceneDeleting(ADJUSTED(object, -3), arg1, arg2, arg3);
}

u32 Thunk_DestructMicrogameRuntimeScene_021ec864(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DestructMicrogameRuntimeScene(ADJUSTED(object, -3), arg1, arg2, arg3);
}

u32 Thunk_DeletingDestructTvStage(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DeletingDestructTvStage(ADJUSTED(object, -3), arg1, arg2, arg3);
}

u32 Thunk_DrawSceneControls_021ec8a4(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DrawSceneControls_021df23c(ADJUSTED(object, -8), arg1, arg2, arg3);
}

u32 Thunk_RunSceneControls_021ec8b4(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return RunSceneControls_021df210(ADJUSTED(object, -6), arg1, arg2, arg3);
}

u32 Thunk_StartPlayScene_021ec8c4(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return StartPlayScene(ADJUSTED(object, -4), arg1, arg2, arg3);
}

u32 Thunk_DestructTvStage(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DestructTvStage(ADJUSTED(object, -3), arg1, arg2, arg3);
}
