/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitMicrogameSceneDisplay_021e8c64 ov025_021e8c64_usa_ghidra_dwarf_records_proto_relocated
#define LoadScreenTilemap target_02009380_a4
#define FreeHeapLocked target_0200274c_a1
#define RegisterPaletteFromData target_0200b2f4_a3
#define RegisterTextureFromData target_0200b3cc_a3
#define LoadTwoResources target_0200136c_a1
#define CheckFileExistsWhenIdle target_0200604c_a2
#define InitCanvasSurface target_01ff82f0_a3
#define FillBufferRange target_01ff8398_a2
#define CopyTilesWithDefault target_01ff87cc_a3
#define FillTilemapRange target_02008e20_a2
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef s32 M2C_UNK;

typedef unsigned int uint;
typedef int bool;
struct Data_InitCanvasSurface_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u32 field_8;
    u32 field_c;
    u32 field_10;
    u16 field_14;
    u8 padding_16[2];
    u32 field_18;
    u32 field_1c;
    u32 field_20;
    u32 field_24;
};
struct Data_FillBufferRange_arg0 {
    u8 padding_0[8];
    u32 field_8;
};
struct Data_CopyTilesWithDefault_arg0 {
    u8 padding_0[8];
    u32 field_8;
};
struct Data_CheckFileExistsWhenIdle_arg0 {
    u8 padding_0[872496];
    u32 field_d5030;
    u8 padding_d5034[158];
    u8 field_d50d2;
};
struct Data_FillTilemapRange_arg0 {
    u8 padding_0[8];
    u16 field_8;
};
struct Data_LoadScreenTilemap_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u8 padding_8[6];
    u16 field_e;
};
struct Data_RegisterPaletteFromData_arg1 {
    u32 field_0;
    u8 padding_4[4];
    u32 field_8;
};
struct Data_RegisterTextureFromData_arg1 {
    u32 field_0;
    u8 padding_4[4];
    u32 field_8;
};
struct Data_func_ov025_021e8c64_arg0 {
    u8 padding_0[271084];
    u32 field_422ec;
    u32 field_422f0;
    u8 padding_422f4[8];
    u32 field_422fc;
    u32 field_42300;
    u8 padding_42304[8];
    u32 field_4230c;
    u32 field_42310;
};
extern s32 LoadTwoResources(s32);
extern s32 FreeHeapLocked(s32);
extern s32 CheckFileExistsWhenIdle(struct Data_CheckFileExistsWhenIdle_arg0 *, s32);
extern u32 * RegisterPaletteFromData(void *, struct Data_RegisterPaletteFromData_arg1 *, s32);
extern u32 * RegisterTextureFromData(void *, struct Data_RegisterTextureFromData_arg1 *, s32);
extern u8 target_020ca010[];
extern u8 target_021a0b5c[];
extern u8 target_021efd98[];
extern u8 target_021efdac[];
extern u8 target_021efdc0[];
extern u8 target_021efdd8[];
extern u8 target_021efe00[];
extern u8 target_021efea0[];
extern u8 target_021efec8[];
extern u8 target_021f0810[];
extern u8 target_021f081c[];
extern u8 target_021f0830[];
extern u8 target_021f0844[];
extern u8 target_021f0854[];
extern u8 target_021f0864[];
extern u8 target_021f0878[];
extern u8 target_021f088c[];
extern u8 target_021f089c[];
extern u8 target_021f08ac[];
extern u8 target_021f08bc[];
extern u8 target_021f08cc[];
extern u8 target_021f08dc[];
extern u8 target_021f08ec[];
extern u8 target_021f0904[];
extern u8 target_021f091c[];
extern u8 target_021f0930[];
extern u8 target_021f0944[];
extern u8 target_021f0958[];
extern u8 target_021f7b30[];
extern u8 target_021f8314[];
extern u8 target_021f8bf8[];
extern u8 target_021f8ffc[];
extern u8 target_021f9a98[];
extern u8 target_021f9dec[];
extern void InitCanvasSurface(struct Data_InitCanvasSurface_arg0 *, s32, u32);
extern void FillBufferRange(struct Data_FillBufferRange_arg0 *, s32);
extern void CopyTilesWithDefault(struct Data_CopyTilesWithDefault_arg0 *, s32, s32);
extern void FillTilemapRange(struct Data_FillTilemapRange_arg0 *, u16);
extern void LoadScreenTilemap(struct Data_LoadScreenTilemap_arg0 *, M2C_UNK *, s32, s32);

