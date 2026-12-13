/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSoundPatternHighlights ov018_021f4510_usa_UpdateSoundPatternHighlights_v0
#define gMusicSong target_021a2c1c
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

extern "C" MusicSong *gMusicSong;

#define BAR_PALETTE_NORMAL 0
#define BAR_PALETTE_UNUSED 2 /* slots at or past pattern_count */

/* Bar of slot i, indexed through a byte-pointer cast: the member form
 * folds the field offset into the base and compiles differently. */
#define SLOT_BAR(scene, i) \
  (((MusicWidget *)(u8 *)(scene)->widgets)[ARRANGE_SLOT_WIDGETS + (i)])

/* Colours the slot bars: palette 2 for slots at or past the song's
 * pattern_count (not played), 0 for the slots that are played. */
extern "C" void UpdateSoundPatternHighlights(ArrangementScene *scene)
{
    for (int i = 0; i < (u8)gMusicSong->pattern_slots; i++) {
        if (i >= (u8)gMusicSong->pattern_count) {
            SLOT_BAR(scene, i).palette = BAR_PALETTE_UNUSED;
        } else {
            SLOT_BAR(scene, i).palette = BAR_PALETTE_NORMAL;
        }
    }
}
