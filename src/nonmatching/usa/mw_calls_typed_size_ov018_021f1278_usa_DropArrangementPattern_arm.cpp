/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DropArrangementPattern ov018_021f1278_usa_DropArrangementPattern
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define GetArrangementBarY target_021f44b0
#define gArrangementLayoutX target_0220b5de
#define gNoCallback target_020bfc00
#define gArrangementLayout target_0220b5dc
#define IsArrangementBarEditable target_021f7a8c
#define gMusicSong target_021a2c1c
#define gEditLock target_021a2c24
#define HideEditorPanelWithMotion target_02039864
#define PlaySoundEffectAlt target_02005bb0
#define PlaySoundEffect target_02005ba4
#define SetArrangementMode target_021f66a4
#define SelectArrangementSlot target_021f6df4
#define IsArrangementHighlighting target_021f7928
#define GetAbsoluteX target_0200eed4
#define GetAbsoluteY target_0200eeec
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
#include "wwdiy/music.h"

/* A 368-byte control; a callback record at +0xb4, a byte at +0xde (222). */
struct ArrangementWidget {
    u8 data[368];
};

extern "C" {
extern MemberCallbackRecord target_0220a244[];
extern short gArrangementLayoutX[];
extern const u8 gArrangementLayout[];
extern MusicSong *gMusicSong;
extern int gEditLock;
void HideEditorPanelWithMotion(u8 *), PlaySoundEffectAlt(void *, int),
    PlaySoundEffect(void *, int), SetArrangementMode(u8 *, int),
    SelectArrangementSlot(u8 *, int, int),
    MoveWidgetToAbsolutePositionAlt(void *, short, short, unsigned short, int);
int IsArrangementHighlighting(u8 *), IsArrangementBarEditable(u8 *, int);
short GetArrangementBarY(u8 *, int), GetAbsoluteX(void *),
    GetAbsoluteY(void *);
}

#define FIELD(o) (*(int *)(scene + (o)))
#define source FIELD(0x1c608)      /* slot the pattern was dragged from */
#define destination FIELD(0x1c60c) /* slot it is dropped before, or -1 */
#define WIDGETS 0xe66c
/* Pattern widget of arrangement slot i (widgets 25-48). */
#define WIDGET(i) (&((ArrangementWidget *)(scene + WIDGETS))[(i) + 25])
#define CALLBACK(base, o) (*(MemberCallbackRecord *)((base) + (o)))

// Finish dragging an arrangement pattern. A permitted drop slides the
// dragged pattern and every pattern it passes; otherwise the pattern
// returns to its slot, taking longer when it is farther away.
extern "C" void DropArrangementPattern(u8 *scene, u8 *control) {
    HideEditorPanelWithMotion(scene);
    CALLBACK(control, 0x74) = gNoCallback;
    CALLBACK(control, 0x5c) = gNoCallback;
    PlaySoundEffectAlt(scene + 0x25a0, 1);
    PlaySoundEffect(scene + 0x25a0, 51);
    scene[0x12f2a] = 0;
    scene[0xa9ea] = 0;
    scene[0xab5a] = 0;
    scene[0xcbba] = 0;
    scene[0xcd2a] = 0;
    for (int i = 0; i < (u8)gMusicSong->pattern_slots; ++i) {
        (scene + (i + 25) * 368)[WIDGETS + 0xde] = 0;
        (scene + i * 368)[WIDGETS + 0xde] = 0;
    }
    scene[0xc5ba] = 0;
    scene[0x1309a] = 0;

    int allow = 1;
    if (gEditLock == 1)
        allow = 0;
    int to = destination;
    if (to != -1 && source != to && source != to - 1) {
        if (source < to) {
            for (int i = source + 1; i < destination; ++i)
                if (!IsArrangementBarEditable(scene, i))
                    allow = 0;
        } else
            for (int i = to; i < source; ++i)
                if (!IsArrangementBarEditable(scene, i))
                    allow = 0;
    }
    if (!allow) {
        SetArrangementMode(scene, 0);
        return;
    }
    if (IsArrangementHighlighting(scene))
        return;

    to = destination;
    if (to != -1 && source != to && source != to - 1) {
        if (source < to) {
            short x = gArrangementLayoutX[(to + 24) * 32];
            short y = GetArrangementBarY(scene, to - 1);
            MoveWidgetToAbsolutePositionAlt(WIDGET(source), x, y, 6, 4);
            for (int i = source + 1; i < destination; ++i) {
                short y = GetArrangementBarY(scene, i - 1);
                MoveWidgetToAbsolutePositionAlt(WIDGET(i),
                                *(const short *)(gArrangementLayout + i * 64 + 0x602),
                                y, 6, 4);
            }
        } else {
            short y = GetArrangementBarY(scene, to);
            short x = gArrangementLayoutX[(to + 25) * 32];
            MoveWidgetToAbsolutePositionAlt(WIDGET(source), x, y, 6, 4);
            for (int i = destination; i < source; ++i) {
                short y = GetArrangementBarY(scene, i + 1);
                MoveWidgetToAbsolutePositionAlt(WIDGET(i),
                                *(const short *)(gArrangementLayout + i * 64 + 0x682),
                                y, 6, 4);
            }
        }
        for (int i = 0; i < MUSIC_PATTERNS; ++i)
            CALLBACK(scene + i * 368, WIDGETS + 25 * 368 + 0xb4) = gNoCallback;
        MemberCallbackRecord cb = target_0220a244[107];
        cb.encodedThisAdjustment -= 112;
        CALLBACK(scene + (source + 25) * 368, WIDGETS + 0xb4) = cb;
        scene[0x58] |= 128;
        return;
    }

    short x = gArrangementLayoutX[(source + 25) * 32];
    short y = GetArrangementBarY(scene, source);
    short a = GetAbsoluteX(WIDGET(source));
    short b = GetAbsoluteY(WIDGET(source));
    int dx = x - a, dy = y - b;
    int distance = dy * dy + dx * dx;
    unsigned short time;
    for (time = 2; time <= 8; ++time)
        if (distance < (time * 32) * (time * 32))
            break;
    MoveWidgetToAbsolutePositionAlt(WIDGET(source), x, y, time, 4);
    for (int i = 0; i < MUSIC_PATTERNS; ++i)
        CALLBACK(scene + i * 368, WIDGETS + 25 * 368 + 0xb4) = gNoCallback;
    MemberCallbackRecord cb = target_0220a244[106];
    cb.encodedThisAdjustment -= 112;
    CALLBACK(scene + (source + 25) * 368, WIDGETS + 0xb4) = cb;
    scene[0x58] |= 128;
    SelectArrangementSlot(scene, source, 0);
}
