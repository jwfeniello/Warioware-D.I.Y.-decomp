/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define Thunk_DeletingDestructCenterScene ov005_02203840_usa_virtual_thunk
#define Thunk_DrawCenterScene ov005_02203850_usa_virtual_thunk
#define Thunk_UpdateCenterScene ov005_02203860_usa_virtual_thunk
#define Thunk_StartCenterScene ov005_02203870_usa_virtual_thunk
#define Thunk_DestructCenterScene ov005_02203880_usa_virtual_thunk
#define Thunk_DeletingDestructWfcSettingsScene ov005_022038b0_usa_virtual_thunk
#define Thunk_RunWfcSettings ov005_022038c0_usa_virtual_thunk
#define Thunk_DestructWfcSettingsScene ov005_022038d0_usa_virtual_thunk
#define DestructCenterScene target_021dfbe0
#define DeletingDestructCenterScene target_021e026c
#define StartCenterScene target_021e0c84
#define UpdateCenterScene target_021e0e18
#define DrawCenterScene target_021e0fe4
#define RunWfcSettings target_02203614
#define DestructWfcSettingsScene target_022036f0
#define DeletingDestructWfcSettingsScene target_0220370c
/* NAMES END */
/* Virtual calls that arrive through a secondary base of an object with a
 * virtual base: each adjusts `object` by the offset kept before its vtable
 * (word -3, -4, ... is the entry of the method) and goes on to the method. */
typedef unsigned int u32;
typedef int s32;

/* `object` seen as the class the method belongs to. */
#define ADJUSTED(object, entry) ((char *)(object) + (*(const s32 *const *)(object))[entry])

extern u32 DestructCenterScene(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DeletingDestructCenterScene(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 StartCenterScene(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 UpdateCenterScene(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DrawCenterScene(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 RunWfcSettings(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DestructWfcSettingsScene(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DeletingDestructWfcSettingsScene(void *object, u32 arg1, u32 arg2, u32 arg3);

u32 Thunk_DeletingDestructCenterScene(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DeletingDestructCenterScene(ADJUSTED(object, -3), arg1, arg2, arg3);
}

u32 Thunk_DrawCenterScene(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DrawCenterScene(ADJUSTED(object, -8), arg1, arg2, arg3);
}

u32 Thunk_UpdateCenterScene(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return UpdateCenterScene(ADJUSTED(object, -6), arg1, arg2, arg3);
}

u32 Thunk_StartCenterScene(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return StartCenterScene(ADJUSTED(object, -4), arg1, arg2, arg3);
}

u32 Thunk_DestructCenterScene(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DestructCenterScene(ADJUSTED(object, -3), arg1, arg2, arg3);
}

u32 Thunk_DeletingDestructWfcSettingsScene(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DeletingDestructWfcSettingsScene(ADJUSTED(object, -3), arg1, arg2, arg3);
}

u32 Thunk_RunWfcSettings(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return RunWfcSettings(ADJUSTED(object, -6), arg1, arg2, arg3);
}

u32 Thunk_DestructWfcSettingsScene(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DestructWfcSettingsScene(ADJUSTED(object, -3), arg1, arg2, arg3);
}
