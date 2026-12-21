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
