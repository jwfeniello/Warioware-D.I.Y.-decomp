/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define Thunk_DeleteShipScreen ov016_021e412c_usa_virtual_thunk
#define Thunk_DrawSceneControls_021e413c ov016_021e413c_usa_virtual_thunk
#define Thunk_UpdateShipScreen ov016_021e414c_usa_virtual_thunk
#define Thunk_StartShipScreen ov016_021e415c_usa_virtual_thunk
#define Thunk_DestructShipScreen ov016_021e416c_usa_virtual_thunk
#define DestructShipScreen target_021de828
#define DeleteShipScreen target_021deab4
#define StartShipScreen target_021ded48
#define UpdateShipScreen target_021deecc
#define DrawSceneControls_021def6c target_021def6c
/* NAMES END */
/* Virtual calls that arrive through a secondary base of an object with a
 * virtual base: each adjusts `object` by the offset kept before its vtable
 * (word -3, -4, ... is the entry of the method) and goes on to the method. */
typedef unsigned int u32;
typedef int s32;

/* `object` seen as the class the method belongs to. */
#define ADJUSTED(object, entry) ((char *)(object) + (*(const s32 *const *)(object))[entry])

extern u32 DestructShipScreen(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DeleteShipScreen(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 StartShipScreen(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 UpdateShipScreen(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DrawSceneControls_021def6c(void *object, u32 arg1, u32 arg2, u32 arg3);

u32 Thunk_DeleteShipScreen(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DeleteShipScreen(ADJUSTED(object, -3), arg1, arg2, arg3);
}

u32 Thunk_DrawSceneControls_021e413c(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DrawSceneControls_021def6c(ADJUSTED(object, -8), arg1, arg2, arg3);
}

u32 Thunk_UpdateShipScreen(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return UpdateShipScreen(ADJUSTED(object, -6), arg1, arg2, arg3);
}

u32 Thunk_StartShipScreen(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return StartShipScreen(ADJUSTED(object, -4), arg1, arg2, arg3);
}

u32 Thunk_DestructShipScreen(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DestructShipScreen(ADJUSTED(object, -3), arg1, arg2, arg3);
}
