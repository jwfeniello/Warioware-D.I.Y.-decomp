/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSoundPatternHighlights ov018_021f4510_usa_UpdateSoundPatternHighlights_v0
#define gMusicSong target_021a2c1c
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music.h"

/* A 0x170-byte widget; the palette field selects its colour set. */
struct Widget {
    u8 pre[0x164];
    unsigned short lower : 12, palette : 4;
    u8 tail[10];
};
extern "C" MusicSong *gMusicSong;

/* Colours the pattern button of each arrangement slot (second set of slot
 * widgets at 0xE66C): palette 2 for slots at or past the song's pattern_count,
 * 0 for the slots that are played. */
extern "C" void UpdateSoundPatternHighlights(u8 *editor)
{
    for (int i = 0; i < (u8)gMusicSong->pattern_slots; i++) {
        if (i >= (u8)gMusicSong->pattern_count) {
            ((Widget *)(editor + 0xe66c))[i + 25].palette = 2;
        } else {
            ((Widget *)(editor + 0xe66c))[i + 25].palette = 0;
        }
    }
}
