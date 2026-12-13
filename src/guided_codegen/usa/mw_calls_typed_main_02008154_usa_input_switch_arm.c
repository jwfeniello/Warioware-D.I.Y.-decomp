/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearGraphicsVram main_02008154_usa_input_switch
#define GetGraphicsTileBase target_02008ac0
#define FlushAndStartDmaCopy target_02002ac0
#define gDmaQueue target_020c88a4
#define GetHeaderU16_02 target_02090efc
#define GetHeaderU16_04 target_02090f0c
#define GetHeaderU16_12 target_02090f1c
#define GetHeaderU16_14 target_02090f2c
/* NAMES END */
#include "wwdiy/widget.h"

/* A 32-bit DMA fill (the name says copy): queue, destination, value,
 * size, flush. */
int FlushAndStartDmaCopy();
extern int gDmaQueue;
int GetGraphicsTileBase();
/* The SDK's VRAM bank queries (GX_GetBankForBG, GX_GetBankForOBJ,
 * GX_GetBankForSubBG, GX_GetBankForSubOBJ): the VRAM_BANK_* mask of the
 * banks assigned to each. */
int GetHeaderU16_02();
int GetHeaderU16_04();
int GetHeaderU16_12();
int GetHeaderU16_14();

/* Clears the VRAM of the targets in `target` to 0: for main/sub BG and
 * OBJ, as many bytes from the character base (GetGraphicsTileBase) as the
 * VRAM banks assigned to it hold. An engine bit alone (0x10, 0x20 or
 * 0x30) means both BG and OBJ. */
