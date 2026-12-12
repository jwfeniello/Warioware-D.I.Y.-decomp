/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlaySoundEditorOpenCloseSound ov018_021e9834_usa_ghidra
#define SetSpriteAnimationIndex target_0200aa2c
/* NAMES END */
typedef unsigned int u32;

typedef int bool;
typedef unsigned char undefined;
extern void SetSpriteAnimationIndex();

void PlaySoundEditorOpenCloseSound(undefined *arg0)

{
  if (arg0[0x2b760] == '\0') {
    arg0[0x2b760] = 1;
    SetSpriteAnimationIndex(arg0 + 0x3f04,0xaf);
  }
  else if (arg0[0x2b761] != '\0') {
    SetSpriteAnimationIndex(arg0 + 0x3f04,0xb0);
  }
  arg0[0x2b761] = 0;
  return;
}

