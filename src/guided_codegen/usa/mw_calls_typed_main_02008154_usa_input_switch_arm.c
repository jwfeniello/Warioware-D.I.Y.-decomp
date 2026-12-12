/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadBackgroundGraphicsFromHeader main_02008154_usa_input_switch
#define FlushAndStartDmaCopy target_02002ac0
#define gDmaQueue target_020c88a4
#define GetGraphicsTileBase target_02008ac0
#define GetHeaderU16_02 target_02090efc
#define GetHeaderU16_04 target_02090f0c
#define GetHeaderU16_12 target_02090f1c
#define GetHeaderU16_14 target_02090f2c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef s32 M2C_UNK;

M2C_UNK FlushAndStartDmaCopy();
extern M2C_UNK gDmaQueue;
s32 GetGraphicsTileBase();
s32 GetHeaderU16_02();
s32 GetHeaderU16_04();
s32 GetHeaderU16_12();
s32 GetHeaderU16_14();

void LoadBackgroundGraphicsFromHeader(s32 arg0)
{
  s32 temp_r0;
  s32 temp_r0_2;
  s32 temp_r0_3;
  s32 temp_r0_4;
  s32 var_r4;
  s32 var_r5;
  s32 var_r5_3;
  s32 var_r5_4;
  var_r4 = arg0;
  if (var_r4 == 0x10)
  {
    var_r4 |= 0xC;
  }
  if (var_r4 == 0x20)
  {
    var_r4 |= 0xC;
  }
  if (var_r4 == 0x30)
  {
    var_r4 |= 0xC;
  }
  if (var_r4 & 0x10)
  {
    s32 var_r5_2;
    if (var_r4 & 4)
    {
      var_r5 = 0;
      temp_r0 = GetHeaderU16_02();
      switch (temp_r0)
      {
        case 0x30:
          var_r5 = 0x14000;
          break;

        case 0x50:
          var_r5 = 0x14000;
          break;

        case 0x70:
          var_r5 = 0x18000;
          break;

        case 0x20:
          var_r5 = 0x4000;
          break;

        case 0x40:
          var_r5 = 0x4000;
          break;

        case 0x60:
          var_r5 = 0x8000;
          break;

        case 0x10:
          var_r5 = 0x10000;
          break;

        case 0x1:
          var_r5 = 0x20000;
          break;

        case 0x2:
          var_r5 = 0x20000;
          break;

        case 0x4:
          var_r5 = 0x20000;
          break;

        case 0x8:
          var_r5 = 0x20000;
          break;

        case 0x3:
          var_r5 = 0x20000;
          break;

        case 0x6:
          var_r5 = 0x40000;
          break;

        case 0xC:
          var_r5 = 0x40000;
          break;

        case 0x7:
          var_r5 = 0x60000;
          break;

        case 0xE:
          var_r5 = 0x60000;
          break;

        case 0xF:
          var_r5 = 0x80000;
          break;

        case 0x5:
          var_r5 = 0x40000;
          break;

        case 0x9:
          var_r5 = 0x40000;
          break;

        case 0xA:
          var_r5 = 0x60000;
          break;

        case 0xB:
          var_r5 = 0x60000;
          break;

        case 0xD:
          var_r5 = 0x60000;
          break;

      }

      if (var_r5 != 0)
      {
        FlushAndStartDmaCopy(&gDmaQueue, GetGraphicsTileBase(var_r4 & (~0x28)), 0, var_r5, 1);
      }
    }
    if (var_r4 & 8)
    {
      var_r5_2 = 0;
      temp_r0_2 = GetHeaderU16_04();
      switch (temp_r0_2)
      {
        case 32:
          var_r5_2 = 0x4000;
          break;
        case 0:
          
          break;
        case 64:
          var_r5_2 = 0x4000;
          break;
        case 112:
          var_r5_2 = 0x18000;
          break;
        case 96:
          var_r5_2 = 0x8000;
          break;
        case 16:
          var_r5_2 = 0x10000;
          break;
        case 48:
          var_r5_2 = 0x14000;
          break;
        case 1:
          var_r5_2 = 0x20000;
          break;
        case 2:
          var_r5_2 = 0x20000;
          break;
        case 3:
          var_r5_2 = 0x40000;
          break;
        default: break;
      }

      if (var_r5_2 != 0)
      {
        FlushAndStartDmaCopy(&gDmaQueue, GetGraphicsTileBase(var_r4 & (~0x24)), 0, var_r5_2, 1);
      }
    }
  }
  if (!(var_r4 & 0x20))
  {
    return;
  }
  if (var_r4 & 4)
  {
    var_r5_3 = 0;
    temp_r0_3 = GetHeaderU16_12();
    switch (temp_r0_3)
    {
      case 0x0:
        break;

      case 0x4:
        var_r5_3 = 0x20000;
        break;

      case 0x180:
        var_r5_3 = 0xC000;
        break;

      case 0x80:
        var_r5_3 = 0x8000;
        break;

    }

    if (var_r5_3 != 0)
    {
      FlushAndStartDmaCopy(&gDmaQueue, GetGraphicsTileBase(var_r4 & (~0x18)), 0, var_r5_3, 1);
    }
  }
  if (!(var_r4 & 8))
  {
    return;
  }
  var_r5_4 = 0;
  temp_r0_4 = GetHeaderU16_14();
  switch (temp_r0_4)
  {
    case 0x0:
      break;

    case 0x100:
      var_r5_4 = 0x4000;
      break;

    case 0x8:
      var_r5_4 = 0x20000;
      break;

  }

  if (var_r5_4 == 0)
  {
    return;
  }
  FlushAndStartDmaCopy(&gDmaQueue, GetGraphicsTileBase(var_r4 & (~0x14)), 0, var_r5_4, 1);
}

