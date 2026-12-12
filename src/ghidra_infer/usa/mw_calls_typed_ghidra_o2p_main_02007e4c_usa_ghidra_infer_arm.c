/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FreeSceneResourceSlots main_02007e4c_usa_ghidra_infer
#define FlushAndDmaCopy target_02002b00
#define gDmaQueue target_020c88a4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

typedef int bool;
extern s32 FlushAndDmaCopy();
extern u8 target_020b7520[];
extern u8 gDmaQueue[];

void FreeSceneResourceSlots(int param_1)

{
  int iVar1;
  
  iVar1 = 0;
  do {
    if (*(int *)(&(*(u8 *)target_020b7520) + iVar1 * 4) != 0) {
      FlushAndDmaCopy(((u32)gDmaQueue),*(int *)(iVar1 * 0xc + param_1 + 4),
                    *(int *)(&(*(u8 *)target_020b7520) + iVar1 * 4),0x200,'\x01');
    }
    iVar1 = iVar1 + 1;
  } while (iVar1 < 7);
  return;
}