void InitMicrogameSceneDisplay_021e8c64(struct Data_func_ov025_021e8c64_arg0 *arg0)

{
  uint *puVar1;
  int iVar2;
  
  LoadTwoResources(((u32)target_021f0810));
  InitCanvasSurface((struct Data_InitCanvasSurface_arg0 *)(arg0[1].padding_0 + 8),1,1);
  FillBufferRange((struct Data_FillBufferRange_arg0 *)(arg0[1].padding_0 + 8),0);
  iVar2 = 0;
  do {
    LoadScreenTilemap((struct Data_LoadScreenTilemap_arg0 *)(arg0[1].padding_0 + iVar2 * 0x14 + 0x30),
                  *(int **)(iVar2 * 4 + ((u32)target_021efd98)),0,0);
    LoadScreenTilemap((struct Data_LoadScreenTilemap_arg0 *)(arg0[1].padding_0 + iVar2 * 0x14 + 0x94),
                  *(int **)(iVar2 * 4 + ((u32)target_021efdac)),0,0);
    iVar2 = iVar2 + 1;
  } while (iVar2 < 5);
  iVar2 = 0;
  do {
    LoadScreenTilemap((struct Data_LoadScreenTilemap_arg0 *)(arg0[1].padding_0 + iVar2 * 0x14 + 0xf8),
                  *(int **)(iVar2 * 4 + ((u32)target_021efec8)),0,0);
    LoadScreenTilemap((struct Data_LoadScreenTilemap_arg0 *)(arg0[1].padding_0 + iVar2 * 0x14 + 0x1c0),
                  *(int **)(iVar2 * 4 + ((u32)target_021efdd8)),0,0);
    iVar2 = iVar2 + 1;
  } while (iVar2 < 10);
  iVar2 = 0;
  do {
    LoadScreenTilemap((struct Data_LoadScreenTilemap_arg0 *)(arg0[1].padding_0 + iVar2 * 0x14 + 0x288),
                  *(int **)(iVar2 * 4 + ((u32)target_021efe00)),0,0);
    LoadScreenTilemap((struct Data_LoadScreenTilemap_arg0 *)(arg0[1].padding_0 + iVar2 * 0x14 + 0x350),
                  *(int **)(iVar2 * 4 + ((u32)target_021efea0)),0,0);
    iVar2 = iVar2 + 1;
  } while (iVar2 < 10);
  iVar2 = 0;
  do {
    LoadScreenTilemap((struct Data_LoadScreenTilemap_arg0 *)(arg0[1].padding_0 + iVar2 * 0x14 + 0x418),
                  *(int **)(iVar2 * 4 + ((u32)target_021efdc0)),0,0);
    iVar2 = iVar2 + 1;
  } while (iVar2 < 6);
  LoadScreenTilemap((struct Data_LoadScreenTilemap_arg0 *)(arg0[1].padding_0 + 0x490),(int *)((u32)target_021f081c),0,0);
  LoadScreenTilemap((struct Data_LoadScreenTilemap_arg0 *)(arg0[1].padding_0 + 0x4a4),(int *)((u32)target_021f0830),0,0);
  LoadScreenTilemap((struct Data_LoadScreenTilemap_arg0 *)(arg0[1].padding_0 + 0x4b8),(int *)((u32)target_021f0844),0,0);
  LoadScreenTilemap((struct Data_LoadScreenTilemap_arg0 *)(arg0[1].padding_0 + 0x4cc),(int *)((u32)target_021f0854),0,0);
  LoadScreenTilemap((struct Data_LoadScreenTilemap_arg0 *)(arg0[1].padding_0 + 0x4e0),(int *)((u32)target_021f0864),0,0);
  LoadScreenTilemap((struct Data_LoadScreenTilemap_arg0 *)(arg0[1].padding_0 + 0x4f4),(int *)((u32)target_021f0878),0,0);
  LoadScreenTilemap((struct Data_LoadScreenTilemap_arg0 *)(arg0[1].padding_0 + 0x508),(int *)((u32)target_021f088c),0,0);
  LoadScreenTilemap((struct Data_LoadScreenTilemap_arg0 *)(arg0[1].padding_0 + 0x51c),(int *)((u32)target_021f089c),0,0);
  LoadScreenTilemap((struct Data_LoadScreenTilemap_arg0 *)(arg0[1].padding_0 + 0x530),(int *)((u32)target_021f08ac),0,0);
  LoadScreenTilemap((struct Data_LoadScreenTilemap_arg0 *)(arg0[1].padding_0 + 0x544),(int *)((u32)target_021f08bc),0,0);
  LoadScreenTilemap((struct Data_LoadScreenTilemap_arg0 *)(arg0[1].padding_0 + 0x558),(int *)((u32)target_021f08cc),0,0);
  LoadScreenTilemap((struct Data_LoadScreenTilemap_arg0 *)(arg0[1].padding_0 + 0x56c),(int *)((u32)target_021f08dc),0,0);
  LoadScreenTilemap((struct Data_LoadScreenTilemap_arg0 *)(arg0[1].padding_0 + 0x580),(int *)((u32)target_021f08ec),0,0);
  LoadScreenTilemap((struct Data_LoadScreenTilemap_arg0 *)(arg0[1].padding_0 + 0x594),(int *)((u32)target_021f0904),0,0);
  LoadScreenTilemap((struct Data_LoadScreenTilemap_arg0 *)(arg0[1].padding_0 + 0x5a8),(int *)((u32)target_021f091c),0,0);
  LoadScreenTilemap((struct Data_LoadScreenTilemap_arg0 *)(arg0[1].padding_0 + 0x5bc),(int *)((u32)target_021f0930),0,0);
  LoadScreenTilemap((struct Data_LoadScreenTilemap_arg0 *)(arg0[1].padding_0 + 0x5d0),(int *)((u32)target_021f0944),0,0);
  LoadScreenTilemap((struct Data_LoadScreenTilemap_arg0 *)(arg0[1].padding_0 + 0x5e4),(int *)((u32)target_021f0958),0,0);
  CopyTilesWithDefault((struct Data_CopyTilesWithDefault_arg0 *)(arg0[1].padding_0 + 8),0x27,0);
  FillTilemapRange((struct Data_FillTilemapRange_arg0 *)((u32)target_021a0b5c),0);
  if (arg0->field_422ec != 0) {
    FreeHeapLocked(arg0->field_422ec);
    arg0->field_422ec = 0;
  }
  if (arg0->field_422f0 != 0) {
    FreeHeapLocked(arg0->field_422f0);
    arg0->field_422f0 = 0;
  }
  puVar1 = RegisterPaletteFromData(arg0->padding_422f4,(struct Data_RegisterPaletteFromData_arg1 *)((u32)target_021f7b30),0);
  arg0->field_422ec = (uint)puVar1;
  puVar1 = RegisterTextureFromData(arg0->padding_422f4 + 4,(struct Data_RegisterTextureFromData_arg1 *)((u32)target_021f8314),0);
  arg0->field_422f0 = (uint)puVar1;
  if (arg0->field_422fc != 0) {
    FreeHeapLocked(arg0->field_422fc);
    arg0->field_422fc = 0;
  }
  if (arg0->field_42300 != 0) {
    FreeHeapLocked(arg0->field_42300);
    arg0->field_42300 = 0;
  }
  puVar1 = RegisterPaletteFromData(arg0->padding_42304,(struct Data_RegisterPaletteFromData_arg1 *)((u32)target_021f8bf8),0);
  arg0->field_422fc = (uint)puVar1;
  puVar1 = RegisterTextureFromData(arg0->padding_42304 + 4,(struct Data_RegisterTextureFromData_arg1 *)((u32)target_021f8ffc),0);
  arg0->field_42300 = (uint)puVar1;
  if (arg0->field_4230c != 0) {
    FreeHeapLocked(arg0->field_4230c);
    arg0->field_4230c = 0;
  }
  if (arg0->field_42310 != 0) {
    FreeHeapLocked(arg0->field_42310);
    arg0->field_42310 = 0;
  }
  puVar1 = RegisterPaletteFromData(arg0 + 1,(struct Data_RegisterPaletteFromData_arg1 *)((u32)target_021f9a98),0);
  arg0->field_4230c = (uint)puVar1;
  puVar1 = RegisterTextureFromData(arg0[1].padding_0 + 4,(struct Data_RegisterTextureFromData_arg1 *)((u32)target_021f9dec),0);
  arg0->field_42310 = (uint)puVar1;
  CheckFileExistsWhenIdle((struct Data_CheckFileExistsWhenIdle_arg0 *)((u32)target_020ca010),0x37);
  return;
}

