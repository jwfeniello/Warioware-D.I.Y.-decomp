/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSoundPatternHighlights ov018_021f4510_usa_UpdateSoundPatternHighlights_v0
#define gMusicSong target_021a2c1c
/* NAMES END */
typedef unsigned char u8;
struct Widget {
    u8 pre[0x164];
    unsigned short lower : 12, palette : 4;
    u8 tail[10];
};
extern "C" u8 *gMusicSong;

extern "C" void UpdateSoundPatternHighlights(u8 *s)
{
    for (int i = 0; i < gMusicSong[6]; i++) {
        if (i >= gMusicSong[2]) {
            ((Widget *)(s + 0xe66c))[i + 25].palette = 2;
        } else {
            ((Widget *)(s + 0xe66c))[i + 25].palette = 0;
        }
    }
}
