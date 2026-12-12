/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestroyWidgetPanelMembers main_02043f0c_usa_typed
#define CopyRecordPreviewTiles main_02042790_usa_typed
#define UpdateMessageScrollPosition main_02044bfc_usa_typed
#define DestructWidget_02012898 target_02012898
#define DestructWidgetList_02012908 target_02012908
#define DestructImageBuffer target_01ff81fc
#define DestroyArray target_020b6020
#define DestructWidgetList_02011b80 target_02011b80
#define IsValidArchiveHeader target_0202da58
#define GetSubBufferPtr target_0203152c
#define CanAdvanceEntryIndex target_02044aac
#define GetTextPanelOffset target_02045cd4
#define FreeTextStringBuffer target_0200c05c
#define ResetMessageScrollState target_02045c94
#define CopyClampedBufferRange target_01ff8488
#define CopyTilesWithDefault target_01ff87cc
#define ResetWidgetSubObjects target_02044530
#define ComputeMessageScrollPosition target_02045c58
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
extern int DestructWidget_02012898();
extern int IsValidArchiveHeader();
extern int GetSubBufferPtr();
extern int CanAdvanceEntryIndex();
extern int GetTextPanelOffset();
extern void * DestructImageBuffer();
extern void * FreeTextStringBuffer();
extern void * ResetMessageScrollState();
extern void CopyClampedBufferRange();
extern void CopyTilesWithDefault();
extern void ResetWidgetSubObjects();
extern void ComputeMessageScrollPosition();
extern void DestroyArray();

int ** DestroyWidgetPanelMembers(int **a1)
{
  *a1 = (int *)0x20c2164u;
  ResetWidgetSubObjects(a1);
  FreeTextStringBuffer(a1 + 1252);
  DestroyArray((int)(a1 + 966), 3, 368, 0x02012898u);
  DestructWidgetList_02012908(a1 + 912);
  DestroyArray((int)(a1 + 728), 2, 368, 0x02012898u);
  DestructWidgetList_02012908(a1 + 674);
  DestructWidget_02012898((int)(a1 + 582));
  DestructWidget_02012898((int)(a1 + 490));
  DestructWidget_02012898((int)(a1 + 398));
  DestructWidgetList_02012908(a1 + 344);
  DestructWidget_02012898((int)(a1 + 252));
  DestructWidget_02012898((int)(a1 + 160));
  DestructWidgetList_02012908(a1 + 106);
  DestructImageBuffer(a1 + 84);
  DestructImageBuffer(a1 + 74);
  DestructImageBuffer(a1 + 64);
  DestructImageBuffer(a1 + 54);
  DestructWidgetList_02011b80(a1);
  return a1;
}

void  CopyRecordPreviewTiles(void *a1, int a2)
{
  int v4; 

  if ( a2 != 0 && IsValidArchiveHeader((void *)a2) != 0 )
  {
    v4 = GetSubBufferPtr(a2);
    CopyClampedBufferRange((char *)a1 + 272, 0, v4, 0, 3072);
    CopyTilesWithDefault((char *)a1 + 272, *((u32 *)a1 + 54), 21504);
  }
}

void  UpdateMessageScrollPosition(void *a1)
{
  int v2; 
  int v3; 

  *((u8 *)a1 + 5120) &= ~8u;
  *((u8 *)a1 + 5107) = 0;
  if ( CanAdvanceEntryIndex(a1) == 0 && *((char *)a1 + 5105) > 0 )
  {
    v2 = 8 * *((unsigned char *)a1 + 5106) - 16;
    v3 = GetTextPanelOffset(a1);
    (*(void ( **)(char *, int, int, int, int, int))(*((u32 *)a1 + 99) + 8))(
      (char *)a1 + 376,
      14,
      v3,
      4,
      v2,
      24);
  }
  ComputeMessageScrollPosition(a1);
  ResetMessageScrollState(a1);
}

