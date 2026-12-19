/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define Thunk_DeleteComposite main_02001ee0_usa_virtual_thunk
#define Thunk_CallVirtualUpdateIfActive main_02001ef0_usa_virtual_thunk
#define Thunk_DrawCompositeDefault main_02001f00_usa_virtual_thunk
#define Thunk_ComponentAdvanceAndUpdate main_02001f10_usa_virtual_thunk
#define Thunk_StepCompositeDefault main_02001f20_usa_virtual_thunk
#define Thunk_CallVirtual08And0C main_02001f30_usa_virtual_thunk
#define Thunk_StartCompositeDefault main_02001f40_usa_virtual_thunk
#define Thunk_DestructComposite main_02001f50_usa_virtual_thunk
#define Thunk_DeleteScene main_02002698_usa_virtual_thunk
#define Thunk_DestructScene main_020026a8_usa_virtual_thunk
#define CallVirtual08And0C target_02001490
#define StartCompositeDefault target_020014b8
#define ComponentAdvanceAndUpdate target_020016c4
#define StepCompositeDefault target_0200174c
#define CallVirtualUpdateIfActive target_0200185c
#define DrawCompositeDefault target_02001898
#define DestructComposite target_02001c94
#define DeleteComposite target_02001cc8
#define DeleteScene target_0200206c
#define DestructScene target_0200267c
/* NAMES END */
/* Virtual calls that arrive through a secondary base of an object with a
 * virtual base: each adjusts `object` by the offset kept before its vtable
 * (word -3, -4, ... is the entry of the method) and goes on to the method. */
typedef unsigned int u32;
typedef int s32;

/* `object` seen as the class the method belongs to. */
#define ADJUSTED(object, entry) ((char *)(object) + (*(const s32 *const *)(object))[entry])

extern u32 CallVirtual08And0C(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 StartCompositeDefault(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 ComponentAdvanceAndUpdate(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 StepCompositeDefault(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 CallVirtualUpdateIfActive(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DrawCompositeDefault(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DestructComposite(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DeleteComposite(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DeleteScene(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DestructScene(void *object, u32 arg1, u32 arg2, u32 arg3);

u32 Thunk_DeleteComposite(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DeleteComposite(ADJUSTED(object, -3), arg1, arg2, arg3);
}

u32 Thunk_CallVirtualUpdateIfActive(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return CallVirtualUpdateIfActive(ADJUSTED(object, -9), arg1, arg2, arg3);
}

u32 Thunk_DrawCompositeDefault(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DrawCompositeDefault(ADJUSTED(object, -8), arg1, arg2, arg3);
}

u32 Thunk_ComponentAdvanceAndUpdate(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return ComponentAdvanceAndUpdate(ADJUSTED(object, -7), arg1, arg2, arg3);
}

u32 Thunk_StepCompositeDefault(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return StepCompositeDefault(ADJUSTED(object, -6), arg1, arg2, arg3);
}

u32 Thunk_CallVirtual08And0C(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return CallVirtual08And0C(ADJUSTED(object, -5), arg1, arg2, arg3);
}

u32 Thunk_StartCompositeDefault(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return StartCompositeDefault(ADJUSTED(object, -4), arg1, arg2, arg3);
}

u32 Thunk_DestructComposite(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DestructComposite(ADJUSTED(object, -3), arg1, arg2, arg3);
}

u32 Thunk_DeleteScene(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DeleteScene(ADJUSTED(object, -3), arg1, arg2, arg3);
}

u32 Thunk_DestructScene(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DestructScene(ADJUSTED(object, -3), arg1, arg2, arg3);
}
