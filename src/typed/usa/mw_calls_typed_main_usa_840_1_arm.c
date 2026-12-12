/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructMenuWidget main_0203aa6c_usa_typed
#define InitSceneScriptControls main_02039d9c_usa_typed
#define DestructWidget_02012898 target_02012898
#define DestroyArray target_020b6020
#define DestructImageBuffer target_01ff81fc
#define DestructWidgetList_02011b80 target_02011b80
#define DestroySoundHandle target_02005b70
#define ReleaseWidgetBuffers target_0203b2e8
#define InitializeWidgetGroups target_020440cc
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
extern int DestroySoundHandle();
extern int DestructWidget_02012898();
extern void * DestructImageBuffer();
extern void ReleaseWidgetBuffers();
extern void InitializeWidgetGroups();
extern void DestroyArray();

int ** DestructMenuWidget(int **a1)
{
  *a1 = (int *)0x20c1b7cu;
  ReleaseWidgetBuffers(a1);
  DestructWidget_02012898((int)(a1 + 11480));
  DestructWidget_02012898((int)(a1 + 11388));
  DestructWidget_02012898((int)(a1 + 11296));
  DestructWidget_02012898((int)(a1 + 11204));
  DestructWidget_02012898((int)(a1 + 11112));
  DestructWidget_02012898((int)(a1 + 11020));
  DestroyArray((int)(a1 + 7708), 36, 368, 0x02012898u);
  DestructWidget_02012898((int)(a1 + 7616));
  DestroyArray((int)(a1 + 6696), 10, 368, 0x02012898u);
  DestroyArray((int)(a1 + 6420), 3, 368, 0x02012898u);
  DestroyArray((int)(a1 + 440), 65, 368, 0x02012898u);
  DestroySoundHandle((int)(a1 + 438));
  DestroyArray((int)(a1 + 78), 36, 40, 0x01ff81fcu);
  DestructImageBuffer(a1 + 68);
  DestructImageBuffer(a1 + 58);
  DestructWidgetList_02011b80(a1);
  return a1;
}

void  InitSceneScriptControls(void *a1)
{
  InitializeWidgetGroups((char *)a1 + 3804, *((u32 *)a1 + 70), *((u32 *)a1 + 71), 0);
}

