/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsEntryType5Or6 ov010_021e0018_usa_ghidra_widths
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

typedef unsigned int uint;
typedef int bool;
typedef unsigned char undefined;
extern u8 target_021a5955[];

int IsEntryType5Or6(undefined *arg0,int arg1)

{
  if (*(u8 *)(arg1 + ((u32)target_021a5955)) == '\x05') {
    return 1;
  }
  return (uint)(*(u8 *)(arg1 + ((u32)target_021a5955)) == '\x06');
}

