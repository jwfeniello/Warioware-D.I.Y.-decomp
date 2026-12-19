/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdatePagedArrangementScore ov018_021f5298_usa_global_method_raw
#define SetSpriteAnimationIndex target_0200aa2c
#define gScreens target_020c94f4
#define gSubBg3 target_021a0b5c
#define gArrangementHighlightedSlot target_021a2bf4
#define gMusicSong target_021a2c1c
#define SetControlVisibility target_0200ea20
#define _s32_div_f target_020b3f68
#define UpdatePagedArrangementScore_data_021fef88 target_021fef88
#define UpdatePagedArrangementScore_data_021fefcc target_021fefcc
#define UpdateTrackNoteIndicator target_021f706c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/music.h"

/* Holds the horizontal scroll of a screen layer at +0x1f4. */
struct Scroll { u8 pad[0x1f4]; s32 x; };
/* One marker x per lane. */
struct Marks { s16 lane[5]; };

extern "C" int _s32_div_f(int, int);
extern "C" Scroll gScreens;
extern "C" s32 gArrangementHighlightedSlot; /* pattern shown */
extern "C" MusicSong *gMusicSong;
extern "C" const Marks UpdatePagedArrangementScore_data_021fef88;   /* initial marker x per lane */
extern "C" const s16 target_021fef9c[];   /* first animation per lane */
extern "C" const s32 UpdatePagedArrangementScore_data_021fefcc[];   /* x offset per step of a beat */
extern "C" void SetSpriteAnimationIndex(void *, s16);
extern "C" void SetControlVisibility(void *, int);
extern "C" void UpdateTrackNoteIndicator(void *, int, int, int);

struct Object_021a0b5c {
    void method_0200906c(s32, s32, s32, s32, void *, s32, s32);
};
extern "C" Object_021a0b5c gSubBg3;

#define F16(o) (*(s16 *)(scene + (o)))
#define F32(o) (*(s32 *)(scene + (o)))

/* Draws the arrangement view for pattern gArrangementHighlightedSlot without
 * scrolling: probably copies a tilemap block for this pattern and the next
 * (picked by odd/even pattern), places the cursor sprites at 0xda28 from the
 * playback time at 0x1c600, sets two sprites per pattern (animations
 * 0xe1/0xe2 and pattern * 2 + 0xb2), then lays out the 11-column by 5-lane
 * grid of beat sprites from the beat masks at 0x1c620 and places each
 * lane's play marker, as UpdateScrollingArrangementScore does. */
extern "C" void UpdatePagedArrangementScore(u8 *scene)
{
    int cur = gArrangementHighlightedSlot;
    int next = cur + 1;
    int time = F32(0x1c600);
    int v;
    int first; /* song beat shown in column 0 */
    int x0;
    int i, j, k;
    int active;
    Marks marks;
    u8 *st; /* scene + 0x1c000 */

    if (next >= (u8)gMusicSong->pattern_slots)
        next = 0;
    if (cur % 2 != 0)
        gSubBg3.method_0200906c(0, 6, 0x18, 0xf, scene + 0x2528, 0x18, 6);
    else
        gSubBg3.method_0200906c(0, 6, 0x18, 0xf, scene + 0x2528, 0, 6);
    if (next % 2 != 0)
        gSubBg3.method_0200906c(0x18, 6, 0x10, 0xf, scene + 0x2528, 0x18, 6);
    else
        gSubBg3.method_0200906c(0x18, 6, 0x10, 0xf, scene + 0x2528, 0, 6);
    gScreens.x = -0x20;
    v = _s32_div_f((time - cur * 0xf0000) * 0xc0, 0xf0000) + 0x20;
    F16(0xda28) = (s16)v;
    F16(0xdb98) = (s16)v;
    F16(0xdd08) = v - 1;
    F16(0x18128) = -gScreens.x;
    F16(0x18408) = 2 - gScreens.x;
    if (cur % 2 != 0)
        SetSpriteAnimationIndex(scene + 0x181dc, 0xe2);
    else
        SetSpriteAnimationIndex(scene + 0x181dc, 0xe1);
    SetSpriteAnimationIndex(scene + 0x184bc, cur * 2 + 0xb2);
    F16(0x18298) = 0xc0 - gScreens.x;
    F16(0x18578) = 0xc2 - gScreens.x;
    if (next % 2 != 0)
        SetSpriteAnimationIndex(scene + 0x1834c, 0xe2);
    else
        SetSpriteAnimationIndex(scene + 0x1834c, 0xe1);
    SetSpriteAnimationIndex(scene + 0x1862c, next * 2 + 0xb2);

    first = gArrangementHighlightedSlot * 8;
    x0 = 0xf - gScreens.x;
    marks = UpdatePagedArrangementScore_data_021fef88;
    st = scene + 0x1c000;
    for (i = 0; i < 11; i++) {
        int x = i * 0x18 + x0;
        for (j = 0; j < 5; j++) {
            int beat = i + first;
            int bars = (u8)gMusicSong->pattern_slots;
            int off;
            u8 *item;
            int bits;
            if (bars == 0)
                bars = 1;
            if (beat >= (cur + 1) * 8 && beat >= bars * 8) {
                first = -i;
                beat = i + first;
            }
            bits = scene[0x1c620 + j * 0xc0 + beat];
            off = (j * 11 + i) * 0x170;
            item = scene + 0x13204 + off;
            if (bits != 0) {
                SetSpriteAnimationIndex(item + 0xc8, bits + target_021fef9c[j]);
                SetControlVisibility(item, 1);
            } else {
                SetControlVisibility(item, 0);
            }
            F16(off + 0x13218) = x;
            F16(off + 0x1321a) = j * 0x14 + 0x46;
            item[0xde] = 1;
            for (k = 0; k < 4; k++) {
                if (bits & (1 << k)) {
                    if (k + beat * 4 == *(s32 *)(st + 0x5f0) && marks.lane[j] == -1)
                        marks.lane[j] = UpdatePagedArrangementScore_data_021fefcc[k] + x;
                } else if (st[0x5d0] != 0) {
                    if (k + beat * 4 == *(s32 *)(st + 0x5f0) && *(s32 *)(st + 0x5cc) == 1)
                        st[0x5d3] = 1;
                }
            }
        }
    }
    active = 0;
    for (i = 0; i < 5; i++) {
        if (scene[(i + 11) * 0x170 + 0xceb4] & 8)
            active = 1;
    }
    for (i = 0; i < 5; i++)
        UpdateTrackNoteIndicator(scene, i, marks.lane[i], active);
}
