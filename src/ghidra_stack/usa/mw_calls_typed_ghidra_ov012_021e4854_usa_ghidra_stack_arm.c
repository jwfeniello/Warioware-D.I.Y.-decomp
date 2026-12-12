/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectObjectPreviewSlot ov012_021e4854_usa_ghidra_stack
#define SetAnimationActive target_0200ee2c
#define PlaySoundEffect target_02005ba4
#define MoveSpriteToObjectPos target_0200f144
#define LoadObjectPreviewFrames target_021e7208
#define UpdateObjectCapacityIndicator target_021e9488
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

typedef unsigned int uint;
typedef unsigned char byte;
typedef int bool;
typedef unsigned char undefined;
extern u8 target_021a2c98[];
extern void PlaySoundEffect();
extern void SetAnimationActive();
extern void MoveSpriteToObjectPos();
extern void LoadObjectPreviewFrames();
extern void target_021e896c();
extern void UpdateObjectCapacityIndicator();

void SelectObjectPreviewSlot(undefined *arg0,undefined *arg1)

{
  if (arg0[0x5ec8] == arg1[0xbc]) {
    return;
  }
  PlaySoundEffect(arg0 + 0x285c,0xe);
  arg0[0x5ec8] = arg1[0xbc];
  MoveSpriteToObjectPos(arg0 + 0x5e0c,arg1,8,4);
  (*(u32 *)target_021a2c98) = (uint)(byte)arg1[0xbc];
  LoadObjectPreviewFrames(arg0);
  target_021e896c(arg0,(*(u32 *)target_021a2c98),0);
  SetAnimationActive(arg0 + 0xcca4,0);
  SetAnimationActive(arg0 + 0xd05c,0);
  UpdateObjectCapacityIndicator(arg0);
  return;
}

