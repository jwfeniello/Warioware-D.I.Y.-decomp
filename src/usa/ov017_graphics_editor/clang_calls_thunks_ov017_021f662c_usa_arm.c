/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define Thunk_DeletingDestructGraphicsEditorScene ov017_021f662c_usa_virtual_thunk
#define Thunk_DrawSceneControls_021f663c ov017_021f663c_usa_virtual_thunk
#define Thunk_UpdateGraphicsEditorFrame ov017_021f664c_usa_virtual_thunk
#define Thunk_InitGraphicsEditorScene ov017_021f665c_usa_virtual_thunk
#define Thunk_DestructGraphicsEditorScene ov017_021f666c_usa_virtual_thunk
#define Thunk_DeletingDestructGraphicsEditorPanel ov017_021ff858_usa_virtual_thunk
#define Thunk_DrawSceneControls_021ff868 ov017_021ff868_usa_virtual_thunk
#define Thunk_UpdateGraphicsObjectMenu ov017_021ff878_usa_virtual_thunk
#define Thunk_RefreshSelectedObjectAnimationInfo ov017_021ff888_usa_virtual_thunk
#define Thunk_DestructGraphicsEditorPanel ov017_021ff898_usa_virtual_thunk
#define DestructGraphicsEditorScene_021df070 target_021df070
#define DeletingDestructGraphicsEditorScene_021df994 target_021df994
#define InitGraphicsEditorScene target_021e02c0
#define UpdateGraphicsEditorFrame target_021e30ac
#define DrawSceneControls_021e469c target_021e469c
#define DestructGraphicsEditorPanel_021f6b84 target_021f6b84
#define DeletingDestructGraphicsEditorPanel_021f6fd0 target_021f6fd0
#define RefreshSelectedObjectAnimationInfo target_021f7424
#define UpdateGraphicsObjectMenu target_021f74ac
#define DrawSceneControls_021f75ac target_021f75ac
/* NAMES END */
/* Virtual calls that arrive through a secondary base of an object with a
 * virtual base: each adjusts `object` by the offset kept before its vtable
 * (word -3, -4, ... is the entry of the method) and goes on to the method. */
typedef unsigned int u32;
typedef int s32;

/* `object` seen as the class the method belongs to. */
#define ADJUSTED(object, entry) ((char *)(object) + (*(const s32 *const *)(object))[entry])

extern u32 DestructGraphicsEditorScene_021df070(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DeletingDestructGraphicsEditorScene_021df994(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 InitGraphicsEditorScene(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 UpdateGraphicsEditorFrame(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DrawSceneControls_021e469c(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DestructGraphicsEditorPanel_021f6b84(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DeletingDestructGraphicsEditorPanel_021f6fd0(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 RefreshSelectedObjectAnimationInfo(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 UpdateGraphicsObjectMenu(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DrawSceneControls_021f75ac(void *object, u32 arg1, u32 arg2, u32 arg3);

u32 Thunk_DeletingDestructGraphicsEditorScene(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DeletingDestructGraphicsEditorScene_021df994(ADJUSTED(object, -3), arg1, arg2, arg3);
}

u32 Thunk_DrawSceneControls_021f663c(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DrawSceneControls_021e469c(ADJUSTED(object, -8), arg1, arg2, arg3);
}

u32 Thunk_UpdateGraphicsEditorFrame(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return UpdateGraphicsEditorFrame(ADJUSTED(object, -6), arg1, arg2, arg3);
}

u32 Thunk_InitGraphicsEditorScene(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return InitGraphicsEditorScene(ADJUSTED(object, -4), arg1, arg2, arg3);
}

u32 Thunk_DestructGraphicsEditorScene(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DestructGraphicsEditorScene_021df070(ADJUSTED(object, -3), arg1, arg2, arg3);
}

u32 Thunk_DeletingDestructGraphicsEditorPanel(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DeletingDestructGraphicsEditorPanel_021f6fd0(ADJUSTED(object, -3), arg1, arg2, arg3);
}

u32 Thunk_DrawSceneControls_021ff868(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DrawSceneControls_021f75ac(ADJUSTED(object, -8), arg1, arg2, arg3);
}

u32 Thunk_UpdateGraphicsObjectMenu(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return UpdateGraphicsObjectMenu(ADJUSTED(object, -6), arg1, arg2, arg3);
}

u32 Thunk_RefreshSelectedObjectAnimationInfo(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return RefreshSelectedObjectAnimationInfo(ADJUSTED(object, -4), arg1, arg2, arg3);
}

u32 Thunk_DestructGraphicsEditorPanel(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DestructGraphicsEditorPanel_021f6b84(ADJUSTED(object, -3), arg1, arg2, arg3);
}
