/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetObjectFrameTileCount main_0203127c_usa_ast
#define IsObjectSlotUsed target_02030964
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

typedef unsigned char byte;
typedef unsigned short ushort;
typedef int bool;

extern s32 IsObjectSlotUsed();

ushort GetObjectFrameTileCount(int arg0, int arg1)
{
  short sVar1;
  int iVar2;
  iVar2 = IsObjectSlotUsed(arg0, arg1);
  if (iVar2 == 0)
  {
    return 0;
  }
  sVar1 = *((byte *) (((arg1 * 0x88) + arg0) + 0xb104));
  ;
  return (sVar1 + 1) * ((*((byte *) (((arg1 * 0x88) + arg0) + 0xb104))) + 1);
}

