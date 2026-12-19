/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SaveSongUndoSnapshot ov018_021f4584_usa_m2c_records_members_sweep_sp2p4_byte
#define SaveSongUndoSnapshotNoAnim ov018_021f4620_usa_m2c_records_members_sweep_sp2p4_natural
#define SaveSongUndoSnapshotFromSource ov018_021f46b4_usa_m2c_records_members_sweep_sp2p4_byte
#define MI_CpuCopy8 target_020956d8
#define gMusicSong target_021a2c1c
#define SetSpriteAnimationIndex target_0200aa2c
#define ClearMotion target_0200d814
/* NAMES END */
typedef unsigned int u32;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

extern MusicSong *gMusicSong;
void SetSpriteAnimationIndex(void *, s16);
void ClearMotion(void *);
void MI_CpuCopy8(void *, u32, u32);

#define UNDO_BUTTON widgetsCADC[0]

/* Updates the undo button's sprite (0x192 if neither undo nor redo was
 * available, 0x193 if redo was) and marks undo available and redo not. */
#define MARK_SNAPSHOT_SAVED()                                                                      \
    do {                                                                                           \
        if ((scene->undoAvailable == 0) && (scene->redoAvailable == 0)) {                          \
            SetSpriteAnimationIndex(scene->UNDO_BUTTON.image, 0x192);                              \
        } else if (scene->redoAvailable != 0) {                                                    \
            SetSpriteAnimationIndex(scene->UNDO_BUTTON.image, 0x193);                              \
        }                                                                                          \
        scene->undoAvailable = 1;                                                                  \
        scene->redoAvailable = 0;                                                                  \
    } while (0)

/* Copies the song to the undo buffer, restarts the undo button's motion
 * and updates the undo sprite and flags. */
void SaveSongUndoSnapshot(ArrangementScene *scene) {
    MI_CpuCopy8(gMusicSong, (u32)scene->undoSong, sizeof(MusicSong));
    ClearMotion(scene->UNDO_BUTTON.motion);
    MARK_SNAPSHOT_SAVED();
}

/* As SaveSongUndoSnapshot, without restarting the motion. */
void SaveSongUndoSnapshotNoAnim(ArrangementScene *scene) {
    MI_CpuCopy8(gMusicSong, (u32)scene->undoSong, sizeof(MusicSong));
    MARK_SNAPSHOT_SAVED();
}

/* As SaveSongUndoSnapshot, but takes the song as it was when the setting
 * picker opened, if that copy was made. */
void SaveSongUndoSnapshotFromSource(ArrangementScene *scene) {
    if (scene->pickerSongSaved != 0) {
        MI_CpuCopy8(scene->pickerSong, (u32)scene->undoSong, sizeof(MusicSong));
    } else {
        MI_CpuCopy8(gMusicSong, (u32)scene->undoSong, sizeof(MusicSong));
    }
    ClearMotion(scene->UNDO_BUTTON.motion);
    MARK_SNAPSHOT_SAVED();
}
