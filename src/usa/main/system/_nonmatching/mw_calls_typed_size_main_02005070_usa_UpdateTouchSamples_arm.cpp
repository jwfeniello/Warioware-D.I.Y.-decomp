/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateTouchSamples main_02005070_usa_UpdateTouchSamples
#define CopyTouchSample target_02004fdc
#define GetTouchHistoryEntry target_02005950
#define gLid target_021a2b3c
#define TP_GetCalibratedPoint target_0209af24
#define Abs_020a7c48 target_020a7c48
#define gEmptyTouchSample target_020b7500
#define GetTouchStateField10 target_0209ad28
#define WrapTouchHistoryIndex target_02005000
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;

struct Sample {
    u16 x, y, touch, valid;
};

struct Touch {
    int cur;
    int count;
    Sample samples[256];
    Sample latest;
    u8 pressed;
    u8 released;
    u8 paused;
    u8 pad;
    int playing;
    int idle;
    Sample *script;
    int scriptPos;
    int scriptEnd;
    int scriptStep;
};

extern "C" {
extern u8 gLid[];
extern Sample gEmptyTouchSample;
int GetTouchStateField10(void);
int WrapTouchHistoryIndex(int);
void TP_GetCalibratedPoint(Sample *, Sample *);
void CopyTouchSample(Sample *, Sample *);
Sample *GetTouchHistoryEntry(Touch *, int);
int Abs_020a7c48(int);
}

#define W(n) WrapTouchHistoryIndex(n)
#define S(n) (&t->samples[n])

