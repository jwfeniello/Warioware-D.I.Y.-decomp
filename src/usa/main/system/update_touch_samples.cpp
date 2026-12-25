#include "wwdiy/scene_manager.h"
#include "wwdiy/system.h"
typedef unsigned short u16;

extern "C" {
extern LidHolder gLid;
extern TouchSample gEmptyTouchSample;
u16 TP_GetLatestIndexInAuto(void);
void TP_GetCalibratedPoint(TouchSample *to, const TouchSample *from);
int WrapTouchHistoryIndex(int index);
void CopyTouchSample(TouchSample *to, const TouchSample *from);
TouchSample *GetTouchHistoryEntry(TouchInput *touch, int age);
int abs(int);
}

#define SHORTEST_TOUCH 3               /* shorter presses and gaps are filtered out */
#define MAX_JITTER 2                   /* pixels the resting pen may move */
/* The ring index of this frame's sample i, from the oldest. */
#define NEW_SAMPLE(i) WrapTouchHistoryIndex(touch->newest + 1 + (i))
/* A sample's x (axis 0) or y (axis 1). */
#define COORDINATE(sample) (axis == 0 ? &(sample)->x : &(sample)->y)

/* Once a frame: takes the samples the touch panel took since the last one,
 * calibrates and filters them:
 *  - samples without a measured position, or with the pen up, get the
 *    position before them;
 *  - presses and gaps of fewer than SHORTEST_TOUCH samples are removed, and
 *    the last sample before the pen goes up takes the position before it;
 *  - while the pen rests (all samples within MAX_JITTER pixels of the last
 *    frame's) every sample gets the same position: the old one, or the one
 *    measured most often, moved by at most one pixel a frame.
 * The panel's sample under way counts as one more while filtering. Without
 * a playback, samples after the pen first went down or up in this frame
 * repeat it (so a frame holds at most one change), and while the lid is
 * closed all are empty. Then sets the newest sample, `pressed` and `released`, and
 * steps a recording that is played back. */
