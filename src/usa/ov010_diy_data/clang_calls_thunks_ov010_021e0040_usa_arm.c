/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define Thunk_DeleteDiyData ov010_021e0040_usa_virtual_thunk
#define Thunk_DrawDiyData ov010_021e0050_usa_virtual_thunk
#define Thunk_UpdateDiyData ov010_021e0060_usa_virtual_thunk
#define Thunk_StartDiyData ov010_021e0070_usa_virtual_thunk
#define Thunk_DestructDiyData ov010_021e0080_usa_virtual_thunk
#define DestructDiyData target_021de654
#define DeleteDiyData target_021de780
#define StartDiyData target_021de8b4
#define UpdateDiyData target_021de8e4
#define DrawDiyData target_021dea5c
/* NAMES END */
/* Virtual calls that arrive through a secondary base of an object with a
 * virtual base: each adjusts `object` by the offset kept before its vtable
 * (word -3, -4, ... is the entry of the method) and goes on to the method. */
typedef unsigned int u32;
typedef int s32;

/* `object` seen as the class the method belongs to. */
#define ADJUSTED(object, entry) ((char *)(object) + (*(const s32 *const *)(object))[entry])

extern u32 DestructDiyData(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DeleteDiyData(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 StartDiyData(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 UpdateDiyData(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DrawDiyData(void *object, u32 arg1, u32 arg2, u32 arg3);

u32 Thunk_DeleteDiyData(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DeleteDiyData(ADJUSTED(object, -3), arg1, arg2, arg3);
}

u32 Thunk_DrawDiyData(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DrawDiyData(ADJUSTED(object, -8), arg1, arg2, arg3);
}

u32 Thunk_UpdateDiyData(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return UpdateDiyData(ADJUSTED(object, -6), arg1, arg2, arg3);
}

u32 Thunk_StartDiyData(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return StartDiyData(ADJUSTED(object, -4), arg1, arg2, arg3);
}

u32 Thunk_DestructDiyData(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DestructDiyData(ADJUSTED(object, -3), arg1, arg2, arg3);
}
