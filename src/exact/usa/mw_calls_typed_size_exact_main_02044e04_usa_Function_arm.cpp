/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScrollMessagePanel main_02044e04_usa_Function
#define SetControlVisibility target_0200ea20
#define AnimatePanelGuideSpriteLeft target_02045294
#define AnimatePanelGuideSpriteRight target_020454a4
#define MovePanelObjectByOffset target_0204585c
#define SetScenePanelState target_020456c8
#define ComputeMessageScrollPosition target_02045c58
#define UploadSpriteFrame target_02045a08
#define LoadPaletteFile_02007a6c target_02007a6c
#define LoadTwoResources target_0200136c
#define FlushPendingStreamIfNeeded target_02044db0
#define ResetMessageScrollState target_02045c94
#define MeasureMessageWidth target_02042fa0
#define GetAbsoluteY target_0200eeec
#define LinearInterpolate target_0200c4b8
#define PlaySoundEffect target_02005ba4
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;

#define U8(p, o) (*(u8 *)((u8 *)(p) + (o)))
#define S16(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define S32(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define PTR(p, o) (*(u8 **)((u8 *)(p) + (o)))

struct Msg {
  u16 type;
  u16 pad;
  s32 arg;
  u8 pad2[0x1c];
  u8 result;
};

typedef void (*Handler)(void *, void *);

struct Listener {
  virtual void Notify(void *);
};
typedef void (Listener::*Callback)(void *);
struct Owner {
  u8 pad0[0x58];
  Listener *self; /* 0x58 */
  u8 pad1[0xa4 - 0x5c];
  Callback cb; /* 0xa4 */
};

struct Flags { u8 b0 : 1; u8 b1 : 1; u8 b2 : 1; u8 b3 : 1; u8 rest : 4; };

struct Obj {
  u8 pad0[0x13f2];
  u8 rows; /* 0x13f2 */
  u8 pad1[2];
  u8 sel; /* 0x13f5 */
  u8 state[4]; /* 0x13f6 */
  s16 y; /* 0x13fa */
  s16 y2; /* 0x13fc */
};

extern "C" {
extern u8 target_020c21b0[];
extern u8 target_021a0a90[];
extern u8 target_021a0a78[];
extern u8 target_020c2218[];
extern s16 target_020b8104[];
extern u8 target_0219f010[];
void LoadTwoResources(void *);
void FlushPendingStreamIfNeeded(void *);
void ResetMessageScrollState(void *);
void SetControlVisibility(void *, int);
u32 MeasureMessageWidth(s32, int);
void ComputeMessageScrollPosition(void *);
int AnimatePanelGuideSpriteLeft(void *, int);
int AnimatePanelGuideSpriteRight(void *, int);
int SetScenePanelState(void *, int);
void MovePanelObjectByOffset(void *, void *, Msg *, int, int);
void UploadSpriteFrame(void *, int, int);
void LoadPaletteFile_02007a6c(void *, void *, int, int, int);
int GetAbsoluteY(void *);
int LinearInterpolate(int, int, int, int, int);
void PlaySoundEffect(void *, int);

void ScrollMessagePanel(u8 *obj, Msg *msg) {
  LoadTwoResources(target_020c21b0);
  switch (msg->type) {
  case 0:
    FlushPendingStreamIfNeeded(obj);
    ResetMessageScrollState(obj);
    break;
  case 1:
    U8(obj, 0x1400) |= 0x10;
    SetControlVisibility(obj + 0x7a8, 1);
    break;
  case 2:
    S32(obj, 0x13e8) = msg->arg & 0xff;
    break;
  case 3:
    U8(obj, 0x13f0) = msg->arg;
    break;
  case 4: {
    u32 r = MeasureMessageWidth(S32(obj, 0x1394) + S32(obj, 0x13e4), 1);
    ComputeMessageScrollPosition(obj);
    Obj *o = (Obj *)obj;
    o->y -= 2;
    u32 lim = o->rows * 8 - 0x10;
    if (r < lim)
      o->y = o->y + (s16)((lim - r) / 2);
    o->y2 = o->y;
    break;
  }
  case 5: {
    SetControlVisibility(obj + 0x1a8, msg->arg != 0);
    if (((Flags *)(obj + 0x1c8))->b3) {
      AnimatePanelGuideSpriteLeft(obj, 1);
      AnimatePanelGuideSpriteRight(obj, 1);
      SetScenePanelState(obj, 1);
    } else {
      AnimatePanelGuideSpriteLeft(obj, 0);
      AnimatePanelGuideSpriteRight(obj, 0);
      SetScenePanelState(obj, 0);
    }
    break;
  }
  case 6:
    MovePanelObjectByOffset(obj, obj + 0x1a8, msg, 0, 0);
    break;
  case 7: {
    Obj *o = (Obj *)obj;
    o->state[o->sel] &= ~1;
    UploadSpriteFrame(obj, o->sel, o->state[o->sel]);
    {
      s32 a = msg->arg;
      o->sel = a;
      UploadSpriteFrame(obj, a & 0xff, o->state[a & 0xff]);
    }
    ComputeMessageScrollPosition(obj);
    LoadPaletteFile_02007a6c(target_021a0a90, target_020c2218, 0x190, (U8(obj, 0x13f5) << 5) + 0x10, 0xe);
    LoadPaletteFile_02007a6c(target_021a0a78, target_020c2218, 0x190, (U8(obj, 0x13f5) << 5) + 0x10, 0xe);
    break;
  }
  case 8:
    if (AnimatePanelGuideSpriteLeft(obj, msg->arg & 0xff))
      msg->result = 1;
    if (AnimatePanelGuideSpriteRight(obj, msg->arg & 0xff))
      msg->result = 1;
    break;
  case 9:
    if (AnimatePanelGuideSpriteLeft(obj, msg->arg & 0xff))
      msg->result = 1;
    break;
  case 10:
    MovePanelObjectByOffset(obj, obj + 0x280, msg, 0x80, 0x60);
    break;
  case 11:
    if (AnimatePanelGuideSpriteRight(obj, msg->arg & 0xff))
      msg->result = 1;
    break;
  case 12:
    MovePanelObjectByOffset(obj, obj + 0x3f0, msg, 0x80, 0x60);
    break;
  case 13:
    if (SetScenePanelState(obj, msg->arg & 0xff))
      msg->result = 1;
    break;
  case 15: {
    int v = LinearInterpolate(GetAbsoluteY(obj + 0x1a8), -0x50, 0x4a, -3, 9);
    MovePanelObjectByOffset(obj, obj + 0x560, msg, 0, (s16)v);
    break;
  }
  case 17: {
    int on = msg->arg != 0;
    SetControlVisibility(obj + 0x918, on);
    SetControlVisibility(obj + 0xa88, on);
    break;
  }
  case 18:
    if (S32(obj, 0x13dc) >= 0)
      S32(obj, 0x13e0) = S32(obj, 0x13dc) + 1;
    break;
  case 19:
  case 20:
  case 21: {
    Owner *w = (Owner *)obj;
    if (w->self == 0 || w->cb == 0)
      break;
    (w->self->*w->cb)(obj);
    break;
  }
  case 22:
    if ((u32)msg->arg < 9)
      PlaySoundEffect(obj + 0xc0, target_020b8104[msg->arg]);
    break;
  case 23:
    target_0219f010[0xd3] = msg->arg != 0;
    break;
  }
}
}
