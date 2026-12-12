/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MI_CpuFill8 target_0209561c
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

typedef unsigned int uint;
typedef int bool;
typedef unsigned char undefined;
typedef unsigned int undefined4;
typedef int code();
extern u8 target_0224f530[];
extern u8 target_0224f548[];
extern void MI_CpuFill8();
extern void target_02211dbc();
extern void target_022124d8();

void ov030_02211974_usa_ghidra(undefined *arg0)

{
  code *pcVar1;
  
  pcVar1 = *(code **)(arg0 + 0x1014);
  if (arg0 == (undefined *)0x0) {
    return;
  }
  target_022124d8(arg0,arg0 + 0x1a38,0x20);
  target_02211dbc(arg0,arg0 + 0x1a08);
  target_02211dbc(arg0,arg0 + 0x19f8);
  if (*(int *)(arg0 + 0x19cc) != 0) {
    (*pcVar1)(((u32)target_0224f530),*(int *)(arg0 + 0x19cc),0);
    *(undefined4 *)(arg0 + 0x19cc) = 0;
  }
  if (*(int *)(arg0 + 0x19d0) != 0) {
    (*pcVar1)(((u32)target_0224f548),*(int *)(arg0 + 0x19d0),0);
    *(undefined4 *)(arg0 + 0x19d0) = 0;
  }
  MI_CpuFill8((uint)arg0,0,0x1c14);
  return;
}

