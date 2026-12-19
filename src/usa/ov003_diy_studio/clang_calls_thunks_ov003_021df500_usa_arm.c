/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define Thunk_DeleteStudioScene ov003_021df500_usa_virtual_thunk
#define Thunk_DrawSceneControls_021df510 ov003_021df510_usa_virtual_thunk
#define Thunk_UpdateStudioScene ov003_021df520_usa_virtual_thunk
#define Thunk_EnterStudio ov003_021df530_usa_virtual_thunk
#define Thunk_DestructStudioScene ov003_021df540_usa_virtual_thunk
#define DestructStudioScene target_021de5d8
#define DeleteStudioScene target_021de694
#define EnterStudio target_021de758
#define UpdateStudioScene target_021de780
#define DrawSceneControls_021de7b8 target_021de7b8
/* NAMES END */
/* Virtual calls that arrive through a secondary base of an object with a
 * virtual base: each adjusts `object` by the offset kept before its vtable
 * (word -3, -4, ... is the entry of the method) and goes on to the method. */
typedef unsigned int u32;
typedef int s32;

/* `object` seen as the class the method belongs to. */
#define ADJUSTED(object, entry) ((char *)(object) + (*(const s32 *const *)(object))[entry])

extern u32 DestructStudioScene(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DeleteStudioScene(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 EnterStudio(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 UpdateStudioScene(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DrawSceneControls_021de7b8(void *object, u32 arg1, u32 arg2, u32 arg3);

u32 Thunk_DeleteStudioScene(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DeleteStudioScene(ADJUSTED(object, -3), arg1, arg2, arg3);
}

u32 Thunk_DrawSceneControls_021df510(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DrawSceneControls_021de7b8(ADJUSTED(object, -8), arg1, arg2, arg3);
}

u32 Thunk_UpdateStudioScene(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return UpdateStudioScene(ADJUSTED(object, -6), arg1, arg2, arg3);
}

u32 Thunk_EnterStudio(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return EnterStudio(ADJUSTED(object, -4), arg1, arg2, arg3);
}

u32 Thunk_DestructStudioScene(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DestructStudioScene(ADJUSTED(object, -3), arg1, arg2, arg3);
}
