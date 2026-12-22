typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/music_editor.h"
#include "wwdiy/decls/main_display.h"
#include "wwdiy/decls/main_graphics.h"
#include "wwdiy/decls/main_menu_ui.h"
#include "wwdiy/decls/main_system.h"

extern MusicCallback gNoCallback; /* empty callback */
extern u8 gBgLayers[];
u8 GetShownSongTempo(void *);
void CopyTilemapCells(void *, s32, void *, s32, u32);
void SaveSongUndoSnapshotFromSource(void *);

/* Note editor callback: copies the melodic score background (images[3])
 * back into VRAM, clears bit 7 of flags58 and the callbacks at 0x94 and
 * 0xEC, shows the keyboard list and hides the list at 0x1F424. */
void RestoreScoreScreenGraphics(NoteEditor *editor) {
    CopyTilemapCells(gBgLayers, 0, editor->images[3].data, 0, (u32) editor->images[3].size);
    editor->flags58 = (u8) (editor->flags58 & ~0x80);
    editor->callback94 = gNoCallback;
    editor->callbackEC = gNoCallback;
    SetControlVisibility(&editor->keyList, 1);
    SetControlVisibility(&editor->flyingNotesList, 0);
}

/* Ends a tempo edit: hides the panel, clears the callbacks of `widget`,
 * resets songSettings[5], saves an undo snapshot if the tempo differs from
 * the one saved when the drag started, and plays sound effect 0x39. */
void ApplySoundControlAndRefresh(ArrangementScene *scene, MusicWidget *widget) {
    ReturnMessageBar(scene);
    widget->callback74 = gNoCallback;
    widget->callback5C = gNoCallback;
    SetEntryAnimation(&scene->songSettings[5], 0, 0);
    if (scene->dragStartTempo != GetShownSongTempo(scene)) {
        SaveSongUndoSnapshotFromSource(scene);
    }
    PlaySoundEffect(&scene->soundEffects, 0x39);
}
