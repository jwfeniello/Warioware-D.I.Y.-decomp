/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AutoloadCallback main_02000aac_usa
#define DoNothing_02000b98 main_02000b98_usa_call
#define InitSystemAndHeap main_0200115c_usa_call
#define LoadFile main_02001304_usa_call
#define GetDateTimeFields main_0200131c_usa_call
#define SetRomDirectory main_0200136c_usa_call
#define ConstructTask main_0200138c_usa_body
#define DoNothing_02001408 main_02001408_usa_call
#define CallVirtual18IfInactive main_0200140c_usa_call
#define DoNothing_0200142c main_0200142c_usa_call
#define DoNothing_02001478 main_02001478_usa_call
#define GetVectorEnd main_0200147c_usa
#define DoNothing_020014b8 main_020014b8_usa_call
#define DestroyAndReturn_0200157c main_0200157c_usa_call
#define DoNothing_0200174c main_0200174c_usa_call
#define DereferenceReverseIterator main_0200180c_usa
#define PostIncrementReverseIterator main_02001820_usa
#define DoNothing_02001898 main_02001898_usa_call
#define DestroyVector main_02001bf8_usa_call
#define SwapWords_02001c0c main_02001c0c_usa_body
#define SwapWords_02001c20 main_02001c20_usa_call
#define ClearSequenceCounter main_02001c34_usa
#define CallVirtual08 main_02001d04_usa_body
#define DoNothing_02001d18 main_02001d18_usa_call
#define FS_ChangeDir target_02098f90
#define ReadFileIntoBuffer target_02001248
#define DestroyVectorStorage_02001dd4 target_02001dd4
#define InitMainHeap target_02002784
#define OperatorDelete_02002878 target_02002878
#define InitOsSubsystems target_02093ea0
#define RTC_ConvertDayToDate target_0209ce80
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int ReadFileIntoBuffer();
extern int DestroyVectorStorage_02001dd4();
extern int InitMainHeap();
extern int OperatorDelete_02002878();
extern int InitOsSubsystems();
extern int FS_ChangeDir();
extern int RTC_ConvertDayToDate();

void AutoloadCallback(void)
{
}

void DoNothing_02000b98(void)
{
}

int InitSystemAndHeap()
{
  InitOsSubsystems();
  return InitMainHeap(0x20c88a0u);
}

int  LoadFile(int a1, int a2)
{
  int v3;

  v3 = 0;
  return ReadFileIntoBuffer(a1, a2, &v3);
}

u32 * GetDateTimeFields(int a1, u32 *a2, u32 *a3, u32 *a4, u32 *a5)
{
  u32 v9[4];

  RTC_ConvertDayToDate(v9, a1);
  *a2 = v9[0];
  *a3 = v9[1];
  *a4 = v9[2];
  *a5 = v9[3];
  return a5;
}

int  SetRomDirectory(int a1)
{
  FS_ChangeDir(0x20bfc60u);
  return FS_ChangeDir(a1);
}

void ConstructTask(u32 arg0)
{
    *(volatile u32 *)arg0 = 0x20bfcc8u;
    *(volatile u32 *)(arg0 + 4u) = 0u;
    *(volatile u32 *)(arg0 + 8u) = 0u;
    *(volatile u32 *)(arg0 + 0x10u) = 0u;
    *(volatile u8 *)(arg0 + 0xcu) = 0u;
    *(volatile u8 *)(arg0 + 0x14u) = 0u;
    *(volatile u8 *)(arg0 + 0x15u) = 0u;
    *(volatile u32 *)(arg0 + 0x18u) = 0u;
    *(volatile u32 *)(arg0 + 0x1cu) = 0u;
    *(volatile u32 *)(arg0 + 0x20u) = 0u;
}

void DoNothing_02001408(void)
{
}

u8 * CallVirtual18IfInactive(u8 *result)
{
  if ( result[21] == 0 )
    return (u8 *)(*(int ( **)(u8 *))(*(u32 *)result + 24))(result);
  return result;
}

void DoNothing_0200142c(void)
{
}

void DoNothing_02001478(void)
{
}

void GetVectorEnd(u32 arg0, u32 arg1)
{
    u32 v0 = *(volatile u32 *)arg1;
    u32 v1 = *(volatile u32 *)(arg1 + 4u);
    *(volatile u32 *)arg0 = (v0 + (v1 << 2));
}

void DoNothing_020014b8(void)
{
}

int  DestroyAndReturn_0200157c(int a1)
{
  OperatorDelete_02002878();
  return a1;
}

void DoNothing_0200174c(void)
{
}

u32 DereferenceReverseIterator(u32 arg0)
{
    u32 v0 = *(volatile u32 *)(arg0 + 4u);
    *(volatile u32 *)arg0 = (v0 - 4u);
    return (v0 - 4u);
}

u32 PostIncrementReverseIterator(u32 arg0, u32 arg1)
{
    u32 v0 = *(volatile u32 *)arg1;
    *(volatile u32 *)arg0 = v0;
    u32 v2 = *(volatile u32 *)(arg1 + 4u);
    *(volatile u32 *)(arg0 + 4u) = v2;
    u32 v4 = *(volatile u32 *)(arg1 + 4u);
    *(volatile u32 *)(arg1 + 4u) = (v4 - 4u);
    return (v4 - 4u);
}

void DoNothing_02001898(void)
{
}

int  DestroyVector(int a1)
{
  DestroyVectorStorage_02001dd4(a1);
  return a1;
}

int * SwapWords_02001c0c(int *result, int *a2)
{
  int v2;

  v2 = *result;
  *result = *a2;
  *a2 = v2;
  return result;
}

int * SwapWords_02001c20(int *result, int *a2)
{
  int v2;

  v2 = *result;
  *result = *a2;
  *a2 = v2;
  return result;
}

void ClearSequenceCounter(u32 arg0)
{
    *(volatile u32 *)arg0 = 0u;
    *(volatile u32 *)(arg0 + 4u) = 0u;
    *(volatile u32 *)(arg0 + 8u) = 0u;
    *(volatile u32 *)(arg0 + 0xcu) = 0u;
    *(volatile u32 *)(arg0 + 0x10u) = 0u;
}

int  CallVirtual08(int a1)
{
  return (*(int ( **)(int))(*(u32 *)a1 + 8))(a1);
}

void DoNothing_02001d18(void)
{
}