void ClearGraphicsVram(int target)
{
  int banks;
  int size;
  int objSize;
  int subSize;
  int subObjSize;
  if (target == GRAPHICS_MAIN_ENGINE)
  {
    target |= GRAPHICS_BG | GRAPHICS_OBJ;
  }
  if (target == GRAPHICS_SUB_ENGINE)
  {
    target |= GRAPHICS_BG | GRAPHICS_OBJ;
  }
  if (target == (GRAPHICS_MAIN_ENGINE | GRAPHICS_SUB_ENGINE))
  {
    target |= GRAPHICS_BG | GRAPHICS_OBJ;
  }
  if (target & GRAPHICS_MAIN_ENGINE)
  {
    if (target & GRAPHICS_BG)
    {
      size = 0;
      banks = GetHeaderU16_02();
      switch (banks)
      {
        case VRAM_BANK_E | VRAM_BANK_F:
          size = VRAM_SIZE_80K;
          break;

        case VRAM_BANK_E | VRAM_BANK_G:
          size = VRAM_SIZE_80K;
          break;

        case VRAM_BANK_E | VRAM_BANK_F | VRAM_BANK_G:
          size = VRAM_SIZE_96K;
          break;

        case VRAM_BANK_F:
          size = VRAM_SIZE_16K;
          break;

        case VRAM_BANK_G:
          size = VRAM_SIZE_16K;
          break;

        case VRAM_BANK_F | VRAM_BANK_G:
          size = VRAM_SIZE_32K;
          break;

        case VRAM_BANK_E:
          size = VRAM_SIZE_64K;
          break;

        case VRAM_BANK_A:
          size = VRAM_SIZE_128K;
          break;

        case VRAM_BANK_B:
          size = VRAM_SIZE_128K;
          break;

        case VRAM_BANK_C:
          size = VRAM_SIZE_128K;
          break;

        case VRAM_BANK_D:
          size = VRAM_SIZE_128K;
          break;

        case VRAM_BANK_A | VRAM_BANK_B:
          size = VRAM_SIZE_128K; /* 256 KB of banks, but the code clears 128 KB */
          break;

        case VRAM_BANK_B | VRAM_BANK_C:
          size = VRAM_SIZE_256K;
          break;

        case VRAM_BANK_C | VRAM_BANK_D:
          size = VRAM_SIZE_256K;
          break;

        case VRAM_BANK_A | VRAM_BANK_B | VRAM_BANK_C:
          size = VRAM_SIZE_384K;
          break;

        case VRAM_BANK_B | VRAM_BANK_C | VRAM_BANK_D:
          size = VRAM_SIZE_384K;
          break;

        case VRAM_BANK_A | VRAM_BANK_B | VRAM_BANK_C | VRAM_BANK_D:
          size = VRAM_SIZE_512K;
          break;

        case VRAM_BANK_A | VRAM_BANK_C:
          size = VRAM_SIZE_256K;
          break;

        case VRAM_BANK_A | VRAM_BANK_D:
          size = VRAM_SIZE_256K;
          break;

        case VRAM_BANK_B | VRAM_BANK_D:
          size = VRAM_SIZE_384K; /* 256 KB of banks */
          break;

        case VRAM_BANK_A | VRAM_BANK_B | VRAM_BANK_D:
          size = VRAM_SIZE_384K;
          break;

        case VRAM_BANK_A | VRAM_BANK_C | VRAM_BANK_D:
          size = VRAM_SIZE_384K;
          break;

      }

      if (size != 0)
      {
        FlushAndStartDmaCopy(&gDmaQueue, GetGraphicsTileBase(GRAPHICS_ONLY_MAIN_BG(target)), 0, size, DMA_FLUSH);
      }
    }
    if (target & GRAPHICS_OBJ)
    {
      objSize = 0;
      banks = GetHeaderU16_04();
      switch (banks)
      {
        case VRAM_BANK_F:
          objSize = VRAM_SIZE_16K;
          break;
        case 0:
          
          break;
        case VRAM_BANK_G:
          objSize = VRAM_SIZE_16K;
          break;
        case VRAM_BANK_E | VRAM_BANK_F | VRAM_BANK_G:
          objSize = VRAM_SIZE_96K;
          break;
        case VRAM_BANK_F | VRAM_BANK_G:
          objSize = VRAM_SIZE_32K;
          break;
        case VRAM_BANK_E:
          objSize = VRAM_SIZE_64K;
          break;
        case VRAM_BANK_E | VRAM_BANK_F:
          objSize = VRAM_SIZE_80K;
          break;
        case VRAM_BANK_A:
          objSize = VRAM_SIZE_128K;
          break;
        case VRAM_BANK_B:
          objSize = VRAM_SIZE_128K;
          break;
        case VRAM_BANK_A | VRAM_BANK_B:
          objSize = VRAM_SIZE_256K;
          break;
        default: break;
      }

      if (objSize != 0)
      {
        FlushAndStartDmaCopy(&gDmaQueue, GetGraphicsTileBase(GRAPHICS_ONLY_MAIN_OBJ(target)), 0, objSize, DMA_FLUSH);
      }
    }
  }
  if (!(target & GRAPHICS_SUB_ENGINE))
  {
    return;
  }
  if (target & GRAPHICS_BG)
  {
    subSize = 0;
    banks = GetHeaderU16_12();
    switch (banks)
    {
      case 0:
        break;

      case VRAM_BANK_C:
        subSize = VRAM_SIZE_128K;
        break;

      case VRAM_BANK_H | VRAM_BANK_I:
        subSize = VRAM_SIZE_48K;
        break;

      case VRAM_BANK_H:
        subSize = VRAM_SIZE_32K;
        break;

    }

    if (subSize != 0)
    {
      FlushAndStartDmaCopy(&gDmaQueue, GetGraphicsTileBase(GRAPHICS_ONLY_SUB_BG(target)), 0, subSize, DMA_FLUSH);
    }
  }
  if (!(target & GRAPHICS_OBJ))
  {
    return;
  }
  subObjSize = 0;
  banks = GetHeaderU16_14();
  switch (banks)
  {
    case 0:
      break;

    case VRAM_BANK_I:
      subObjSize = VRAM_SIZE_16K;
      break;

    case VRAM_BANK_D:
      subObjSize = VRAM_SIZE_128K;
      break;

  }

  if (subObjSize == 0)
  {
    return;
  }
  FlushAndStartDmaCopy(&gDmaQueue, GetGraphicsTileBase(GRAPHICS_ONLY_SUB_OBJ(target)), 0, subObjSize, DMA_FLUSH);
}
