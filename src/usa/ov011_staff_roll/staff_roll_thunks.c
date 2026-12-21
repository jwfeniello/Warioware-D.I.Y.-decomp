/* Virtual calls that arrive through a secondary base of an object with a
 * virtual base: each adjusts `object` by the offset kept before its vtable
 * (word -3, -4, ... is the entry of the method) and goes on to the method. */
typedef unsigned int u32;
typedef int s32;

/* `object` seen as the class the method belongs to. */
#define ADJUSTED(object, entry) ((char *)(object) + (*(const s32 *const *)(object))[entry])

extern u32 DestructStaffRoll(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DestructStaffRollDeleting(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 StartStaffRoll(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 UpdateStaffRoll(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DrawSceneControls_021df8a0(void *object, u32 arg1, u32 arg2, u32 arg3);

u32 Thunk_DestructStaffRollDeleting(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DestructStaffRollDeleting(ADJUSTED(object, -3), arg1, arg2, arg3);
}

u32 Thunk_DrawSceneControls_021e3440(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DrawSceneControls_021df8a0(ADJUSTED(object, -8), arg1, arg2, arg3);
}

u32 Thunk_UpdateStaffRoll(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return UpdateStaffRoll(ADJUSTED(object, -6), arg1, arg2, arg3);
}

u32 Thunk_StartStaffRoll(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return StartStaffRoll(ADJUSTED(object, -4), arg1, arg2, arg3);
}

u32 Thunk_DestructStaffRoll(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DestructStaffRoll(ADJUSTED(object, -3), arg1, arg2, arg3);
}
