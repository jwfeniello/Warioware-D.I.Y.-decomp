/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define Thunk_DeleteMessageBoard ov009_021e0ef0_usa_virtual_thunk
#define Thunk_DrawMessageBoard ov009_021e0f00_usa_virtual_thunk
#define Thunk_UpdateMessageBoard ov009_021e0f10_usa_virtual_thunk
#define Thunk_StartMessageBoard ov009_021e0f20_usa_virtual_thunk
#define Thunk_DestructMessageBoard ov009_021e0f30_usa_virtual_thunk
#define DestructMessageBoard target_021de704
#define DeleteMessageBoard target_021de85c
#define StartMessageBoard target_021de9bc
#define UpdateMessageBoard target_021de9fc
#define DrawMessageBoard target_021deafc
/* NAMES END */
/* Virtual calls that arrive through a secondary base of an object with a
 * virtual base: each adjusts `object` by the offset kept before its vtable
 * (word -3, -4, ... is the entry of the method) and goes on to the method. */
typedef unsigned int u32;
typedef int s32;

/* `object` seen as the class the method belongs to. */
#define ADJUSTED(object, entry) ((char *)(object) + (*(const s32 *const *)(object))[entry])

extern u32 DestructMessageBoard(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DeleteMessageBoard(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 StartMessageBoard(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 UpdateMessageBoard(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DrawMessageBoard(void *object, u32 arg1, u32 arg2, u32 arg3);

u32 Thunk_DeleteMessageBoard(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DeleteMessageBoard(ADJUSTED(object, -3), arg1, arg2, arg3);
}

u32 Thunk_DrawMessageBoard(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DrawMessageBoard(ADJUSTED(object, -8), arg1, arg2, arg3);
}

u32 Thunk_UpdateMessageBoard(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return UpdateMessageBoard(ADJUSTED(object, -6), arg1, arg2, arg3);
}

u32 Thunk_StartMessageBoard(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return StartMessageBoard(ADJUSTED(object, -4), arg1, arg2, arg3);
}

u32 Thunk_DestructMessageBoard(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DestructMessageBoard(ADJUSTED(object, -3), arg1, arg2, arg3);
}
