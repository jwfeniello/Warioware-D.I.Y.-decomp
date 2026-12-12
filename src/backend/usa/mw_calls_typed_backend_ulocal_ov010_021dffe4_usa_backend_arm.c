/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsSceneEntryTypeSelectable ov010_021dffe4_usa_backend
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

typedef unsigned int uint;
typedef int bool;
typedef unsigned char undefined;
extern u8 target_021a5955[];

int IsSceneEntryTypeSelectable(undefined *arg0,int arg1)

{
  char cVar1;
  
  cVar1 = *(char *)(arg1 + ((u32)target_021a5955));
  if (cVar1 == '\x01') {
    return 1;
  }
  if (cVar1 == '\x03') {
    return 1;
  }
  return (uint)(cVar1 == '\x05');
}

