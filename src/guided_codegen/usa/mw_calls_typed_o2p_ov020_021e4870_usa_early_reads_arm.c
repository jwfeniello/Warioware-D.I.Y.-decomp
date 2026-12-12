/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReadSceneScrollInput ov020_021e4870_usa_early_reads
#define GetInputStateByte810 target_020059d8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

typedef unsigned int uint;
typedef unsigned char uchar;
typedef int bool;

extern u8 GetInputStateByte810();
extern u8 target_020c975c[];
extern u8 target_020c97d8[];
extern u8 target_021a2c78[];
extern u8 target_021a2c80[];
extern u8 target_021a57a6[];

int ReadSceneScrollInput(void)

{
  uchar uVar1;
  uint uVar2;
  
  if (*(u8 *)((*(s32 *)target_021a2c80) + ((u32)target_021a57a6)) != '\x02') {
    switch((*(u32 *)target_021a2c78)) {
    case 9:
      break;
    case 10:
      break;
    case 0xb:
      break;
    case 0xc:
      break;
    case 0xd:
      break;
    default:
      return 0;
    }
  }
  uVar1 = GetInputStateByte810((void *)((u32)target_020c97d8));
  if (uVar1 != '\0') {
    return 1;
  }
  if (*(u8 *)(target_020c975c+0x78)) uVar2=*(u32 *)(target_020c975c+4); else uVar2=0;
  return (uint)((uVar2 & 1) != 0);
}
