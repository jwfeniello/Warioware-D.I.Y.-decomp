#include "src/guided_codegen/usa/prompt_positions.h"

struct ArrangementWidget {
    u8 data[368];
};

extern "C" {
extern MemberCallbackRecord target_0220a244[];
extern short target_0220b5de[];
extern const u8 target_0220b5dc[];
extern u8 *target_021a2c1c;
extern int target_021a2c24;
void target_02039864(u8 *), target_02005bb0(void *, int),
    target_02005ba4(void *, int), target_021f66a4(u8 *, int),
    target_021f6df4(u8 *, int, int),
    target_0200f084(void *, short, short, unsigned short, int);
int target_021f7928(u8 *), target_021f7a8c(u8 *, int);
short target_021f44b0(u8 *, int), target_0200eed4(void *),
    target_0200eeec(void *);
}

#define FIELD(o) (*(int *)(s + (o)))
#define source FIELD(0x1c608)
#define destination FIELD(0x1c60c)
#define WIDGET(i) (&((ArrangementWidget *)(s + 0xe66c))[(i) + 25])
#define CALLBACK(base, o) (*(MemberCallbackRecord *)((base) + (o)))

// Finish dragging an arrangement pattern. A permitted drop slides the
// dragged pattern and every pattern it passes; otherwise the pattern
// returns to its slot, taking longer when it is farther away.
extern "C" void ov018_021f1278_usa_DropArrangementPattern(u8 *s, u8 *w) {
    target_02039864(s);
    CALLBACK(w, 0x74) = target_020bfc00;
    CALLBACK(w, 0x5c) = target_020bfc00;
    target_02005bb0(s + 0x25a0, 1);
    target_02005ba4(s + 0x25a0, 51);
    s[0x12f2a] = 0;
    s[0xa9ea] = 0;
    s[0xab5a] = 0;
    s[0xcbba] = 0;
    s[0xcd2a] = 0;
    for (int i = 0; i < target_021a2c1c[6]; ++i) {
        (s + (i + 25) * 368)[0xe74a] = 0;
        (s + i * 368)[0xe74a] = 0;
    }
    s[0xc5ba] = 0;
    s[0x1309a] = 0;

    int allow = 1;
    if (target_021a2c24 == 1)
        allow = 0;
    int to = destination;
    if (to != -1 && source != to && source != to - 1) {
        if (source < to) {
            for (int i = source + 1; i < destination; ++i)
                if (!target_021f7a8c(s, i))
                    allow = 0;
        } else
            for (int i = to; i < source; ++i)
                if (!target_021f7a8c(s, i))
                    allow = 0;
    }
    if (!allow) {
        target_021f66a4(s, 0);
        return;
    }
    if (target_021f7928(s))
        return;

    to = destination;
    if (to != -1 && source != to && source != to - 1) {
        if (source < to) {
            short x = target_0220b5de[(to + 24) * 32];
            short y = target_021f44b0(s, to - 1);
            target_0200f084(WIDGET(source), x, y, 6, 4);
            for (int i = source + 1; i < destination; ++i) {
                short y = target_021f44b0(s, i - 1);
                target_0200f084(WIDGET(i),
                                *(const short *)(target_0220b5dc + i * 64 + 0x602),
                                y, 6, 4);
            }
        } else {
            short y = target_021f44b0(s, to);
            short x = target_0220b5de[(to + 25) * 32];
            target_0200f084(WIDGET(source), x, y, 6, 4);
            for (int i = destination; i < source; ++i) {
                short y = target_021f44b0(s, i + 1);
                target_0200f084(WIDGET(i),
                                *(const short *)(target_0220b5dc + i * 64 + 0x682),
                                y, 6, 4);
            }
        }
        for (int i = 0; i < 24; ++i)
            CALLBACK(s + i * 368, 0x10b10) = target_020bfc00;
        MemberCallbackRecord cb = target_0220a244[107];
        cb.encodedThisAdjustment -= 112;
        CALLBACK(s + (source + 25) * 368, 0xe720) = cb;
        s[0x58] |= 128;
        return;
    }

    short x = target_0220b5de[(source + 25) * 32];
    short y = target_021f44b0(s, source);
    short a = target_0200eed4(WIDGET(source));
    short b = target_0200eeec(WIDGET(source));
    int dx = x - a, dy = y - b;
    int distance = dy * dy + dx * dx;
    unsigned short time;
    for (time = 2; time <= 8; ++time)
        if (distance < (time * 32) * (time * 32))
            break;
    target_0200f084(WIDGET(source), x, y, time, 4);
    for (int i = 0; i < 24; ++i)
        CALLBACK(s + i * 368, 0x10b10) = target_020bfc00;
    MemberCallbackRecord cb = target_0220a244[106];
    cb.encodedThisAdjustment -= 112;
    CALLBACK(s + (source + 25) * 368, 0xe720) = cb;
    s[0x58] |= 128;
    target_021f6df4(s, source, 0);
}
