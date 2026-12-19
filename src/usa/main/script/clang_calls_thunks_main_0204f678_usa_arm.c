/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define Thunk_DeleteEventScene main_0204f678_usa_virtual_thunk
#define Thunk_DrawEventScene main_0204f688_usa_virtual_thunk
#define Thunk_UpdateEventScene main_0204f698_usa_virtual_thunk
#define Thunk_LoadEventSceneSlot main_0204f6a8_usa_virtual_thunk
#define Thunk_DestructEventScene main_0204f6b8_usa_virtual_thunk
#define DestructEventScene target_0204d598
#define DeleteEventScene target_0204d67c
#define LoadEventSceneSlot target_0204d768
#define UpdateEventScene target_0204d774
#define DrawEventScene target_0204d7a0
/* NAMES END */
/* Virtual calls that arrive through a secondary base of an object with a
 * virtual base: each adjusts `object` by the offset kept before its vtable
 * (word -3, -4, ... is the entry of the method) and goes on to the method. */
typedef unsigned int u32;
typedef int s32;

/* `object` seen as the class the method belongs to. */
#define ADJUSTED(object, entry) ((char *)(object) + (*(const s32 *const *)(object))[entry])

extern u32 DestructEventScene(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DeleteEventScene(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 LoadEventSceneSlot(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 UpdateEventScene(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DrawEventScene(void *object, u32 arg1, u32 arg2, u32 arg3);

u32 Thunk_DeleteEventScene(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DeleteEventScene(ADJUSTED(object, -3), arg1, arg2, arg3);
}

u32 Thunk_DrawEventScene(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DrawEventScene(ADJUSTED(object, -8), arg1, arg2, arg3);
}

u32 Thunk_UpdateEventScene(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return UpdateEventScene(ADJUSTED(object, -6), arg1, arg2, arg3);
}

u32 Thunk_LoadEventSceneSlot(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return LoadEventSceneSlot(ADJUSTED(object, -4), arg1, arg2, arg3);
}

u32 Thunk_DestructEventScene(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DestructEventScene(ADJUSTED(object, -3), arg1, arg2, arg3);
}
