/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define Thunk_DeletingDestructCompanyScene ov004_021ea654_usa_virtual_thunk
#define Thunk_DrawSceneControls_021ea664 ov004_021ea664_usa_virtual_thunk
#define Thunk_UpdateCompanyScene ov004_021ea674_usa_virtual_thunk
#define Thunk_StartCompanyScene ov004_021ea684_usa_virtual_thunk
#define Thunk_DestructCompanyScene ov004_021ea694_usa_virtual_thunk
#define DestructCompanyScene target_021df458
#define DeletingDestructCompanyScene target_021df8c4
#define StartCompanyScene target_021dfd38
#define UpdateCompanyScene target_021e3884
#define DrawSceneControls_021e3f14 target_021e3f14
/* NAMES END */
/* Virtual calls that arrive through a secondary base of an object with a
 * virtual base: each adjusts `object` by the offset kept before its vtable
 * (word -3, -4, ... is the entry of the method) and goes on to the method. */
typedef unsigned int u32;
typedef int s32;

/* `object` seen as the class the method belongs to. */
#define ADJUSTED(object, entry) ((char *)(object) + (*(const s32 *const *)(object))[entry])

extern u32 DestructCompanyScene(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DeletingDestructCompanyScene(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 StartCompanyScene(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 UpdateCompanyScene(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DrawSceneControls_021e3f14(void *object, u32 arg1, u32 arg2, u32 arg3);

u32 Thunk_DeletingDestructCompanyScene(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DeletingDestructCompanyScene(ADJUSTED(object, -3), arg1, arg2, arg3);
}

u32 Thunk_DrawSceneControls_021ea664(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DrawSceneControls_021e3f14(ADJUSTED(object, -8), arg1, arg2, arg3);
}

u32 Thunk_UpdateCompanyScene(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return UpdateCompanyScene(ADJUSTED(object, -6), arg1, arg2, arg3);
}

u32 Thunk_StartCompanyScene(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return StartCompanyScene(ADJUSTED(object, -4), arg1, arg2, arg3);
}

u32 Thunk_DestructCompanyScene(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DestructCompanyScene(ADJUSTED(object, -3), arg1, arg2, arg3);
}
