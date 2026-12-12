/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OS_GetTick target_02094654
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

extern u8 target_020ba8c8[];
extern u8 target_020ba8d0[];
extern unsigned long long OS_GetTick();
extern void target_0220e770();

unsigned char  ov030_0220e204_usa_typed_bounded_dwarf(void *a1)
{
  *((unsigned long long *)a1 + 406) = OS_GetTick();
  *((u8 *)a1 + 3345) = 0;
  *((unsigned long long *)a1 + 406) = OS_GetTick();
  target_0220e770(
    (unsigned char *)((void *)target_020ba8c8),
    (int)((void *)target_020ba8d0),
    *((char *)a1 + 3345),
    0x200000);
  return 3;
}

