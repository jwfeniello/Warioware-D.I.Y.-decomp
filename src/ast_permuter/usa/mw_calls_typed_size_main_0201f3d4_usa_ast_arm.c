/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SendWirelessTouchCommand main_0201f3d4_usa_ast
#define RequestChannelState target_0201ef74
#define GetTouchPanelStatus target_0209eabc
#define SendWirelessCommand30 target_020a0a8c
#define MemCopyWrapper target_0201856c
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
#define __PAIR64__(hi,lo) (((u64)(u32)(hi)<<32)|(u32)(lo))
#define __SPAIR64__(hi,lo) ((s64)__PAIR64__(hi,lo))
#define __PAIR32__(hi,lo) (((u32)(u16)(hi)<<16)|(u16)(lo))
extern int GetTouchPanelStatus();
extern int SendWirelessCommand30();
extern void MemCopyWrapper();
extern void RequestChannelState();

int SendWirelessTouchCommand(void *a1, unsigned short *a2)
{
  int v4;
  v4 = GetTouchPanelStatus();
  if (v4 == 0x8000)
  {
    MemCopyWrapper(7469);
    RequestChannelState(a1, 1);
    return 0;
  }
  else
    if (!(v4 != 0))
  {
    RequestChannelState(a1, 1);
    return 0;
  }
  else
  {
    while ((v4 & (1 << ((*a2) - 1))) == 0)
    {
      if ((++(*a2)) > 0x10u)
      {
        return 0;
      }
    }

    if (SendWirelessCommand30(0x0201fc64u, 3, 17, *a2, 0x1Eu) == 2)
    {
      return 1;
    }
    else
    {
      RequestChannelState(a1, 5);
      return 0;
    }
  }
}



