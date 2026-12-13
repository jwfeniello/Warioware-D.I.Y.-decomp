/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateMask main_02045e6c_usa_Function
#define GetAbsoluteX target_0200eed4
#define GetAbsoluteY target_0200eeec
#define GetScanlineWindowBounds target_02046298
#define LinearInterpolate target_0200c4b8
#define SetMaskBrightness target_020468f8
#define AdvanceComponentTimeIfActive target_0200df2c
#define DrawMaskRoundedRect target_0204656c
#define DrawCircleScanlineWindow target_02046620
#define DrawTextRowGradient target_0204668c
#define SetTextRowWindows target_02046700
#define SetControlVisibility target_0200ea20
#define DrawCircleTextRowWindows target_0204647c
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;

class Target {};
typedef void (Target::*Callback)(MenuMask *);

/* A keyframe of the motion: the frame it ends at. */
struct Frame {
  u16 end;
  u8 pad[10];
};

/* The mask's motion (at 0x24): its time, and its keyframes at + 0x20. */
struct Motion {
  s32 time;
  u8 pad04[0x1c];
  Frame *frames;
  s32 count;
};

/* Bit 0 of byte 0x40 (MenuMask.unknown40) and of byte 0x21 (flags21). */
struct Bit0 {
  u8 set : 1;
  u8 rest : 7;
};

/* MenuMask.receiver and done as C++ types, for the call. */
struct Owner {
  u8 pad00[0x58];
  Target *target;
  u8 pad5c[0xb4 - 0x5c];
  Callback cb;
};

/* k (20.12) times a size. */
#define SCALE(k, v) ((u16)((s32)((k) * (v)) / 4096))

extern "C" {
void AdvanceComponentTimeIfActive(void *);
int LinearInterpolate(s32, int, int, int, int);
void SetMaskBrightness(MenuMask *, int);
int GetAbsoluteX(void *);
int GetAbsoluteY(void *);
void DrawMaskRoundedRect(MenuMask *, int, int, u32, u32, u32);
void DrawCircleScanlineWindow(MenuMask *, int, int, u32);
void DrawTextRowGradient(MenuMask *, int, int, u32, u32);
void SetTextRowWindows(MenuMask *, int, int, u32, u32);
void SetControlVisibility(void *, int);
void DrawCircleTextRowWindows(MenuMask *);
void GetScanlineWindowBounds(MenuMask *, s32 *, s32 *, s32 *, s32 *);

/* The mask's update (CMask). Clears the row transfer; then, while visible
 * and active: during a transition (mode) it flips the row buffer, darkens
 * the screen outside by up to 8 (SetMaskBrightness) and draws the shape
 * scaled between `scale` times and 1 (opening) or the other way
 * (closing); at the end a closing mask hides, the mode goes back to idle
 * and `done` is called. Without a transition it redraws while its motion
 * runs. Then it writes the shape's bounding box into its display window's
 * rectangle. */
void UpdateMask(MenuMask *mask) {
  AdvanceComponentTimeIfActive(mask);
  gMenuDisplayWindows.transferOn = 0;
  gMenuDisplayWindows.transferSource = 0;
  gMenuDisplayWindows.transferTarget = 0;
  gMenuDisplayWindows.transferMode = 0;
  gMenuDisplayWindows.transfer259 = 1;
  if (!MENU_CONTROL_BITS(mask)->visible)
    return;
  if (!((Bit0 *)&mask->unknown40)->set)
    return;
  if (mask->mode != MASK_IDLE) {
    int v = mask->buffer + 1;
    while (v > 1)
      v -= 2;
    while (v < 0)
      v += 2;
    mask->buffer = v;
    int t = 0x1000;
    switch (mask->mode) {
    case MASK_OPENING:
      t = LinearInterpolate(mask->timer, 0, mask->duration << 12, 0x1000, 0);
      break;
    case MASK_CLOSING:
      t = LinearInterpolate(mask->timer, 0, mask->duration << 12, 0, 0x1000);
      break;
    }
    SetMaskBrightness(mask, -((0x1000 - t) * 8) / 4096);
    /* 1 + t * (scale - 1), 20.12 */
    int k = t * -(1 - mask->scale) + 0x1000;
    if (MASK_BITS(mask)->enabled) {
      switch (mask->shape) {
      case MASK_SHAPE_ROUNDED_RECT: {
        int a = GetAbsoluteX(mask);
        int b = GetAbsoluteY(mask);
        DrawMaskRoundedRect(mask, a, b, SCALE(k, mask->halfWidth), SCALE(k, mask->halfHeight), SCALE(k, mask->radius));
        break;
      }
      case MASK_SHAPE_CIRCLE: {
        int a = GetAbsoluteX(mask);
        int b = GetAbsoluteY(mask);
        DrawCircleScanlineWindow(mask, a, b, SCALE(k, mask->radius));
        break;
      }
      case MASK_SHAPE_2: {
        int a = GetAbsoluteX(mask);
        int b = GetAbsoluteY(mask);
        DrawTextRowGradient(mask, a, b, SCALE(k, mask->halfWidth), SCALE(k, mask->halfHeight));
        break;
      }
      case MASK_SHAPE_RECT: {
        int a = GetAbsoluteX(mask);
        int b = GetAbsoluteY(mask);
        SetTextRowWindows(mask, a, b, SCALE(k, mask->halfWidth), SCALE(k, mask->halfHeight));
        break;
      }
      }
    }
    if (mask->timer >= mask->duration << 12) {
      if (mask->mode == MASK_CLOSING)
        SetControlVisibility(mask, 0);
      mask->mode = MASK_IDLE;
      Owner *owner = (Owner *)mask;
      if (owner->target != 0 && owner->cb != 0)
        (owner->target->*owner->cb)(mask);
      ((Bit0 *)&mask->flags21)->set = 0;
    }
  } else {
    Motion *motion = (Motion *)mask->motion;
    if (motion != 0 && ((Motion *)mask->motion)->time > 0) {
      if (motion->time < (motion->frames[motion->count - 1].end << 12))
        DrawCircleTextRowWindows(mask);
    }
  }
  if (mask->rowTarget == 0)
    return;
  MenuDisplayWindows *g = &gMenuDisplayWindows;
  if (MASK_BITS(mask)->mainScreen) {
    if (MASK_BITS(mask)->window0)
      GetScanlineWindowBounds(mask, &g->mainWindows[0][0], &g->mainWindows[0][1], &g->mainWindows[0][2], &g->mainWindows[0][3]);
    else
      GetScanlineWindowBounds(mask, &g->mainWindows[1][0], &g->mainWindows[1][1], &g->mainWindows[1][2], &g->mainWindows[1][3]);
  } else {
    if (MASK_BITS(mask)->window0)
      GetScanlineWindowBounds(mask, &g->subWindows[0][0], &g->subWindows[0][1], &g->subWindows[0][2], &g->subWindows[0][3]);
    else
      GetScanlineWindowBounds(mask, &g->subWindows[1][0], &g->subWindows[1][1], &g->subWindows[1][2], &g->subWindows[1][3]);
  }
}
}
