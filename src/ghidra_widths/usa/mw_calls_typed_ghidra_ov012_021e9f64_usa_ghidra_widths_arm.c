/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsUnlockedFlagE616 ov012_021e9f64_usa_ghidra_widths
#define gEditLock target_021a2c24
#define gSaveManagerHigh target_021cad24
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

typedef unsigned int uint;
typedef int bool;
extern u8 gEditLock[];
extern u8 gSaveManagerHigh[];

int IsUnlockedFlagE616(void)

{
  if ((*(s32 *)gEditLock) == 0) {
    return 0;
  }
  if ((*(s32 *)gEditLock) == 1) {
    return 1;
  }
  if ((*(s32 *)gEditLock) == 3) {
    return 0;
  }
  return (uint)(*(u8 *)((*(s32 *)(gSaveManagerHigh+0xb2c)) + 0xe616) != '\0');
}

