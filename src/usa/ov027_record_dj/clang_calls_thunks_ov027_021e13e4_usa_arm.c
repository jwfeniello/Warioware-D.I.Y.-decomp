/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define Thunk_DeleteRecordDj ov027_021e13e4_usa_virtual_thunk
#define Thunk_DrawSceneControls_021e13f4 ov027_021e13f4_usa_virtual_thunk
#define Thunk_UpdateRecordDj ov027_021e1404_usa_virtual_thunk
#define Thunk_StartRecordDj ov027_021e1414_usa_virtual_thunk
#define Thunk_DestructRecordDj ov027_021e1424_usa_virtual_thunk
#define DestructRecordDj target_021de7ac
#define DeleteRecordDj target_021de98c
#define StartRecordDj target_021deb74
#define UpdateRecordDj target_021debac
#define DrawSceneControls_021decb4 target_021decb4
/* NAMES END */
/* Virtual calls that arrive through a secondary base of an object with a
 * virtual base: each adjusts `object` by the offset kept before its vtable
 * (word -3, -4, ... is the entry of the method) and goes on to the method. */
typedef unsigned int u32;
typedef int s32;

/* `object` seen as the class the method belongs to. */
#define ADJUSTED(object, entry) ((char *)(object) + (*(const s32 *const *)(object))[entry])

extern u32 DestructRecordDj(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DeleteRecordDj(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 StartRecordDj(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 UpdateRecordDj(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DrawSceneControls_021decb4(void *object, u32 arg1, u32 arg2, u32 arg3);

u32 Thunk_DeleteRecordDj(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DeleteRecordDj(ADJUSTED(object, -3), arg1, arg2, arg3);
}

u32 Thunk_DrawSceneControls_021e13f4(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DrawSceneControls_021decb4(ADJUSTED(object, -8), arg1, arg2, arg3);
}

u32 Thunk_UpdateRecordDj(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return UpdateRecordDj(ADJUSTED(object, -6), arg1, arg2, arg3);
}

u32 Thunk_StartRecordDj(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return StartRecordDj(ADJUSTED(object, -4), arg1, arg2, arg3);
}

u32 Thunk_DestructRecordDj(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DestructRecordDj(ADJUSTED(object, -3), arg1, arg2, arg3);
}
