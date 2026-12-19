/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define Thunk_DeleteMainMenuScene ov001_021e02e8_usa_virtual_thunk
#define Thunk_DrawSceneControls_021e02f8 ov001_021e02f8_usa_virtual_thunk
#define Thunk_UpdateMainMenuScene ov001_021e0308_usa_virtual_thunk
#define Thunk_EnterMainMenu ov001_021e0318_usa_virtual_thunk
#define Thunk_DestructMainMenuScene ov001_021e0328_usa_virtual_thunk
#define DestructMainMenuScene target_021de6d8
#define DeleteMainMenuScene target_021de844
#define EnterMainMenu target_021de9b8
#define UpdateMainMenuScene target_021dea00
#define DrawSceneControls_021dea58 target_021dea58
/* NAMES END */
/* Virtual calls that arrive through a secondary base of an object with a
 * virtual base: each adjusts `object` by the offset kept before its vtable
 * (word -3, -4, ... is the entry of the method) and goes on to the method. */
typedef unsigned int u32;
typedef int s32;

/* `object` seen as the class the method belongs to. */
#define ADJUSTED(object, entry) ((char *)(object) + (*(const s32 *const *)(object))[entry])

extern u32 DestructMainMenuScene(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DeleteMainMenuScene(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 EnterMainMenu(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 UpdateMainMenuScene(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DrawSceneControls_021dea58(void *object, u32 arg1, u32 arg2, u32 arg3);

u32 Thunk_DeleteMainMenuScene(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DeleteMainMenuScene(ADJUSTED(object, -3), arg1, arg2, arg3);
}

u32 Thunk_DrawSceneControls_021e02f8(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DrawSceneControls_021dea58(ADJUSTED(object, -8), arg1, arg2, arg3);
}

u32 Thunk_UpdateMainMenuScene(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return UpdateMainMenuScene(ADJUSTED(object, -6), arg1, arg2, arg3);
}

u32 Thunk_EnterMainMenu(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return EnterMainMenu(ADJUSTED(object, -4), arg1, arg2, arg3);
}

u32 Thunk_DestructMainMenuScene(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DestructMainMenuScene(ADJUSTED(object, -3), arg1, arg2, arg3);
}
