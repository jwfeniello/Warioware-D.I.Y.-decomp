/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PMi_SetLCDPower main_0209c01c_usa_width
#define SVC_WaitByLoop target_02094bdc
#define FsSyncCall_b9f0 target_0209ba54
#define PMi_SetAmp target_0209bc38
#define OS_WaitVBlankIntr target_02094be8
/* NAMES END */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

extern int SVC_WaitByLoop();
extern int FsSyncCall_b9f0();
extern u8 target_021d66cc[];
extern unsigned int target_0209b9f0();
extern unsigned int PMi_SetAmp();
extern void OS_WaitVBlankIntr();

int  PMi_SetLCDPower(int a1, int a2, int a3, int a4)
{
  if ( a1 != 0 )
  {
    if ( a1 == 1 )
    {
      if ( a3 == 0 && (unsigned int)((*(volatile u32 *)0x27FFC3Cu) - (*(u32 *)(target_021d66cc + 0x4))) <= 7 )
        return 0;
      if ( a2 != 0 )
      {
        if ( a4 != 0 )
        {
          while ( FsSyncCall_b9f0(a2) != 0 )
            SVC_WaitByLoop(670279);
        }
        else
        {
          while ( target_0209b9f0(a2, 0, 0) != 0 )
            SVC_WaitByLoop(670279);
        }
      }
      (*(volatile u16 *)0x4000304u) |= 1u;
      while ( PMi_SetAmp((*(u32 *)(target_021d66cc + 0x10))) != 0 )
        SVC_WaitByLoop(670279);
    }
  }
  else
  {
    while ( PMi_SetAmp(0) != 0 )
      SVC_WaitByLoop(670279);
    if ( (unsigned int)((*(volatile u32 *)0x27FFC3Cu) - (*(u32 *)(target_021d66cc + 0x8))) <= 2 )
    {
      OS_WaitVBlankIntr();
      OS_WaitVBlankIntr();
    }
    (*(volatile u16 *)0x4000304u) &= ~1u;
    (*(u32 *)(target_021d66cc + 0x4)) = (*(volatile u32 *)0x27FFC3Cu);
    if ( a2 != 0 )
    {
      if ( a4 != 0 )
      {
        while ( FsSyncCall_b9f0(a2) != 0 )
          SVC_WaitByLoop(670279);
      }
      else
      {
        while ( target_0209b9f0(a2, 0, 0) != 0 )
          SVC_WaitByLoop(670279);
      }
    }
  }
  return 1;
}