// Reads the new touch panel samples since the last frame and smooths them:
// short press/release glitches are removed, released samples keep the last
// position, and a nearly still stylus is pinned to its most common position.
extern "C" void UpdateTouchSamples(Touch *t) {
    struct {
        Sample cur;
        Sample saved;
    } f;
    if (t->paused)
        return;
    int wasDown = t->latest.touch != 0;
    for (int i = 0; i < 4; ++i)
        (&f.saved.x)[i] = (&t->latest.x)[i];
    int raw = GetTouchStateField10();
    int last = raw - 1;
    if (last < 0)
        last += 0x100;
    if (t->cur == -1)
        t->cur = last - 1;
    if (t->cur < 0)
        t->cur += 0x100;
    int n = last - t->cur;
    if (n < 0)
        n += 0x100;
    t->count = n;

    for (int i = 0; i < n; ++i) {
        int idx = W(t->cur + 1 + i);
        Sample *p = S(idx);
        TP_GetCalibratedPoint(p, p);
        if (S(idx)->touch) {
            if (S(idx)->valid == 0)
                CopyTouchSample(&t->latest, p);
            else
                CopyTouchSample(p, &t->latest);
        } else {
            S(idx)->x = t->latest.x;
            S(idx)->y = t->latest.y;
            t->latest.touch = S(idx)->touch;
            t->latest.valid = S(idx)->valid;
        }
    }
    TP_GetCalibratedPoint(&f.cur, S(raw));
    if (f.cur.touch) {
        if (f.cur.valid)
            CopyTouchSample(&f.cur, &t->latest);
    } else {
        f.cur.x = t->latest.x;
        f.cur.y = t->latest.y;
    }

    int prev = wasDown;
    int run = 0x100;
    for (int i = 0; i < n + 1; ++i) {
        int idx = W(t->cur + 1 + i);
        Sample *p = i != n ? S(idx) : &f.cur;
        if ((p->touch != 0) == prev) {
            ++run;
        } else {
            if (run < 3) {
                for (int j = i - run; j < i; ++j) {
                    int a = W(t->cur + 1 + j);
                    int b = W(t->cur + j);
                    CopyTouchSample(S(a), S(b));
                }
                if (p->touch == 0)
                    CopyTouchSample(p, S(W(idx - 1)));
            }
            run = 1;
        }
        prev = p->touch != 0;
    }

    if (wasDown) {
        for (int i = 1; i < n + 1; ++i) {
            int idx = W(t->cur + 1 + i);
            int before = W(idx - 1);
            Sample *p = i != n ? S(idx) : &f.cur;
            if (p->touch == 0 && S(before)->touch != 0) {
                if (i - 1 < 1) {
                    S(before)->x = f.saved.x;
                    S(before)->y = f.saved.y;
                } else {
                    int k = W(before - 1);
                    S(before)->x = S(k)->x;
                    S(before)->y = S(k)->y;
                }
            }
            if (p->touch == 0) {
                p->x = S(before)->x;
                p->y = S(before)->y;
            }
        }
    }

    int steady = 1;
    int still = wasDown;
    for (int i = 0; i < n; ++i) {
        int idx = W(t->cur + 1 + i);
        Sample *p = S(idx);
        int dx = Abs_020a7c48(p->x - f.saved.x);
        int dy = Abs_020a7c48(p->y - f.saved.y);
        if (p->touch) {
            if (dx > 2 || dy > 2) {
                steady = 0;
                still = 0;
                break;
            }
            if (wasDown && (dx > 1 || dy > 1)) {
                still = 0;
                break;
            }
        }
    }

    if (steady) {
        for (int axis = 0; axis < 2; ++axis) {
            int best = -1;
            u16 *sv = axis == 0 ? &f.saved.x : &f.saved.y;
            u16 val = 0;
            if (still) {
                val = *sv;
            } else {
                for (int i = 0; i < n; ++i) {
                    Sample *p = S(W(t->cur + 1 + i));
                    u16 *pc = axis == 0 ? &p->x : &p->y;
                    int cnt = 0;
                    if (p->touch) {
                        for (int k = 0; k < i; ++k) {
                            Sample *q = S(W(t->cur + 1 + k));
                            u16 *qc = axis == 0 ? &q->x : &q->y;
                            if (q->touch && q->valid == 0 && *qc == *pc)
                                ++cnt;
                        }
                        if (f.saved.touch && f.saved.valid == 0 && *sv == *pc)
                            cnt += n;
                        if (cnt >= best) {
                            best = cnt;
                            val = *pc;
                        }
                    }
                }
                if (best >= 0) {
                    int v = *sv;
                    if (val > v + 1)
                        val = (u16)(v + 1);
                    else if (val < v - 1)
                        val = (u16)(v - 1);
                }
            }
            if (steady && (best >= 0 || still)) {
                int any = wasDown;
                for (int i = 0; i < n; ++i) {
                    Sample *p = S(W(t->cur + 1 + i));
                    u16 *pc = axis == 0 ? &p->x : &p->y;
                    if (p->touch)
                        any = 1;
                    if (any)
                        *pc = val;
                }
            }
        }
    }

    t->cur = last;
    if (t->playing == 0) {
        int found = 0;
        int i = t->count - 1;
        for (; i >= 0; --i) {
            if (found == 0) {
                if (GetTouchHistoryEntry(t, i)->touch == wasDown)
                    continue;
                found = 1;
                if (GetTouchHistoryEntry(t, i)->touch) {
                    for (--i; i >= 0; --i)
                        CopyTouchSample(GetTouchHistoryEntry(t, i), GetTouchHistoryEntry(t, i + 1));
                    break;
                }
                if (i == t->count - 1)
                    continue;
                for (; i >= 0; --i)
                    CopyTouchSample(GetTouchHistoryEntry(t, i), GetTouchHistoryEntry(t, i + 1));
                break;
            } else {
                if (GetTouchHistoryEntry(t, i)->touch != wasDown)
                    continue;
                for (; i >= 0; --i)
                    CopyTouchSample(GetTouchHistoryEntry(t, i), GetTouchHistoryEntry(t, i + 1));
                break;
            }
        }
        if (gLid[4] != 0 || (gLid[5] & 1) == 0) {
            for (int k = t->count - 1; k >= 0; --k)
                CopyTouchSample(GetTouchHistoryEntry(t, k), &gEmptyTouchSample);
        }
    }

    CopyTouchSample(&t->latest, S(t->cur));
    t->pressed = (!wasDown && t->latest.touch) ? 1 : 0;
    t->released = (wasDown && !t->latest.touch) ? 1 : 0;
    t->idle++;
    if (t->latest.touch)
        t->idle = 0;
    if (t->playing != 1)
        return;
    int step = t->scriptStep;
    int lim = t->scriptEnd - step;
    if (t->script == 0)
        return;
    if (t->scriptPos >= lim)
        return;
    u16 down = t->script[t->scriptPos].touch;
    t->count = step;
    int was = down != 0;
    t->scriptPos = t->scriptPos + t->scriptStep;
    t->pressed = (!was && t->script[t->scriptPos].touch) ? 1 : 0;
    t->released = (was && t->script[t->scriptPos].touch == 0) ? 1 : 0;
    if (t->scriptPos >= lim) {
        t->script = 0;
        t->scriptPos = 0;
        t->scriptEnd = 0;
        t->scriptStep = 0;
        t->playing = 0;
    }
}
