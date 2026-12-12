/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadFrameResizeScreen ov017_021fe324_usa_ghidra_stack_proto
#define LoadTwoResources target_0200136c_a1
#define FillTilemapRange target_02008e20_a2
#define LoadScreenTilemap target_02009380_a4
#define ClearTopScreenTilemap target_02038c68_a1
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef s32 M2C_UNK;

typedef int bool;
extern u8 target_021a0ad0[];
extern u8 target_021a0b0c[];
extern u8 target_02205874[];
extern u8 target_02206ca4[];
extern void LoadTwoResources(M2C_UNK *);
extern void FillTilemapRange(void *, u16);
extern void LoadScreenTilemap(void *, M2C_UNK *, s32, s32);
extern void ClearTopScreenTilemap(void *);

void LoadFrameResizeScreen(void *arg0,int arg1)

{
  LoadTwoResources((int *)((u32)target_02206ca4));
  LoadScreenTilemap((void *)((u32)target_021a0ad0),*(int **)(arg1 * 4 + ((u32)target_02205874)),0,0);
  FillTilemapRange((void *)((u32)target_021a0b0c),0);
  ClearTopScreenTilemap(arg0);
  return;
}

