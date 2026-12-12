/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawRegionPreviewIcon ov019_02205fc4_usa_register_locals
#define SetCanvasPixel target_01ff89bc
#define ClampInt_021e93b8 target_021e93b8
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
#define M2C_FIELD(base, pointer_type, offset)                                  \
  (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
  return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
  return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) { return (u32)(((u64)a * b) >> 32); }
#define CLZ(value) __clz(value)

typedef unsigned int uint;
typedef unsigned char byte;
typedef unsigned short ushort;
typedef unsigned long ulong;
typedef signed char sbyte;
typedef int bool;
typedef unsigned char undefined;
typedef unsigned char undefined1;
typedef unsigned short undefined2;
typedef unsigned int undefined4;
typedef unsigned long long undefined8;
typedef unsigned long long ulonglong;
typedef long long longlong;
typedef int code();
#define true 1
#define false 0
#define CARRY4(a, b) ((u32)(a) > ~(u32)(b))
#define SBORROW4(a, b)                                                         \
  (((((u32)(a) ^ (u32)(b)) & ((u32)(a) - (u32)(b) ^ (u32)(a))) >> 31) != 0)
#define SCARRY4(a, b)                                                          \
  (((((u32)(a) ^ (u32)(b)) ^ 0xffffffffu) &                                    \
    ((u32)(a) + (u32)(b) ^ (u32)(a))) >>                                       \
   31)
#define CONCAT11(a, b) (((u16)(u8)(a) << 8) | (u8)(b))
#define CONCAT22(a, b) (((u32)(u16)(a) << 16) | (u16)(b))
#define CONCAT44(a, b) (((u64)(u32)(a) << 32) | (u32)(b))
extern void SetCanvasPixel();
extern void ClampInt_021e93b8();
void DrawRegionPreviewIcon(int editor, int left, int top,
                                        int right, int bottom, int surface,
                                        int originX, int originY)

{
  register int i;
  int insetLeft;
  int insetTop;
  int insetRight;
  int insetBottom;
  register int rightCopy;

  i = 0;
  rightCopy = right;
  do {
    SetCanvasPixel((undefined *)surface, originX + i, originY, 4);
    SetCanvasPixel((undefined *)surface, originX + i, originY + 0xd, 4);
    i = i + 1;
  } while (i < 0x14);
  i = 1;
  do {
    SetCanvasPixel((undefined *)surface, originX, originY + i, 4);
    SetCanvasPixel((undefined *)surface, originX + 0x13, originY + i, 4);
    i = i + 1;
  } while (i < 0xd);
  insetLeft = ((s32)(left * 0x14) / (s32)(0xc0));
  insetTop = (int)(top * 0xe + ((uint)(top * 0xe >> 6) >> 0x19)) >> 7;
  insetRight = ((s32)(right * 0x14) / (s32)(0xc0));
  insetBottom = (int)(bottom * 0xe + ((uint)(bottom * 0xe >> 6) >> 0x19)) >> 7;
  ClampInt_021e93b8((undefined *)&insetLeft, 1, 0x12);
  ClampInt_021e93b8((undefined *)&insetTop, 1, 0xc);
  ClampInt_021e93b8((undefined *)&insetRight, 1, 0x12);
  ClampInt_021e93b8((undefined *)&insetBottom, 1, 0xc);
  for (i = insetLeft; i <= insetRight; i = i + 1) {
    SetCanvasPixel((undefined *)surface, originX + i, originY + insetTop, 7);
    SetCanvasPixel((undefined *)surface, originX + i, originY + insetBottom,
                    7);
  }
  for (i = insetTop; i <= insetBottom; i = i + 1) {
    SetCanvasPixel((undefined *)surface, originX + insetLeft, originY + i, 7);
    SetCanvasPixel((undefined *)surface, originX + insetRight, originY + i, 7);
  }
  return;
}
