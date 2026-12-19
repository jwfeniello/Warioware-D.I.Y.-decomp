/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define Thunk_DestructMusicArrangeSceneDeleting ov013_021e20ec_usa_virtual_thunk
#define Thunk_DrawSceneControls_021e20fc ov013_021e20fc_usa_virtual_thunk
#define Thunk_UpdateMusicArrangementPlayback ov013_021e210c_usa_virtual_thunk
#define Thunk_EnterRecordHome ov013_021e211c_usa_virtual_thunk
#define Thunk_DestructMusicArrangeScene ov013_021e212c_usa_virtual_thunk
#define DestructMusicArrangeScene target_021de808
#define DestructMusicArrangeSceneDeleting target_021dea8c
#define EnterRecordHome target_021ded18
#define UpdateMusicArrangementPlayback target_021ded40
#define DrawSceneControls_021df020 target_021df020
/* NAMES END */
/* Virtual calls that arrive through a secondary base of an object with a
 * virtual base: each adjusts `object` by the offset kept before its vtable
 * (word -3, -4, ... is the entry of the method) and goes on to the method. */
typedef unsigned int u32;
typedef int s32;

/* `object` seen as the class the method belongs to. */
#define ADJUSTED(object, entry) ((char *)(object) + (*(const s32 *const *)(object))[entry])

extern u32 DestructMusicArrangeScene(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DestructMusicArrangeSceneDeleting(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 EnterRecordHome(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 UpdateMusicArrangementPlayback(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DrawSceneControls_021df020(void *object, u32 arg1, u32 arg2, u32 arg3);

u32 Thunk_DestructMusicArrangeSceneDeleting(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DestructMusicArrangeSceneDeleting(ADJUSTED(object, -3), arg1, arg2, arg3);
}

u32 Thunk_DrawSceneControls_021e20fc(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DrawSceneControls_021df020(ADJUSTED(object, -8), arg1, arg2, arg3);
}

u32 Thunk_UpdateMusicArrangementPlayback(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return UpdateMusicArrangementPlayback(ADJUSTED(object, -6), arg1, arg2, arg3);
}

u32 Thunk_EnterRecordHome(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return EnterRecordHome(ADJUSTED(object, -4), arg1, arg2, arg3);
}

u32 Thunk_DestructMusicArrangeScene(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DestructMusicArrangeScene(ADJUSTED(object, -3), arg1, arg2, arg3);
}
