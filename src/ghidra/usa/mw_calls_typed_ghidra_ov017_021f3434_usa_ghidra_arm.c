/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlayGraphicsEditorChangeSound ov017_021f3434_usa_ghidra
#define SetSpriteAnimationIndex target_0200aa2c
/* NAMES END */
typedef unsigned int u32;

typedef int bool;
typedef unsigned char undefined;
extern void SetSpriteAnimationIndex();

void PlayGraphicsEditorChangeSound(undefined *arg0)

{
  if (arg0[0x1cda2] == '\0') {
    return;
  }
  if (arg0[0x1cd9f] == '\0') {
    arg0[0x1cd9f] = 1;
    SetSpriteAnimationIndex(arg0 + 0xb3e0,0xd4);
  }
  else if (arg0[0x1cda4] != '\0') {
    SetSpriteAnimationIndex(arg0 + 0xb3e0,0xd5);
  }
  arg0[0x1cda4] = 0;
  arg0[0x1cda2] = 0;
  return;
}

