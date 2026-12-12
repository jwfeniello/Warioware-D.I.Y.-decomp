/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MemFill32_0209561c target_0209561c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

typedef unsigned int uint;
typedef int bool;
typedef int code();
extern s32 target_02215b6c();
extern u8 target_0224f948[];
extern u8 target_022527f8[];
extern void MemFill32_0209561c();

int ov030_022139f4_usa_ghidra(int arg0,int arg1)

{
  if ((*(s32 * *)target_022527f8) != (int *)0x0) {
    target_02215b6c(9,-0x5e24);
    return 0;
  }
  (*(s32 * *)target_022527f8) = (int *)(*(code *)arg0)(((u32)target_0224f948),0x1c20);
  if ((*(s32 * *)target_022527f8) == (int *)0x0) {
    target_02215b6c(9,-0x5e24);
    return 0;
  }
  MemFill32_0209561c((uint)(*(s32 * *)target_022527f8),0,0x1c20);
  *(*(s32 * *)target_022527f8) = arg0;
  (*(s32 * *)target_022527f8)[1] = arg1;
  return 1;
}

