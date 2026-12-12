/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetUseLoadedGraphicsRecord ov017_021f5bf0_usa_ast
#define UpdateGraphicsMenuObjects target_021f3ae8
#define CopyCanvasLayerBuffer target_02012c1c
#define GetSpriteTileOffsetForEngine target_020168f8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;

M2C_UNK * CopyCanvasLayerBuffer(M2C_UNK *, void *);
extern M2C_UNK target_021b5d24;
extern M2C_UNK target_021cad24;
void GetSpriteTileOffsetForEngine(void *);
void UpdateGraphicsMenuObjects(void *, s32);

void SetUseLoadedGraphicsRecord(void *arg0, u8 arg1)
{
  s32 var_r5;
  *((u8 *) (((u8 *) arg0) + 0x1CDA8)) = (*((u8 *) (((u8 *) arg0) + 0x23E54)) = arg1);
  if ((*((u8 *) (((u8 *) arg0) + 0x23E54))) != 0)
  {
    var_r5 = 0;
    do
    {
      CopyCanvasLayerBuffer((arg0 + 0x1D440) + (var_r5 << 7), (arg0 + 0x1D940) + (var_r5 << 7));
      GetSpriteTileOffsetForEngine((void *) ((var_r5 * 0xC) + ((s32) (arg0 + 0x1CE04))));
      var_r5 += 1;
    }
    while (var_r5 < 4);
    *((M2C_UNK **) (((u8 *) (&target_021cad24)) + 0xB2C)) = (M2C_UNK *) (*((M2C_UNK **) (((u8 *) arg0) + 0x23E58)));
    UpdateGraphicsMenuObjects(arg0, 0);
    return;
  }
  *((M2C_UNK **) (((u8 *) (&target_021cad24)) + 0xB2C)) = &target_021b5d24;
  UpdateGraphicsMenuObjects(arg0, 0);
}

