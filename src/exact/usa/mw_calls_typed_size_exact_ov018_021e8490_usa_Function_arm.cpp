/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define EraseScoreNoteAtTouch ov018_021e8490_usa_Function
#define ClampInt_021de4e0 target_021de4e0
#define gMusicEditSong target_021a2c50
#define _s32_div_f target_020b3f68
#define CopyTrackSettingsFromEditor target_021e973c
#define gMusicEditTrack target_021a2c48
#define gMusicEditPatternIndex target_021a2bac
#define PlaySoundEffect target_02005ba4
#define IsSoundSlotEnabled target_021ec084
#define GetTouchHistoryEntry target_02005950
#define GetTouchYRelative_021e6d90 target_021e6d90
#define ApplySpriteOnce target_02005bbc
#define RemoveDuplicateDrumNotes target_021eb550
#define RefreshScoreNoteSprites target_021ea7ec
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/music.h"

#define F8(p, o) (*(u8 *)((u8 *)(p) + (o)))
#define FS16(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define F32(p, o) (*(s32 *)((u8 *)(p) + (o)))

struct Bits { u8 a : 6; u8 busy : 1; };
extern "C" s32 IsSoundSlotEnabled(void *);
extern "C" u16 *GetTouchHistoryEntry(void *, s32);
extern "C" s32 GetTouchYRelative_021e6d90(void *, s32);
extern "C" void ApplySpriteOnce(void *, s32);
extern "C" void PlaySoundEffect(void *, s32);
extern "C" s32 _s32_div_f(s32, s32);
extern "C" void ClampInt_021de4e0(s32 *, s32, s32);
extern "C" void CopyTrackSettingsFromEditor(void *);
extern "C" void RemoveDuplicateDrumNotes(void *, s32);
extern "C" void RefreshScoreNoteSprites(void *);
extern "C" void target_021eac94(void *);
extern "C" void target_021e8754(void *, void *);
extern "C" u8 target_020c97d8[];
extern "C" s32 gMusicEditTrack;
/* gMusicEditSong seen as an array of pattern-sized records that start at the
 * song itself: record n holds the notes and drums of patterns[n] after the
 * 7-byte song header. Declaring the global with this type instead of
 * MusicSong * is needed to match. */
struct SongPatternView {
  u8 songHeader[MUSIC_SONG_PATTERNS_OFFSET];
  s8 notes[MUSIC_MELODIC_TRACKS][MUSIC_STEPS];
  s8 drums[MUSIC_DRUM_ROWS][MUSIC_STEPS];
  u8 rest[sizeof(MusicPattern) - MUSIC_SONG_PATTERNS_OFFSET - MUSIC_PATTERN_VOLUME_OFFSET];
};
extern "C" SongPatternView *gMusicEditSong;
extern "C" s32 gMusicEditPatternIndex;
#pragma always_inline on
/* Drum row `row` of the pattern being edited. */
inline s8 *EditDrumRow(SongPatternView *song, s32 row) { return song[gMusicEditPatternIndex].drums[row]; }

/* Erase tool on the note grid (editor field 0x26C2 == 1): finds the step
 * under the touch (12-pixel columns from the first visible step, field
 * 0x2B74C) and removes the note there if it is the touched slot (6 pixels per
 * slot), or every drum hit of the touched drum (11 pixels per drum), then
 * packs the drum rows. CopyTrackSettingsFromEditor runs before the first
 * change (flag byte 0x2B770). Then passes the touch on to target_021e8754. */
extern "C" void EraseScoreNoteAtTouch(u8 *editor, u8 *touch)
{
    /* The four values share one stack array, as in the retail code. */
    s32 t[4];
#define drumAt t[0]
#define slotAt t[1]
#define column t[2]
#define step t[3]
    s32 touchId, touchX, touchY;
    s32 hit, slot, i;

    if (IsSoundSlotEnabled(editor) != 0)
        return;
    if (((Bits *)(editor + 0x4b8d))->busy)
        return;
    touchId = F8(touch, 0x1e);
    touchX = FS16(touch, 0x10);
    touchX = (s16)(*GetTouchHistoryEntry(target_020c97d8, touchId) - touchX);
    touchY = GetTouchYRelative_021e6d90(touch, touchId);
    if (FS16(editor, 0x26c2) == 1) {
        ApplySpriteOnce(editor + 0x23484, 0x56);
        column = _s32_div_f(touchX + 0x60, 0xc);
        ClampInt_021de4e0(&column, 0, 0xf);
        step = F32(editor, 0x2b74c) + column;
        ClampInt_021de4e0(&step, 0, 0x1f);
        hit = 0;
        if (gMusicEditTrack != 4) { /* melodic track */
            slotAt = _s32_div_f(0x4a - touchY, 6);
            ClampInt_021de4e0(&slotAt, 0, 0x18);
            slot = slotAt;
            ClampInt_021de4e0(&step, 0, 0x1f);
            if (slot == gMusicEditSong[gMusicEditPatternIndex].notes[gMusicEditTrack][step]) {
                PlaySoundEffect(editor + 0x2347c, 0x57);
                if (editor[0x2b770] == 0) {
                    CopyTrackSettingsFromEditor(editor);
                    editor[0x2b770] = 1;
                }
                gMusicEditSong[gMusicEditPatternIndex].notes[gMusicEditTrack][step] = MUSIC_NO_NOTE;
            }
        } else {
            drumAt = _s32_div_f(0x4e - touchY, 0xb);
            ClampInt_021de4e0(&drumAt, 0, 0xd);
            s32 drum = drumAt;
            for (int i = 0; i < 4; i++) {
                if (drum != MUSIC_NO_NOTE && drum == EditDrumRow(gMusicEditSong, i)[step]) {
                    if (editor[0x2b770] == 0) {
                        CopyTrackSettingsFromEditor(editor);
                        editor[0x2b770] = 1;
                    }
                    EditDrumRow(gMusicEditSong, i)[step] = MUSIC_NO_NOTE;
                    hit = 1;
                }
            }
            if (hit) {
                PlaySoundEffect(editor + 0x2347c, 0x57);
                RemoveDuplicateDrumNotes(editor, step);
            }
        }
        RefreshScoreNoteSprites(editor);
        target_021eac94(editor);
    }
    target_021e8754(editor, touch);
}
