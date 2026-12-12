/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfigureScoreTouchRegion ov018_021ea214_usa_register_locals
#define ClampInt_021de4e0 target_021de4e0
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

#define LOBYTE(v) (((u8 *)&(v))[0])
#define HIBYTE(v) (((u8 *)&(v))[1])
#define LOWORD(v) (((u16 *)&(v))[0])
#define HIWORD(v) (((u16 *)&(v))[1])
#define LODWORD(v) (((u32 *)&(v))[0])
#define HIDWORD(v) (((u32 *)&(v))[1])
#define SBYTE1(v) (((s8 *)&(v))[1])
#define SBYTE2(v) (((s8 *)&(v))[2])
#define BYTE1(v) (((u8 *)&(v))[1])
#define BYTE2(v) (((u8 *)&(v))[2])
#define BYTE3(v) (((u8 *)&(v))[3])
#define SLOBYTE(v) (((s8 *)&(v))[0])
#define SLOWORD(v) (((s16 *)&(v))[0])
#define __PAIR64__(hi, lo) (((u64)(u32)(hi) << 32) | (u32)(lo))
#define __SPAIR64__(hi, lo) ((s64)__PAIR64__(hi, lo))
#define __PAIR32__(hi, lo) (((u32)(u16)(hi) << 16) | (u16)(lo))
extern u8 target_020c94f4[];
extern void ClampInt_021de4e0();
void ConfigureScoreTouchRegion(void *editor) {
  register int mode;
  register int edge;
  int left;
  int top;
  int right;
  int bottom;

  (*(u32 *)(target_020c94f4 + 0x118)) = 1;
  (*(u32 *)(target_020c94f4 + 0x11c)) = 1;
  (*(u32 *)(target_020c94f4 + 0x120)) = 20;
  (*(u32 *)(target_020c94f4 + 0xe4)) = 25;
  (*(u32 *)(target_020c94f4 + 0xe8)) = 8;
  (*(u32 *)(target_020c94f4 + 0xec)) = 216;
  (*(u32 *)(target_020c94f4 + 0xf0)) = 160;
  (*(u32 *)(target_020c94f4 + 0xfc)) = 31;
  (*(u8 *)(target_020c94f4 + 0x100)) = 1;
  (*(u32 *)(target_020c94f4 + 0x10c)) = 31;
  (*(u8 *)(target_020c94f4 + 0x110)) = 0;
  (*(u32 *)(target_020c94f4 + 0x114)) = 2;
  mode = *((short *)editor + 4961);
  if (mode == 3) {
    (*(u32 *)(target_020c94f4 + 0x118)) = 0;
  } else if (mode == 2) {
    if ((unsigned int)(*((u32 *)editor + 44497) - 1) <= 2) {
      (*(u32 *)(target_020c94f4 + 0x118)) = 2;
      (*(u32 *)(target_020c94f4 + 0x11c)) = 4;
      edge = *((u32 *)editor + 44992) + *((u32 *)editor + 44996) + 25;
      top = 8;
      left = edge;
      right = *((u32 *)editor + 44994) + *((u32 *)editor + 44996) + 24;
      bottom = 160;
      ClampInt_021de4e0(&left, 0, 255);
      ClampInt_021de4e0(&right, 0, 255);
      ClampInt_021de4e0(&top, 0, 191);
      ClampInt_021de4e0(&bottom, 0, 191);
      (*(u32 *)(target_020c94f4 + 0xe4)) = left;
      (*(u32 *)(target_020c94f4 + 0xe8)) = top;
      (*(u32 *)(target_020c94f4 + 0xec)) = right;
      (*(u32 *)(target_020c94f4 + 0xf0)) = bottom;
    } else {
      (*(u32 *)(target_020c94f4 + 0x11c)) = 0;
    }
  }
}
