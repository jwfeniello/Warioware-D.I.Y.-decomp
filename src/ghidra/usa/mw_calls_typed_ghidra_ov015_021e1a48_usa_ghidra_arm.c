/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetBoundedSceneEditorEntry ov015_021e1a48_usa_ghidra
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

typedef int bool;
typedef unsigned char undefined;
extern u8 target_020c0b68[];
extern u8 target_021e31c4[];

undefined * GetBoundedSceneEditorEntry(undefined *arg0)

{
  return *(undefined **)(*(int *)(*(int *)(arg0 + 0x21aa0) * 4 + ((u32)target_021e31c4)) + (*(s32 *)target_020c0b68) * 4);
}

