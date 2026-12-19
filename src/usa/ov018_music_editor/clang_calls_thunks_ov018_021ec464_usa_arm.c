/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define Thunk_DeletingDestructSoundEditorScene ov018_021ec464_usa_virtual_thunk
#define Thunk_DrawSceneControls_021ec474 ov018_021ec474_usa_virtual_thunk
#define Thunk_UpdateNoteEditorFrame ov018_021ec484_usa_virtual_thunk
#define Thunk_ResetMusicSceneGlobalsAndInit ov018_021ec494_usa_virtual_thunk
#define Thunk_DestructSoundEditorScene ov018_021ec4a4_usa_virtual_thunk
#define Thunk_DeleteSongArrangementScene ov018_021f7ad8_usa_virtual_thunk
#define Thunk_DrawSceneControls_021f7ae8 ov018_021f7ae8_usa_virtual_thunk
#define Thunk_UpdateSoundEditorFrame ov018_021f7af8_usa_virtual_thunk
#define Thunk_EnterSongArrangementScene ov018_021f7b08_usa_virtual_thunk
#define Thunk_DestructSongArrangementScene ov018_021f7b18_usa_virtual_thunk
#define DestructSoundEditorScene target_021e0aec
#define DeletingDestructSoundEditorScene_021e0fa0 target_021e0fa0
#define ResetMusicSceneGlobalsAndInit target_021e145c
#define UpdateNoteEditorFrame target_021e14a4
#define DrawSceneControls_021e24c4 target_021e24c4
#define DestructSongArrangementScene target_021ec908
#define DeleteSongArrangementScene target_021ecc1c
#define EnterSongArrangementScene target_021ecf38
#define UpdateSoundEditorFrame target_021ed404
#define DrawSceneControls_021ed480 target_021ed480
/* NAMES END */
/* Virtual calls that arrive through a secondary base of an object with a
 * virtual base: each adjusts `object` by the offset kept before its vtable
 * (word -3, -4, ... is the entry of the method) and goes on to the method. */
typedef unsigned int u32;
typedef int s32;

/* `object` seen as the class the method belongs to. */
#define ADJUSTED(object, entry) ((char *)(object) + (*(const s32 *const *)(object))[entry])

extern u32 DestructSoundEditorScene(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DeletingDestructSoundEditorScene_021e0fa0(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 ResetMusicSceneGlobalsAndInit(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 UpdateNoteEditorFrame(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DrawSceneControls_021e24c4(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DestructSongArrangementScene(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DeleteSongArrangementScene(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 EnterSongArrangementScene(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 UpdateSoundEditorFrame(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DrawSceneControls_021ed480(void *object, u32 arg1, u32 arg2, u32 arg3);

u32 Thunk_DeletingDestructSoundEditorScene(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DeletingDestructSoundEditorScene_021e0fa0(ADJUSTED(object, -3), arg1, arg2, arg3);
}

u32 Thunk_DrawSceneControls_021ec474(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DrawSceneControls_021e24c4(ADJUSTED(object, -8), arg1, arg2, arg3);
}

u32 Thunk_UpdateNoteEditorFrame(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return UpdateNoteEditorFrame(ADJUSTED(object, -6), arg1, arg2, arg3);
}

u32 Thunk_ResetMusicSceneGlobalsAndInit(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return ResetMusicSceneGlobalsAndInit(ADJUSTED(object, -4), arg1, arg2, arg3);
}

u32 Thunk_DestructSoundEditorScene(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DestructSoundEditorScene(ADJUSTED(object, -3), arg1, arg2, arg3);
}

u32 Thunk_DeleteSongArrangementScene(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DeleteSongArrangementScene(ADJUSTED(object, -3), arg1, arg2, arg3);
}

u32 Thunk_DrawSceneControls_021f7ae8(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DrawSceneControls_021ed480(ADJUSTED(object, -8), arg1, arg2, arg3);
}

u32 Thunk_UpdateSoundEditorFrame(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return UpdateSoundEditorFrame(ADJUSTED(object, -6), arg1, arg2, arg3);
}

u32 Thunk_EnterSongArrangementScene(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return EnterSongArrangementScene(ADJUSTED(object, -4), arg1, arg2, arg3);
}

u32 Thunk_DestructSongArrangementScene(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DestructSongArrangementScene(ADJUSTED(object, -3), arg1, arg2, arg3);
}
