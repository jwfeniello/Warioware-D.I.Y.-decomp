/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetControlVisibility target_0200ea20
#define SetAnimationActive target_0200ee2c
#define SetControlPositionAndRefresh target_0200ef44
#define CountActiveMicrogameObjects target_020313b4
#define SetSpriteAnimationIndex target_0200aa2c
#define IsObjectRuleSlotUsed target_02030a34
#define ClearObjectNameEntry target_02030f94
#define GetMicrogameObjectSlotOrder target_02031618
#define InitCanvasSurface target_01ff82f0
#define RestartMicrogameRuntime target_01ff9d5c
#define MoveControlToControl target_0200ef78
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define PositionObjectSpriteOverlays target_02033068
#define ActivateButtonAndPlaySound target_02037bd4
#define ShowPromptTextFromRecord target_02037d3c
#define ResetEditorIdleTimer target_02039d3c
#define PositionObjectSelectionCursor target_021e9ab0
#define DrawSpriteLabel_021f17e0 target_021f17e0
#define ShowEditorCursorWidget target_02203568
#define PositionEditorPanel_02204278 target_02204278
#define FillTilemapRange target_02008e20
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

typedef unsigned int uint;
typedef unsigned char byte;
typedef unsigned char uchar;
typedef unsigned short ushort;
typedef unsigned long ulong;
typedef signed char sbyte;
typedef signed char schar;
typedef unsigned char undefined;
typedef unsigned char undefined1;
typedef unsigned short undefined2;
typedef unsigned int undefined4;
typedef unsigned long long undefined8;
typedef unsigned long long ulonglong;
typedef long long longlong;
typedef int code(...);
#define CARRY4(a,b) ((u32)(a) > ~(u32)(b))
#define SBORROW4(a,b) (((((u32)(a)^(u32)(b))&((u32)(a)- (u32)(b)^(u32)(a)))>>31)!=0)
#define SCARRY4(a,b) (((((u32)(a)^(u32)(b))^0xffffffffu)&((u32)(a)+(u32)(b)^(u32)(a)))>>31)
#define LZCOUNT(x) __clz((u32)(x))
#define SUB84(a,n) ((u32)((u64)(a)>>(8*(n))))
#define CONCAT31(a,b) (((u32)(a)<<8)|(u8)(b))
#define CONCAT11(a,b) (((u16)(u8)(a)<<8)|(u8)(b))
#define CONCAT22(a,b) (((u32)(u16)(a)<<16)|(u16)(b))
#define CONCAT44(a,b) (((u64)(u32)(a)<<32)|(u32)(b))
#define CONCAT12(a,b) (((u32)(u8)(a)<<16)|(u16)(b))
#define CONCAT13(a,b) (((u32)(u8)(a)<<24)|((u32)(b)&0xffffff))
#define CONCAT14(a,b) (((u64)(u8)(a)<<32)|(u32)(b))
#define SUB42(a,n) ((u16)((u32)(a)>>(8*(n))))
extern "C" s32 IsObjectRuleSlotUsed(...);
extern "C" s32 ClearObjectNameEntry(...);
extern "C" s32 CountActiveMicrogameObjects(...);
extern "C" s8 GetMicrogameObjectSlotOrder(...);
extern "C" u8 target_020c94f4[];
extern "C" u8 target_021cb850[];
extern "C" u8 target_0220b5e0[];
extern "C" void InitCanvasSurface(...);
extern "C" void RestartMicrogameRuntime(...);
extern "C" void FillTilemapRange(...);
extern "C" void SetSpriteAnimationIndex(...);
extern "C" void SetControlVisibility(...);
extern "C" void SetAnimationActive(...);
extern "C" void SetControlPositionAndRefresh(...);
extern "C" void MoveControlToControl(...);
extern "C" void MoveWidgetToAbsolutePositionAlt(...);
extern "C" void PositionObjectSpriteOverlays(...);
extern "C" void ActivateButtonAndPlaySound(...);
extern "C" void ShowPromptTextFromRecord(...);
extern "C" void ResetEditorIdleTimer(...);
extern "C" void PositionObjectSelectionCursor(...);
extern "C" void DrawSpriteLabel_021f17e0(...);
extern "C" void ShowEditorCursorWidget(...);
extern "C" void PositionEditorPanel_02204278(...);

