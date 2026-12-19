/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define Thunk_DeleteFactoryScene ov006_021e12fc_usa_virtual_thunk
#define Thunk_DrawSceneControls_021e130c ov006_021e130c_usa_virtual_thunk
#define Thunk_UpdateFactoryScene ov006_021e131c_usa_virtual_thunk
#define Thunk_StartFactoryScene ov006_021e132c_usa_virtual_thunk
#define Thunk_DestructFactoryScene ov006_021e133c_usa_virtual_thunk
#define DestructFactoryScene target_021de6f4
#define DeleteFactoryScene target_021de8b0
#define StartFactoryScene target_021dea74
#define UpdateFactoryScene target_021deaa4
#define DrawSceneControls_021deb18 target_021deb18
/* NAMES END */
/* Virtual calls that arrive through a secondary base of an object with a
 * virtual base: each adjusts `object` by the offset kept before its vtable
 * (word -3, -4, ... is the entry of the method) and goes on to the method. */
typedef unsigned int u32;
typedef int s32;

/* `object` seen as the class the method belongs to. */
#define ADJUSTED(object, entry) ((char *)(object) + (*(const s32 *const *)(object))[entry])

extern u32 DestructFactoryScene(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DeleteFactoryScene(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 StartFactoryScene(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 UpdateFactoryScene(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DrawSceneControls_021deb18(void *object, u32 arg1, u32 arg2, u32 arg3);

u32 Thunk_DeleteFactoryScene(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DeleteFactoryScene(ADJUSTED(object, -3), arg1, arg2, arg3);
}

u32 Thunk_DrawSceneControls_021e130c(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DrawSceneControls_021deb18(ADJUSTED(object, -8), arg1, arg2, arg3);
}

u32 Thunk_UpdateFactoryScene(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return UpdateFactoryScene(ADJUSTED(object, -6), arg1, arg2, arg3);
}

u32 Thunk_StartFactoryScene(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return StartFactoryScene(ADJUSTED(object, -4), arg1, arg2, arg3);
}

u32 Thunk_DestructFactoryScene(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DestructFactoryScene(ADJUSTED(object, -3), arg1, arg2, arg3);
}
