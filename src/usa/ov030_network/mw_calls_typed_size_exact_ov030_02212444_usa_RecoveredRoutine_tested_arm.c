/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RecoveredRoutine_02212444 ov030_02212444_usa_RecoveredRoutine
#define Strlen_020ab40c target_020ab40c
#define DecodeBase64 target_022141e4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef signed char s8;

typedef unsigned int uint;
typedef int bool;
typedef unsigned char undefined;
typedef unsigned char undefined1;

extern s32 Strlen_020ab40c();
extern s32 DecodeBase64();
extern s8 * target_022123ec();

int RecoveredRoutine_02212444(undefined *arg0,uint arg1,int arg2,int arg3)

{
  undefined *arg0_00;
  int arg1_00;
  uint uVar1;
  
  arg0_00 = target_022123ec(arg0,(undefined *)arg1);
  if (arg0_00 == (undefined *)0x0) {
    return 0;
  }
  arg1_00 = Strlen_020ab40c(arg0_00);
  uVar1 = DecodeBase64((int)arg0_00,arg1_00,arg2,arg3);
  if (uVar1 == 0xffffffff || uVar1 >= (uint)arg3) {
    return uVar1;
  }
  *(undefined1 *)(arg2 + uVar1) = 0;
  return uVar1;
}