extern "C" void UpdateTouchSamples(TouchInput *touch) {
    if (touch->paused)
        return;
    bool wasDown = touch->latest.down != 0;
    TouchSample old = touch->latest;
    int raw = TP_GetLatestIndexInAuto();
    int newest = raw - 1;
    if (newest < 0)
        newest += TOUCH_HISTORY;
    if (touch->newest == -1)
        touch->newest = newest - 1;
    if (touch->newest < 0)
        touch->newest += TOUCH_HISTORY;
    int count = newest - touch->newest;
    if (count < 0)
        count += TOUCH_HISTORY;
    touch->newSamples = count;

    for (int i = 0; i < count; i++) {
        int index = NEW_SAMPLE(i);
        TP_GetCalibratedPoint(&touch->history[index], &touch->history[index]);
        if (touch->history[index].down) {
            if (touch->history[index].invalid == 0)
                CopyTouchSample(&touch->latest, &touch->history[index]);
            else
                CopyTouchSample(&touch->history[index], &touch->latest);
        } else {
            touch->history[index].x = touch->latest.x;
            touch->history[index].y = touch->latest.y;
            touch->latest.down = touch->history[index].down;
            touch->latest.invalid = touch->history[index].invalid;
        }
    }
    TouchSample current;
    TP_GetCalibratedPoint(&current, &touch->history[raw]);
    if (current.down) {
        if (current.invalid)
            CopyTouchSample(&current, &touch->latest);
    } else {
        current.x = touch->latest.x;
        current.y = touch->latest.y;
    }

    bool previous = wasDown;
    int run = TOUCH_HISTORY;
    for (int i = 0; i < count + 1; i++) {
        int index = NEW_SAMPLE(i);
        TouchSample *sample = i != count ? &touch->history[index] : &current;
        if ((sample->down != 0) != previous) {
            if (run < SHORTEST_TOUCH) {
                for (int j = i - run; j < i; j++) {
                    int to = NEW_SAMPLE(j);
                    int from = WrapTouchHistoryIndex(touch->newest + j);
                    CopyTouchSample(&touch->history[to], &touch->history[from]);
                }
                if (sample->down == 0)
                    CopyTouchSample(sample, &touch->history[WrapTouchHistoryIndex(index - 1)]);
            }
            run = 1;
        } else {
            run++;
        }
        previous = sample->down != 0;
    }

    if (wasDown) {
        for (int i = 1; i < count + 1; i++) {
            int index = NEW_SAMPLE(i);
            int before = WrapTouchHistoryIndex(index - 1);
            TouchSample *sample = i != count ? &touch->history[index] : &current;
            if (sample->down == 0 && touch->history[before].down != 0) {
                if (i - 1 < 1) {
                    touch->history[before].x = old.x;
                    touch->history[before].y = old.y;
                } else {
                    int older = WrapTouchHistoryIndex(before - 1);
                    touch->history[before].x = touch->history[older].x;
                    touch->history[before].y = touch->history[older].y;
                }
            }
            if (sample->down == 0) {
                sample->x = touch->history[before].x;
                sample->y = touch->history[before].y;
            }
        }
    }

    bool still = wasDown;
    bool steady = true;
    for (int i = 0; i < count; i++) {
        TouchSample *sample = &touch->history[NEW_SAMPLE(i)];
        int dx = abs(sample->x - old.x);
        int dy = abs(sample->y - old.y);
        if (sample->down) {
            if (dx > MAX_JITTER || dy > MAX_JITTER) {
                steady = false;
                still = false;
                break;
            }
            if (wasDown && (dx > 1 || dy > 1)) {
                still = false;
                break;
            }
        }
    }

    if (steady) {
        for (int axis = 0; axis < 2; axis++) {
            int best = -1;
            u16 value = 0;
            u16 *oldPosition = COORDINATE(&old);
            if (still) {
                value = *oldPosition;
            } else {
                for (int i = 0; i < count; i++) {
                    TouchSample *sample = &touch->history[NEW_SAMPLE(i)];
                    u16 *position = COORDINATE(sample);
                    int votes = 0;
                    if (sample->down) {
                        for (int k = 0; k < i; k++) {
                            TouchSample *other = &touch->history[NEW_SAMPLE(k)];
                            u16 *otherPosition = COORDINATE(other);
                            if (other->down && other->invalid == 0 && *otherPosition == *position)
                                votes++;
                        }
                        if (old.down && old.invalid == 0 && *oldPosition == *position)
                            votes += count;
                        if (votes >= best) {
                            best = votes;
                            value = *position;
                        }
                    }
                }
                if (best >= 0) {
                    if (value > *oldPosition + 1)
                        value = *oldPosition + 1;
                    else if (value < *oldPosition - 1)
                        value = *oldPosition - 1;
                }
            }
            if (steady && (best >= 0 || still)) {
                bool down = wasDown;
                for (int i = 0; i < count; i++) {
                    TouchSample *sample = &touch->history[NEW_SAMPLE(i)];
                    u16 *position = COORDINATE(sample);
                    if (sample->down)
                        down = true;
                    if (down)
                        *position = value;
                }
            }
        }
    }

    touch->newest = newest;
    if (touch->playing == 0) {
        bool changed = false;
        for (int i = touch->newSamples - 1; i >= 0; i--) {
            if (!changed) {
                if (wasDown == GetTouchHistoryEntry(touch, i)->down)
                    continue;
                changed = true;
                if (GetTouchHistoryEntry(touch, i)->down) {
                    for (i--; i >= 0; i--)
                        CopyTouchSample(GetTouchHistoryEntry(touch, i), GetTouchHistoryEntry(touch, i + 1));
                    break;
                } else {
                    if (i == touch->newSamples - 1)
                        continue;
                    for (; i >= 0; i--)
                        CopyTouchSample(GetTouchHistoryEntry(touch, i), GetTouchHistoryEntry(touch, i + 1));
                    break;
                }
            } else {
                if (wasDown == GetTouchHistoryEntry(touch, i)->down) {
                    for (; i >= 0; i--)
                        CopyTouchSample(GetTouchHistoryEntry(touch, i), GetTouchHistoryEntry(touch, i + 1));
                    break;
                }
            }
        }
        if (gLid.lid.screensOff || !gLid.lid.awake) {
            for (int i = touch->newSamples - 1; i >= 0; i--)
                CopyTouchSample(GetTouchHistoryEntry(touch, i), &gEmptyTouchSample);
        }
    }

    CopyTouchSample(&touch->latest, &touch->history[touch->newest]);
    touch->pressed = !wasDown && touch->latest.down;
    touch->released = wasDown && !touch->latest.down;
    touch->untouchedFrames++;
    if (touch->latest.down)
        touch->untouchedFrames = 0;
    if (touch->playing == 1) {
        int step = touch->samplesPerFrame;
        int end = touch->playbackLength - step;
        if (touch->playback && touch->playbackPosition < end) {
            bool wasPlayedDown = touch->playback[touch->playbackPosition].down != 0;
            touch->newSamples = step;
            touch->playbackPosition += touch->samplesPerFrame;
            touch->pressed = !wasPlayedDown && touch->playback[touch->playbackPosition].down;
            touch->released = wasPlayedDown && !touch->playback[touch->playbackPosition].down;
            if (touch->playbackPosition >= end) {
                touch->playback = 0;
                touch->playbackPosition = 0;
                touch->playbackLength = 0;
                touch->samplesPerFrame = 0;
                touch->playing = 0;
            }
        }
    }
}
