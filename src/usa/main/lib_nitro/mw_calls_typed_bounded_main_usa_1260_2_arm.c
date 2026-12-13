/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MicGetResultCallback main_0209b540_usa_typed_bounded
#define PM_SetAmp main_0209bc20_usa_typed_bounded
#define WM_Init main_0209dde0_usa_typed_bounded
#define TryAcquireBusyFlag main_0209b568_usa_typed_bounded
#define PMi_SetAmp target_0209bc38
/* NAMES END */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

extern int PMi_SetAmp();
extern int target_0209de0c();
extern u8 target_021d66ac[];
extern u8 target_021d66cc[];
extern u8 target_021d7040[];

int  MicGetResultCallback(int a1)
{
  (*(u32 *)(target_021d66ac + 0x10)) = a1;
  return a1;
}

int  PM_SetAmp(int a1)
{
  (*(u32 *)(target_021d66cc + 0x10)) = a1;
  return PMi_SetAmp(a1);
}

int  WM_Init(int a1, unsigned char a2)
{
  int result; 

  result = target_0209de0c(a1, a2, 3840);
  if ( result == 0 )
    *(u16 *)((*(u32 *)(target_021d7040 + 0x4)) + 22) = 0;
  return result;
}

int  TryAcquireBusyFlag()
{
  if ( (*(u32 *)(target_021d66cc + 0x1c)) != 0 )
    return 0;
  (*(u32 *)(target_021d66cc + 0x1c)) = 1;
  return 1;
}

