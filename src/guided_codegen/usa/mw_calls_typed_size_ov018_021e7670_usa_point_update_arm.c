/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StopPlaybackAndShowControl ov018_021e7670_usa_point_update
#define NNS_SndPlayerStopSeqByPlayerNo target_0208c240
#define PlaySoundEffect target_02005ba4
#define StopSoundHandle_02005be0 target_02005be0
#define ShowControlWithParams target_02012198
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

extern MusicCallback target_02207820[]; /* the note editor's callback table */
void PlaySoundEffect(MusicSound *, s32);
void StopSoundHandle_02005be0(MusicSound *, s32);
void ShowControlWithParams(MusicListControl *, s32, s32, s32, u8);
void NNS_SndPlayerStopSeqByPlayerNo(s32, s32);

#define FIRST_TRACK_PLAYER 11  /* sequence players 11-15: probably the five tracks */
#define LOCK_CONTROL(editor) ((MusicListControl *)(editor)->listControl22B34)

/* Probably runs when an edit is refused because editing is locked: stops
 * sound23484, plays sound effect 0xAE, shows the list control at 0x22B34
 * with table callback 135, and stops the sequences on players 11-15. */
void StopPlaybackAndShowControl(NoteEditor *editor) {
    s32 player;

    StopSoundHandle_02005be0(&editor->sound23484, 0);
    PlaySoundEffect(&editor->soundEffects, 0xAE);
    ShowControlWithParams(LOCK_CONTROL(editor), 2, 0x10, 1, 1);
    {
        MusicCallback callback = target_02207820[135];
        callback.word[1] -= 0x70;
        /* Cast again rather than kept in a local: a local pointer
         * compiles differently. */
        LOCK_CONTROL(editor)->callback = callback;
    }
    player = 0;
    do {
        NNS_SndPlayerStopSeqByPlayerNo(player + FIRST_TRACK_PLAYER, 0x10);
        player += 1;
    } while (player < 4);
    NNS_SndPlayerStopSeqByPlayerNo(FIRST_TRACK_PLAYER + 4, 0x10);
}
