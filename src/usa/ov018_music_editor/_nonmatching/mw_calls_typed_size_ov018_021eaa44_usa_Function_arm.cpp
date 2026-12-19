/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshReferenceNoteSprites ov018_021eaa44_usa_Function
#define SetControlVisibility target_0200ea20
#define gMusicEditTrack target_021a2c48
#define SetSpriteAnimationIndex target_0200aa2c
#define gMusicEditPatternIndex target_021a2bac
/* NAMES END */
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/music.h"

#define F8(p, o) (*(u8 *)((u8 *)(p) + (o)))
#define FS16(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define F32(p, o) (*(s32 *)((u8 *)(p) + (o)))

extern "C" void SetControlVisibility(void *, s32);
extern "C" void SetSpriteAnimationIndex(void *, s32);
extern "C" s32 gMusicEditTrack;
extern "C" s32 gMusicEditPatternIndex;

/* The editor holds a song at +0x2b77a (its patterns start at +0x2b781).
 * Notes are addressed byte-wise in this order to match the retail code;
 * ((MusicSong *)(editor + EDITOR_SONG))->patterns[...] compiles differently. */
#define EDITOR_SONG 0x2b77a
#define SONG_NOTE(editor, track, step) \
    (*(s8 *)((editor) + gMusicEditPatternIndex * sizeof(MusicPattern) + ((track) << 5) + (step) + EDITOR_SONG + MUSIC_SONG_PATTERNS_OFFSET))
#define SONG_DRUM0(editor, step) \
    (*(s8 *)((editor) + gMusicEditPatternIndex * sizeof(MusicPattern) + (step) + EDITOR_SONG + MUSIC_SONG_PATTERNS_OFFSET + MUSIC_PATTERN_DRUMS_OFFSET))

#define NOTE_WIDGETS 0x175bc /* 32 widgets of 0x170 bytes: x at +0x14, y at +0x16 */
#define WIDGET_SIZE 0x170

/* Shows a sprite per step of the edited track, taken from the editor's own
 * song at +0x2b77a rather than gMusicEditSong: hidden where the step has no
 * note. Sprites whose flag bit 3 is set are also given the track's animation
 * (or the drum's, from drum row 0), placed at the note's height and hidden
 * when they lie more than 96 pixels from the score's scroll position. */
extern "C" void RefreshReferenceNoteSprites(u8 *editor)
{
    s32 scroll = FS16(editor, 0xafc8) - 120;
    s32 step, note;
    u8 *w;

    if (gMusicEditTrack != 4) {
        for (step = 0; step < MUSIC_STEPS; step++) {
            note = SONG_NOTE(editor, gMusicEditTrack, step);
            w = editor + NOTE_WIDGETS + step * WIDGET_SIZE;
            SetControlVisibility(w, note != MUSIC_NO_NOTE);
            if ((F8(w, 0x20) >> 3) & 1) {
                SetSpriteAnimationIndex(w + 200, (s16)(gMusicEditTrack + 0x100));
                FS16(editor + step * WIDGET_SIZE, NOTE_WIDGETS + 0x16) = -note * 6 + 72;
                if (scroll + FS16(editor + step * WIDGET_SIZE, NOTE_WIDGETS + 0x14) < -96)
                    SetControlVisibility(w, 0);
                if (scroll + FS16(editor + step * WIDGET_SIZE, NOTE_WIDGETS + 0x14) > 96)
                    SetControlVisibility(w, 0);
            }
        }
    } else {
        for (step = 0; step < MUSIC_STEPS; step++) {
            w = editor + NOTE_WIDGETS + step * WIDGET_SIZE;
            note = SONG_DRUM0(editor, step);
            SetControlVisibility(w, note != MUSIC_NO_NOTE);
            if ((F8(w, 0x20) >> 3) & 1) {
                SetSpriteAnimationIndex(w + 200, (s16)(note + 0x98));
                F32(w, 0xf4) = 0;
                FS16(editor + step * WIDGET_SIZE, NOTE_WIDGETS + 0x16) = -note * 11 + 72;
                if (scroll + FS16(editor + step * WIDGET_SIZE, NOTE_WIDGETS + 0x14) < -96)
                    SetControlVisibility(w, 0);
                if (scroll + FS16(editor + step * WIDGET_SIZE, NOTE_WIDGETS + 0x14) > 96)
                    SetControlVisibility(w, 0);
            }
        }
    }
}
