/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSelectedEntryAndRefresh ov002_021e2394_usa_ghidra
#define MoveSpriteToObjectPos target_0200f144
#define PlayEntrySoundEffect_021e66b0 target_021e66b0
/* NAMES END */
typedef unsigned int u32;

typedef int bool;
typedef unsigned char undefined;
extern void MoveSpriteToObjectPos();
extern void PlayEntrySoundEffect_021e66b0();

void SetSelectedEntryAndRefresh(undefined *arg0,undefined *arg1)

{
  if (arg1[0xbc] == arg0[0xfe08]) {
    return;
  }
  arg0[0xfe08] = arg1[0xbc];
  MoveSpriteToObjectPos(arg0 + 0xfd4c,arg1,8,4);
  PlayEntrySoundEffect_021e66b0((int)arg0,arg1,0);
  return;
}

