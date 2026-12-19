/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AdvanceKeyframes main_0200cdc4_usa_AdvanceKeyframes
#define EvaluateAnimationCurve target_0200cb10
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

struct Key {
  u16 time;
  s16 v2;
  s16 v4;
  s16 v6;
  s16 v8;
  u8 interp;
  u8 flags;
};

struct Track {
  s32 time;
  s32 frac;
  u8 mode;
  u8 pad9;
  u16 loopStart;
  s32 speed;
  s16 index;
  s16 v12;
  s16 v14;
  s16 v16;
  s16 events;
  s16 v1a;
  u8 state;
  u8 pad1d[3];
  Key *keys;
  u32 count;
};

extern "C" s16 EvaluateAnimationCurve(int, int, int, int, int, int);

/* Advances a motion (WidgetMotion) by `dt` ticks times its speed, backwards
 * when it is reversed; nothing while it is paused. Walks over the keyframes
 * on the way and counts those with the event flag, wraps around at the end
 * if it loops, or else stops on the last (first) keyframe and sets the
 * at-end (at-start) state bit. The offset is interpolated between the two
 * keyframes around the new time with the earlier one's curve; the cell
 * animation, the shown, locked and play-once bits come from the earlier one,
 * and its sound when a keyframe was passed. */
extern "C" void AdvanceKeyframes(Track *t, int dt) {
  if (t->mode & 4)
    return;
  if (dt == 0)
    return;
  int first = (t->index == -2);
  if (t->mode & 1)
    dt = -dt;
  else if (t->index < 0)
    t->index = 0;
  t->time += (dt * t->speed) / 4096;
  t->events = 0;
  t->state &= ~0x18;
  t->v1a = -1;
  int idx;
  Key *cur, *nxt;
  for (;;) {
    if (dt >= 0) {
      while ((u32)(idx = t->index) < t->count - 1) {
        if (first) {
          if (!(t->state & 0x20) || t->keys[idx].time >= t->loopStart) {
            if (t->keys[idx].flags & 8)
              t->events++;
          }
        }
        idx = t->index;
        Key *k = t->keys;
        if (t->time < (k[idx + 1].time << 12)) {
          cur = &k[idx];
          nxt = &k[idx + 1];
          goto found;
        }
        t->index = idx + 1;
        first = 1;
      }
    } else {
      while ((idx = t->index) >= 0) {
        if (first) {
          if (t->keys[idx].flags & 8)
            t->events++;
        }
        idx = t->index;
        Key *k = t->keys;
        if (t->time >= (k[idx].time << 12)) {
          cur = &k[idx];
          nxt = &k[idx + 1];
          goto found;
        }
        t->index = idx - 1;
        first = 1;
      }
    }
    if (!(t->mode & 2))
      break;
    if (dt >= 0) {
      if (first) {
        if (t->keys[idx].flags & 8)
          t->events++;
      }
      t->time = t->time - (t->keys[t->count - 1].time << 12);
      t->time = t->time + t->loopStart;
      t->state |= 0x20;
      t->index = 0;
    } else {
      t->time = t->time + (t->keys[t->count - 1].time << 12);
      t->state |= 0x20;
      t->index = t->count - 1;
    }
  }
  if (dt >= 0) {
    t->time = t->keys[t->count - 1].time << 12;
    t->index = t->count - 1;
    if (first)
      t->state |= 0x10;
  } else {
    t->time = t->keys[0].time << 12;
    t->index = -1;
    if (first)
      t->state |= 8;
  }
  int i = t->index;
  if (i < 0)
    i = 0;
  if (first) {
    if (t->keys[i].flags & 8)
      t->events++;
  }
  t->v12 = t->keys[i].v2;
  t->v14 = t->keys[i].v4;
  t->v16 = t->keys[i].v6;
  t->state = (t->state & ~1) | ((t->keys[i].flags & 1) ? 1 : 0);
  t->state = (t->state & ~2) | ((t->keys[i].flags & 2) ? 2 : 0);
  if (first)
    t->v1a = t->keys[i].v8;
  t->state = (t->state & ~4) | ((t->keys[i].flags & 4) ? 4 : 0);
  t->frac = 0;
  return;
found:
  t->v12 = cur->v2;
  t->state = (t->state & ~4) | ((cur->flags & 4) ? 4 : 0);
  t->v14 = EvaluateAnimationCurve(cur->interp, t->time >> 12, cur->time, nxt->time,
                           cur->v4, nxt->v4);
  t->v16 = EvaluateAnimationCurve(cur->interp, t->time >> 12, cur->time, nxt->time,
                           cur->v6, nxt->v6);
  t->state = (t->state & ~1) | ((cur->flags & 1) ? 1 : 0);
  t->state = (t->state & ~2) | ((cur->flags & 2) ? 2 : 0);
  if (first)
    t->v1a = cur->v8;
  t->frac = t->time - (t->keys[t->index].time << 12);
}
