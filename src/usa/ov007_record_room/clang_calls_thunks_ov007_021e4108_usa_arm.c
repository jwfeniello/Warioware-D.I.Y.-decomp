/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define Thunk_DeleteRecordPlayer ov007_021e4108_usa_virtual_thunk
#define Thunk_DrawSceneControls_021e4118 ov007_021e4118_usa_virtual_thunk
#define Thunk_UpdateRecordPlaybackScene ov007_021e4128_usa_virtual_thunk
#define Thunk_InitRecordPlayerBanks ov007_021e4138_usa_virtual_thunk
#define Thunk_DestructRecordPlayer ov007_021e4148_usa_virtual_thunk
#define DestructRecordPlayer target_021de960
#define DeleteRecordPlayer target_021debfc
#define InitRecordPlayerBanks target_021deea0
#define UpdateRecordPlaybackScene target_021def20
#define DrawSceneControls_021defc0 target_021defc0
/* NAMES END */
/* Virtual calls that arrive through a secondary base of an object with a
 * virtual base: each adjusts `object` by the offset kept before its vtable
 * (word -3, -4, ... is the entry of the method) and goes on to the method. */
typedef unsigned int u32;
typedef int s32;

/* `object` seen as the class the method belongs to. */
#define ADJUSTED(object, entry) ((char *)(object) + (*(const s32 *const *)(object))[entry])

extern u32 DestructRecordPlayer(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DeleteRecordPlayer(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 InitRecordPlayerBanks(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 UpdateRecordPlaybackScene(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DrawSceneControls_021defc0(void *object, u32 arg1, u32 arg2, u32 arg3);

u32 Thunk_DeleteRecordPlayer(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DeleteRecordPlayer(ADJUSTED(object, -3), arg1, arg2, arg3);
}

u32 Thunk_DrawSceneControls_021e4118(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DrawSceneControls_021defc0(ADJUSTED(object, -8), arg1, arg2, arg3);
}

u32 Thunk_UpdateRecordPlaybackScene(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return UpdateRecordPlaybackScene(ADJUSTED(object, -6), arg1, arg2, arg3);
}

u32 Thunk_InitRecordPlayerBanks(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return InitRecordPlayerBanks(ADJUSTED(object, -4), arg1, arg2, arg3);
}

u32 Thunk_DestructRecordPlayer(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DestructRecordPlayer(ADJUSTED(object, -3), arg1, arg2, arg3);
}
