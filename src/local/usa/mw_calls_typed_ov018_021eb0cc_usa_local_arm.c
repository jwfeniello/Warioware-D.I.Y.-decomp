/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateTrackIndicatorSprite ov018_021eb0cc_usa_local
#define gMusicEditTrack target_021a2c48
#define SetSpriteAnimationIndex target_0200aa2c
/* NAMES END */
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

extern s32 gMusicEditTrack; /* 0-3 melodic, 4 rhythm */
extern u8 target_020c0b57;  /* editor mode flag (ToggleSoundEditorMode) */
void SetSpriteAnimationIndex(void *, s16);

/* Sets the track indicator (overview[49]): while target_020c0b57 is set
 * and the track settings are not open, it uses animation 0xAB on the
 * edited track's row of the overview (y = 0x3A + 24 per track); otherwise
 * animation 0x99 at y = 0x72. */
void UpdateTrackIndicatorSprite(NoteEditor *editor) {
    s32 animation;
    s32 position;

    if ((target_020c0b57 != 0) && (editor->settingsOpen == 0)) {
        animation = 0xAB;
    } else {
        animation = 0x99;
    }
    SetSpriteAnimationIndex(editor->overview[49].image, animation);
    if ((target_020c0b57 != 0) && (editor->settingsOpen == 0)) {
        position = (gMusicEditTrack * 0x18) + 0x3A;
    } else {
        position = 0x72;
    }
    editor->overview[49].y = position;
}
