/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define Thunk_DeleteMicrogameMaker ov012_021ea10c_usa_virtual_thunk
#define Thunk_DrawSceneControls_021ea11c ov012_021ea11c_usa_virtual_thunk
#define Thunk_UpdateMicrogameMaker ov012_021ea12c_usa_virtual_thunk
#define Thunk_StartMicrogameMaker ov012_021ea13c_usa_virtual_thunk
#define Thunk_DestructMicrogameMaker ov012_021ea14c_usa_virtual_thunk
#define DestructMicrogameMaker target_021deca4
#define DeleteMicrogameMaker target_021df2ac
#define StartMicrogameMaker target_021df8bc
#define UpdateMicrogameMaker target_021df970
#define DrawSceneControls_021dfd2c target_021dfd2c
/* NAMES END */
/* Virtual calls that arrive through a secondary base of an object with a
 * virtual base: each adjusts `object` by the offset kept before its vtable
 * (word -3, -4, ... is the entry of the method) and goes on to the method. */
typedef unsigned int u32;
typedef int s32;

/* `object` seen as the class the method belongs to. */
#define ADJUSTED(object, entry) ((char *)(object) + (*(const s32 *const *)(object))[entry])

extern u32 DestructMicrogameMaker(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DeleteMicrogameMaker(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 StartMicrogameMaker(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 UpdateMicrogameMaker(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DrawSceneControls_021dfd2c(void *object, u32 arg1, u32 arg2, u32 arg3);

u32 Thunk_DeleteMicrogameMaker(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DeleteMicrogameMaker(ADJUSTED(object, -3), arg1, arg2, arg3);
}

u32 Thunk_DrawSceneControls_021ea11c(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DrawSceneControls_021dfd2c(ADJUSTED(object, -8), arg1, arg2, arg3);
}

u32 Thunk_UpdateMicrogameMaker(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return UpdateMicrogameMaker(ADJUSTED(object, -6), arg1, arg2, arg3);
}

u32 Thunk_StartMicrogameMaker(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return StartMicrogameMaker(ADJUSTED(object, -4), arg1, arg2, arg3);
}

u32 Thunk_DestructMicrogameMaker(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DestructMicrogameMaker(ADJUSTED(object, -3), arg1, arg2, arg3);
}
