/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OS_GetTick target_02094654_a0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef unsigned long long u64;

typedef unsigned char uchar;
typedef int bool;
typedef unsigned char undefined1;
typedef unsigned long long ulonglong;
extern u64 OS_GetTick(void);
extern u8 target_020ba8c8[];
extern u8 target_020ba8d0[];
extern void target_0220e770_a4(u8 *, s32, s32, s32);

uchar ov030_0220e204_usa_ghidra_dwarf_proto(void *arg0)

{
  ulonglong uVar1;
  
  uVar1 = OS_GetTick();
  *(ulonglong *)((int)arg0 + 0xcb0) = uVar1;
  *(undefined1 *)((int)arg0 + 0xd11) = 0;
  uVar1 = OS_GetTick();
  *(ulonglong *)((int)arg0 + 0xcb0) = uVar1;
  target_0220e770_a4(&(*(u8 *)target_020ba8c8),((u32)target_020ba8d0),(int)*(char *)((int)arg0 + 0xd11),0x200000);
  return '\x03';
}

