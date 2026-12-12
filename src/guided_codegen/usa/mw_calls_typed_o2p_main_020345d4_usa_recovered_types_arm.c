/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CountSceneChildAnimationFrames main_020345d4_usa_recovered_types
#define IsObjectSlotUsed target_02030964
#define GetObjectAnimationByte target_02030fec
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

typedef unsigned char uchar;
typedef int bool;
typedef unsigned char undefined;

extern s32 IsObjectSlotUsed();
extern u8 GetObjectAnimationByte();

int CountSceneChildAnimationFrames(undefined *arg0)

{
  uchar uVar1;
  int iVar2;
  int iVar3;
  int arg1;
  
  if (*(int *)(arg0 + 4) == 0) {
    return 0;
  }
  iVar3 = 0;
  arg1 = 0;
  do {
    iVar2 = IsObjectSlotUsed(*(int *)(arg0 + 4),arg1);
    if (iVar2 != 0) {
      uVar1 = GetObjectAnimationByte(*(int *)(arg0 + 4),arg1);
      if (uVar1 == '\x02') {
        iVar3 = iVar3 + 4;
      } else {
        iVar3 = iVar3 + 1;
      }
      iVar3 = iVar3 + *(int *)(arg0 + 0x117c);
    }
    arg1 = arg1 + 1;
  } while (arg1 < 0xf);
  return iVar3;
}
