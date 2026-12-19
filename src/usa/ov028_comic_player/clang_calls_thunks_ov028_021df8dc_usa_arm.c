/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define Thunk_DeleteComicPlayer ov028_021df8dc_usa_virtual_thunk
#define Thunk_DrawSceneControls_021df8ec ov028_021df8ec_usa_virtual_thunk
#define Thunk_UpdateComicPlayer ov028_021df8fc_usa_virtual_thunk
#define Thunk_InitSceneFadeAndResetPos ov028_021df90c_usa_virtual_thunk
#define Thunk_DestructComicPlayer ov028_021df91c_usa_virtual_thunk
#define DestructComicPlayer target_021de67c
#define DeleteComicPlayer target_021de7a8
#define InitSceneFadeAndResetPos_021de8dc target_021de8dc
#define UpdateComicPlayer target_021de934
#define DrawSceneControls_021de968 target_021de968
/* NAMES END */
/* Virtual calls that arrive through a secondary base of an object with a
 * virtual base: each adjusts `object` by the offset kept before its vtable
 * (word -3, -4, ... is the entry of the method) and goes on to the method. */
typedef unsigned int u32;
typedef int s32;

/* `object` seen as the class the method belongs to. */
#define ADJUSTED(object, entry) ((char *)(object) + (*(const s32 *const *)(object))[entry])

extern u32 DestructComicPlayer(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DeleteComicPlayer(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 InitSceneFadeAndResetPos_021de8dc(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 UpdateComicPlayer(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DrawSceneControls_021de968(void *object, u32 arg1, u32 arg2, u32 arg3);

u32 Thunk_DeleteComicPlayer(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DeleteComicPlayer(ADJUSTED(object, -3), arg1, arg2, arg3);
}

u32 Thunk_DrawSceneControls_021df8ec(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DrawSceneControls_021de968(ADJUSTED(object, -8), arg1, arg2, arg3);
}

u32 Thunk_UpdateComicPlayer(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return UpdateComicPlayer(ADJUSTED(object, -6), arg1, arg2, arg3);
}

u32 Thunk_InitSceneFadeAndResetPos(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return InitSceneFadeAndResetPos_021de8dc(ADJUSTED(object, -4), arg1, arg2, arg3);
}

u32 Thunk_DestructComicPlayer(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DestructComicPlayer(ADJUSTED(object, -3), arg1, arg2, arg3);
}
