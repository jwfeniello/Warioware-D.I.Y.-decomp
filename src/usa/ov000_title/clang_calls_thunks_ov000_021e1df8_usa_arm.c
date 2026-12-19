/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define Thunk_DeleteTitleScene ov000_021e1df8_usa_virtual_thunk
#define Thunk_DrawSceneControls_021e1e08 ov000_021e1e08_usa_virtual_thunk
#define Thunk_UpdateTitleSequence ov000_021e1e18_usa_virtual_thunk
#define Thunk_EnterTitleScene ov000_021e1e28_usa_virtual_thunk
#define Thunk_DestructTitleScene ov000_021e1e38_usa_virtual_thunk
#define DestructTitleScene target_021de6a4
#define DeleteTitleScene target_021de7dc
#define EnterTitleScene target_021de91c
#define UpdateTitleSequence target_021de96c
#define DrawSceneControls_021e0840 target_021e0840
/* NAMES END */
/* Virtual calls that arrive through a secondary base of an object with a
 * virtual base: each adjusts `object` by the offset kept before its vtable
 * (word -3, -4, ... is the entry of the method) and goes on to the method. */
typedef unsigned int u32;
typedef int s32;

/* `object` seen as the class the method belongs to. */
#define ADJUSTED(object, entry) ((char *)(object) + (*(const s32 *const *)(object))[entry])

extern u32 DestructTitleScene(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DeleteTitleScene(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 EnterTitleScene(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 UpdateTitleSequence(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DrawSceneControls_021e0840(void *object, u32 arg1, u32 arg2, u32 arg3);

u32 Thunk_DeleteTitleScene(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DeleteTitleScene(ADJUSTED(object, -3), arg1, arg2, arg3);
}

u32 Thunk_DrawSceneControls_021e1e08(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DrawSceneControls_021e0840(ADJUSTED(object, -8), arg1, arg2, arg3);
}

u32 Thunk_UpdateTitleSequence(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return UpdateTitleSequence(ADJUSTED(object, -6), arg1, arg2, arg3);
}

u32 Thunk_EnterTitleScene(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return EnterTitleScene(ADJUSTED(object, -4), arg1, arg2, arg3);
}

u32 Thunk_DestructTitleScene(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DestructTitleScene(ADJUSTED(object, -3), arg1, arg2, arg3);
}
