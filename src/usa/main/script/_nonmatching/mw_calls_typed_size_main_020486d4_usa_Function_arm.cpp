/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdWaitControl main_020486d4_usa_Function
#define gTouchInput target_020c97d8
#define GetTouchPosition target_020059b4
#define IsTouchDown target_020059d8
#define GetTouchHistoryEntry target_02005950
#define DetectSlotUse target_0204cf50
#define JumpToScriptLabel target_02034f04
#define SetControlVisibility target_0200ea20
#define gTutorialScript target_021cc990
#define ReadScriptBoolean target_0204c52c
#define GetInputStateByte811 target_020059e0
#define IsButtonJustPressed target_020059e8
#define IsButtonJustReleased target_02005a2c
#define SetSpritePulse target_0200fab4
#define gScriptOperands target_021cc99c
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;
typedef unsigned int u32;

#define I32(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define U16(p, o) (*(u16 *)((u8 *)(p) + (o)))
#define S16(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define VT(o, off) (*(void ***)(o))[(off) / 4]

typedef int (*Fn1)(u8 *);
typedef int (*Fn2)(u8 *, int);
typedef int (*Fn3)(u8 *, int, int);

extern "C" void ReadScriptBoolean(u8 *, u8 *, void *, int);
extern "C" u8 *GetTouchPosition(void *);
extern "C" int IsTouchDown(void *);
extern "C" int GetInputStateByte811(void *);
extern "C" u8 *GetTouchHistoryEntry(void *, int);
extern "C" int IsButtonJustPressed(void *, int);
extern "C" int IsButtonJustReleased(void *, int);
extern "C" int DetectSlotUse(u8 *, int, int, int, int, u8 *, u8 *, u8 *, int, int, int);
extern "C" void SetSpritePulse(u8 *, int, int);
extern "C" void JumpToScriptLabel(void *, int, int);
extern "C" void SetControlVisibility(u8 *, int);
extern "C" u8 gScriptOperands[];
extern "C" u8 gTouchInput[];
extern "C" u8 gTutorialScript[];

extern "C" int ScriptCmdWaitControl(u8 *self) {
  self[0xd5] = 1;
  if (*(u8 *)(I32(self, 8) + 0x20) & 0x80)
    return 0;
  u8 flag43 = 0;
  u8 b42, b41, b40;
  ReadScriptBoolean(self, &flag43, gScriptOperands, 0);
  int count = 0;
  int result = 0;
  int found = -1;
  for (int i = 0; i < 4; i++) {
    u8 *obj = (u8 *)I32(self, 0x128 + i * 8);
    if (obj == 0)
      continue;
    u8 *fl = self + 0x12d + i * 8;
    obj[0x20] = (obj[0x20] & ~0x80) | ((*fl & 1) << 7);
    obj = (u8 *)I32(self, 0x128 + i * 8);
    obj[0x21] = (obj[0x21] & ~2) | ((!(*fl & 1)) << 1);
    count++;
    b42 = (((u8 *)I32(self, 0x128 + i * 8))[0x21] & 0x20) != 0;
    b41 = (((u8 *)I32(self, 0x128 + i * 8))[0x21] & 0x10) != 0;
    b40 = (((u8 *)I32(self, 0x128 + i * 8))[0x21] & 0x40) != 0;
    int r = 0;
    if (!(((u8 *)I32(self, 0x128 + i * 8))[0x21] & 8)) {
      int s2c = 0;
      if (U16(GetTouchPosition(gTouchInput), 4) != 0) {
        u8 *o = (u8 *)I32(self, 0x128 + i * 8);
        if (((Fn1)VT(o, 0x2c))(o))
          s2c = 1;
      }
      int fpv = U16(GetTouchPosition(gTouchInput), 4) != 0;
      int sb = (*fl >> 5) & 1;
      int a24 = IsTouchDown(gTouchInput);
      int a0 = GetInputStateByte811(gTouchInput);
      r = DetectSlotUse(self, fpv, s2c, a24, a0, &b42, &b41, &b40, sb == 0, (*fl >> 4) & 1, sb);
    } else {
      u32 n = I32(gTouchInput, 4) + 1;
      if (n > 0x78)
        n = 0x78;
      for (int k = n - 2; k >= 0; k--) {
        int s28 = 0;
        if (U16(GetTouchHistoryEntry(gTouchInput, k), 4) != 0) {
          u8 *o = (u8 *)I32(self, 0x128 + i * 8);
          if (((Fn2)VT(o, 0x30))(o, k))
            s28 = 1;
        }
        int s20 = U16(GetTouchHistoryEntry(gTouchInput, k), 4) != 0;
        int fb = (*fl >> 5) & 1;
        int s1c = IsButtonJustPressed(gTouchInput, k);
        int a = IsButtonJustReleased(gTouchInput, k);
        r = DetectSlotUse(self, s20, s28, s1c, a, &b42, &b41, &b40, fb == 0, (*fl >> 4) & 1, fb);
        if (r)
          break;
      }
    }
    if (r == 0)
      continue;
    if (*fl & 8) {
      u8 *o = (u8 *)I32(self, 0x128 + i * 8);
      u8 *o2 = (u8 *)I32(o, 8);
      if (o2) {
        o2[0x20] = (o2[0x20] & ~0x80) | (((o[0x20] & 0x80) != 0) << 7);
        o = (u8 *)I32(self, 0x128 + i * 8);
        o2[0x21] = (o2[0x21] & ~2) | (((o[0x21] & 2) != 0) << 1);
      }
    }
    found = i;
    if (*fl & 2)
      SetSpritePulse((u8 *)I32(self, 0x128 + i * 8), 0, 0);
    if (self[0x12c + i * 8] != 0xff)
      JumpToScriptLabel(gTutorialScript, self[0x12c + i * 8], 0);
    result = 0;
    break;
  }
  if (found == -1 && self[0xd6] != 0xff && IsTouchDown(gTouchInput)) {
    SetControlVisibility(self, 0);
    int y = S16(GetTouchPosition(gTouchInput), 2);
    int x = S16(GetTouchPosition(gTouchInput), 0);
    u8 *o = (u8 *)I32(self, 8);
    int r = ((Fn3)VT(o, 0x3c))(o, x, y);
    SetControlVisibility(self, 1);
    if (r == 0) {
      I32(self, 0x148) = 0;
    } else {
      I32(self, 0x148) = r;
      found = 4;
      JumpToScriptLabel(gTutorialScript, self[0xd6], 0);
    }
  }
  if (found == -1 && flag43 && U16(GetTouchPosition(gTouchInput), 4) != 0) {
    found = 5;
    result = 1;
  }
  if (count != 0 && found == -1)
    return 0;
  self[0xd5] = 0;
  return result;
}