struct Object_021a0ad0 {
    void method_02008e20(s32);
};
extern "C" Object_021a0ad0 target_021a0ad0;
struct Object_021a0b0c {
    void method_02008e20(s32);
};
extern "C" Object_021a0b0c target_021a0b0c;
#define LIST (*(u32 **)target_021cb850)
extern "C" void ov019_021e3a68_usa_global_method_raw(u8 *a0, u8 *a1)
{
  int i;
  int n;
  int sel;
  int half;

  ActivateButtonAndPlaySound(a0, a1, 0, 1, 0);
  a0[0x58] |= 0x80;
  SetControlVisibility(a0 + 0x21678, 0);
  MoveWidgetToAbsolutePositionAlt(a0 + 0x21678, 0, 0, 8, 4);
  *(u32 *)(a0 + 0x2172c) = *(u32 *)(target_0220b5e0 + 0xd8);
  *(s32 *)(a0 + 0x21730) = *(s32 *)(target_0220b5e0 + 0xdc) - 0x70;
  SetControlVisibility(a0 + 0x22f28, 0);
  ShowPromptTextFromRecord(a0, a1, 0);
  SetAnimationActive(a0 + 0x2ac8, 0);
  SetAnimationActive(a0 + 0x2c38, 0);
  SetAnimationActive(a0 + 0x3088, 0);
  SetAnimationActive(a0 + 0x5308, 1);
  SetAnimationActive(a0 + 0x5478, 1);
  SetAnimationActive(a0 + 0x4bd8, 0);
  SetAnimationActive(a0 + 0x4d48, 0);
  SetAnimationActive(a0 + 0x4eb8, 0);
  SetAnimationActive(a0 + 0x55e8, 0);
  SetAnimationActive(a0 + 0x63b0, 0);
  SetControlVisibility(a0 + 0x5028, 0);
  SetControlVisibility(a0 + 0x5198, 0);
  SetControlVisibility(a0 + 0x7bc8, 0);
  SetControlVisibility(a0 + 0xa9f8, 0);
  (*(u32 *)(target_020c94f4 + 0x64)) = 2;
  (*(u32 *)(target_020c94f4 + 0x70)) = 3;
  target_021a0ad0.method_02008e20((s32)(0));
  target_021a0b0c.method_02008e20((s32)(0));
  RestartMicrogameRuntime(a0 + 0x2b99c);
  {
    u8 *b = a0 + 0x5db98;
    for (i = 0; i < 0xf; i++) {
      PositionObjectSpriteOverlays(b + i * 0x118);
    }
  }
  SetControlVisibility(a0 + 0x6d28, 0);
  {
    u8 *p0 = a0 + 0x21828;
    u8 *p1 = a0 + 0x24870;
    u8 *p2 = a0 + 0x232e0;
    u8 *p3 = a0 + 0x25e00;
    for (i = 0; i < 0xf; i++) {
      int o = i * 0x170;
      SetControlVisibility(p0 + o, 0);
      SetControlVisibility(p1 + o, 0);
      SetControlVisibility(p2 + o, 0);
      SetControlVisibility(p3 + o, 0);
    }
  }
  for (i = 0; i < 0xf; i++) {
    a0[i + 0x2b74d] = 0;
  }
  for (i = 0; i < CountActiveMicrogameObjects(LIST); i++) {
    a0[i + 0x2b74d] = GetMicrogameObjectSlotOrder(LIST, i);
  }
  *(s32 *)(a0 + 0x2b768) = -1;
  n = CountActiveMicrogameObjects(LIST);
  if (*(s32 *)(a0 + 0x2b768) == -1 ||
      IsObjectRuleSlotUsed(LIST, *(s32 *)(a0 + 0x2b768), 0) == 0) {
    *(s32 *)(a0 + 0x2b768) = (s8)a0[0x2b74d];
    *(s32 *)(a0 + 0x2b814) = (s8)a0[0x2b74d];
    ShowEditorCursorWidget(a0);
    PositionEditorPanel_02204278(a0, *(s32 *)(target_0220b5e0 + 0x420),
                    *(s32 *)(target_0220b5e0 + 0x424) - 0x70);
  }
  for (i = 0; i < 0xf; i++) {
    a0[i * 0x170 + 0x21840] = 0xf;
  }
  for (i = 0; i < n; i++) {
    a0[(s8)a0[i + 0x2b74d] * 0x170 + 0x21840] = i;
  }
  for (sel = 0; sel < n; sel++) {
    if (*(s32 *)(a0 + 0x2b768) == (s8)a0[sel + 0x2b74d]) {
      break;
    }
  }
  half = (0xf - n) / 2;
  {
    u8 *base = a0 + 0x21828;
    for (i = 0; i < n; i++) {
      u8 *w = base + (s8)a0[i + 0x2b74d] * 0x170;
      u16 *fl;
      int k;
      SetControlVisibility(w, 1);
      w[0xde] = i + 1;
      fl = (u16 *)(w + 0x164);
      k = i + half;
      if (i == sel) {
        *fl &= 0xfff;
      } else {
        *fl = (*fl & 0xfff) | 0x2000;
      }
      SetControlPositionAndRefresh(w, (s16)(k * 0xb + 0x36), (s16)(0x87 - k * 5));
    }
  }
  {
    u8 *p1 = a0 + 0x24870;
    u8 *p2 = a0 + 0x232e0;
    u8 *p3 = a0 + 0x25e00;
    u8 *p4 = a0 + 0x25f0;
    for (i = 0; i < n; i++) {
      s8 id = a0[i + 0x2b74d];
      int o = id * 0x170;
      u8 *qa = p1 + o;
      u8 *qb = p2 + o;
      u8 *qc = p3 + o;
      u8 c;
      int d;
      s16 x, y;
      SetControlVisibility(qa, 1);
      SetControlVisibility(qb, 1);
      SetControlVisibility(qc, 1);
      if (i == sel) {
        SetSpriteAnimationIndex(qa + 200, 0xdb);
      } else {
        SetSpriteAnimationIndex(qa + 200, 0xda);
      }
      c = i + 1;
      qa[0xde] = c;
      qb[0xde] = c;
      qc[0xde] = c;
      d = i - sel;
      x = d + 0x5d;
      y = 0x4a - (d + 1) * 0xe;
      SetControlPositionAndRefresh(qa, x, y);
      SetControlPositionAndRefresh(qb, x, y);
      SetControlPositionAndRefresh(qc, (s16)(x - 0x2e), y);
      InitCanvasSurface(p4 + id * 0x28, 8, 2);
      DrawSpriteLabel_021f17e0(a0, id, qc, ClearObjectNameEntry(LIST, id), 0xe);
    }
  }
  a0[0x22e96] = sel + 1;
  PositionObjectSelectionCursor(a0);
  MoveControlToControl(a0 + 0x22db8, a0 + *(s32 *)(a0 + 0x2b768) * 0x170 + 0x21828);
  ResetEditorIdleTimer(a0);
}
