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
