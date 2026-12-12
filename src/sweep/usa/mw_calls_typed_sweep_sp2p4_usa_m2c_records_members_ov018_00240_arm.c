/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SaveSongUndoSnapshot ov018_021f4584_usa_m2c_records_members_sweep_sp2p4_byte
#define SaveSongUndoSnapshotNoAnim ov018_021f4620_usa_m2c_records_members_sweep_sp2p4_natural
#define SaveSongUndoSnapshotFromSource ov018_021f46b4_usa_m2c_records_members_sweep_sp2p4_byte
#define gMusicSong target_021a2c1c
#define MemCopyAsm target_020956d8
#define SetSpriteAnimationIndex target_0200aa2c
#define UpdateAnimationTimer target_0200d814
/* NAMES END */
typedef unsigned int u32;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/music.h"

extern MusicSong *gMusicSong;
void SetSpriteAnimationIndex(void *, s16);
void UpdateAnimationTimer(void *);
void MemCopyAsm(void *, u32, u32);

#define UNDO_SONG 0x1C9E8      /* copy of gMusicSong for undo */
#define PICKER_SONG 0x20A64    /* copy taken when a setting picker opens */
#define PICKER_SONG_SAVED 0x2244B
#define UNDO_SAVED 0x209E8     /* byte: probably "an undo snapshot exists" */
#define UNDO_FLAG2 0x209E9     /* byte: cleared by every snapshot */
#define UNDO_SPRITE 0xCBA4

/* Updates the sprite at UNDO_SPRITE (0x192 if neither undo flag was set,
 * 0x193 if UNDO_FLAG2 was) and marks the snapshot as saved. */
#define MARK_SNAPSHOT_SAVED()                                         \
    do {                                                              \
        if ((scene[UNDO_SAVED] == 0) && (scene[UNDO_FLAG2] == 0)) {   \
            SetSpriteAnimationIndex(scene + UNDO_SPRITE, 0x192);      \
        } else if (scene[UNDO_FLAG2] != 0) {                          \
            SetSpriteAnimationIndex(scene + UNDO_SPRITE, 0x193);      \
        }                                                             \
        scene[UNDO_SAVED] = 1;                                        \
        scene[UNDO_FLAG2] = 0;                                        \
    } while (0)

/* Copies the song to the undo buffer, restarts the animation at 0xcb00 and
 * updates the undo sprite and flags. */
void SaveSongUndoSnapshot(u8 *scene) {
    MemCopyAsm(gMusicSong, (u32)(scene + UNDO_SONG), sizeof(MusicSong));
    UpdateAnimationTimer(scene + 0xCB00);
    MARK_SNAPSHOT_SAVED();
}

/* As SaveSongUndoSnapshot, without restarting the animation. */
void SaveSongUndoSnapshotNoAnim(u8 *scene) {
    MemCopyAsm(gMusicSong, (u32)(scene + UNDO_SONG), sizeof(MusicSong));
    MARK_SNAPSHOT_SAVED();
}

/* As SaveSongUndoSnapshot, but takes the song as it was when the setting
 * picker opened, if that copy was made. */
void SaveSongUndoSnapshotFromSource(u8 *scene) {
    if (scene[PICKER_SONG_SAVED] != 0) {
        MemCopyAsm(scene + PICKER_SONG, (u32)(scene + UNDO_SONG), sizeof(MusicSong));
    } else {
        MemCopyAsm(gMusicSong, (u32)(scene + UNDO_SONG), sizeof(MusicSong));
    }
    UpdateAnimationTimer(scene + 0xCB00);
    MARK_SNAPSHOT_SAVED();
}
