/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructTextKeyboardScene main_0203d70c_usa_typed
#define DestructWidget_02012898 target_02012898
#define DestructWidgetList_02012908 target_02012908
#define DestroyArray target_020b6020
#define DestructWidgetList_02011b80 target_02011b80
#define DestroySoundHandle target_02005b70
#define ReleaseTextKeyboardResources target_0203dc58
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
extern int ** DestructWidgetList_02011b80();
extern int ** DestructWidgetList_02012908();
extern int DestroySoundHandle();
extern int DestructWidget_02012898();
extern void ReleaseTextKeyboardResources();
extern void DestroyArray();

int ** DestructTextKeyboardScene(int **a1)
{
  *a1 = (int *)0x20c1d70u;
  ReleaseTextKeyboardResources(a1);
  DestroySoundHandle((int)(a1 + 9838));
  DestructWidget_02012898((int)(a1 + 9733));
  DestructWidget_02012898((int)(a1 + 9641));
  DestructWidget_02012898((int)(a1 + 9549));
  DestroyArray((int)(a1 + 8813), 8, 368, 0x02012898u);
  DestructWidgetList_02012908(a1 + 8759);
  DestructWidgetList_02012908(a1 + 8705);
  DestructWidget_02012898((int)(a1 + 8613));
  DestructWidget_02012898((int)(a1 + 8521));
  DestroyArray((int)(a1 + 58), 91, 372, 0x0203d6e4u);
  DestructWidgetList_02011b80(a1);
  return a1;
}

