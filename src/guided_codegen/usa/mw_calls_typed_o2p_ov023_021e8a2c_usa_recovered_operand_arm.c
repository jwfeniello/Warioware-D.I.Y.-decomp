/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitMicrogameSceneDisplay_021e8a2c ov023_021e8a2c_usa_recovered_operand
#define FreeHeapLocked target_0200274c_a1
#define LoadScreenTilemap target_02009380_a4
#define RegisterPaletteFromData target_0200b2f4_a3
#define RegisterTextureFromData target_0200b3cc_a3
#define LoadCanvasCharFileWithFormat target_01ff8540_a4
#define LoadTwoResources target_0200136c_a1
#define CheckFileExistsWhenIdle target_0200604c_a2
#define LoadAndRegisterPaletteFile target_0200b288_a3
#define LoadAndRegisterTextureFile target_0200b360_a3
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
struct Data_LoadCanvasCharFileWithFormat_arg0 {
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
struct Data_CopyTilesWithDefault_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u32 field_8;
};
struct Data_CheckFileExistsWhenIdle_arg0_fieldd5030_field0 {
    u8 padding_0[36];
    u32 field_24;
    u32 field_28;
    u32 field_2c;
};
struct Data_CheckFileExistsWhenIdle_arg0_fieldd5030 {
    struct Data_CheckFileExistsWhenIdle_arg0_fieldd5030_field0 * field_0;
    u32 field_4;
    u32 field_8;
    u16 field_c;
    u16 field_e;
};
struct Data_CheckFileExistsWhenIdle_arg0 {
    u8 padding_0[872496];
    struct Data_CheckFileExistsWhenIdle_arg0_fieldd5030 * field_d5030;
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
    u16 field_8;
    u16 field_a;
    u16 field_c;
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
struct Data_func_ov023_021e8a2c_arg0 {
    u8 padding_0[271084];
    u32 field_422ec;
    u32 field_422f0;
    u32 field_422f4;
    u8 padding_422f8[4];
    u32 field_422fc;
    u32 field_42300;
    u32 field_42304;
    u8 padding_42308[4];
    u32 field_4230c;
    u32 field_42310;
    u32 field_42314;
    u8 padding_42318[4];
    u32 field_4231c;
    u32 field_42320;
    u32 field_42324;
};
extern s32 LoadCanvasCharFileWithFormat(struct Data_LoadCanvasCharFileWithFormat_arg0 *, M2C_UNK *, s32, s32);
extern s32 LoadTwoResources(s32);
extern s32 FreeHeapLocked(s32);
extern s32 CheckFileExistsWhenIdle(struct Data_CheckFileExistsWhenIdle_arg0 *, s32);
extern s32 LoadAndRegisterPaletteFile(s32, s32, s32);
extern s32 LoadAndRegisterTextureFile(s32, s32, s32);
extern u32 * RegisterPaletteFromData(u32 *, struct Data_RegisterPaletteFromData_arg1 *, s32);
extern u32 * RegisterTextureFromData(void *, struct Data_RegisterTextureFromData_arg1 *, s32);
extern u8 target_020c94f4[];
extern u8 target_020ca010[];
extern u8 target_021a0b5c[];
extern u8 target_021eee2c[];
extern u8 target_021efa8c[];
extern u8 target_021efad4[];
extern u8 target_021efca4[];
extern u8 target_021efd30[];
extern u8 target_021efdc0[];
extern u8 target_021f03f4[];
extern u8 target_021f0400[];
extern u8 target_021f0410[];
extern u8 target_0223cecc[];
extern u8 target_0223d5b0[];
extern u8 target_0223db3c[];
extern u8 target_0223dfa0[];
extern u8 target_022465c8[];
extern u8 target_02246c14[];
extern void InitCanvasSurface(struct Data_InitCanvasSurface_arg0 *, s32, u32);
extern void FillBufferRange(struct Data_FillBufferRange_arg0 *, s32);
extern void CopyTilesWithDefault(struct Data_CopyTilesWithDefault_arg0 *, s32, s32);
extern void FillTilemapRange(struct Data_FillTilemapRange_arg0 *, u16);
extern void LoadScreenTilemap(struct Data_LoadScreenTilemap_arg0 *, M2C_UNK *, s32, s32);

void InitMicrogameSceneDisplay_021e8a2c(struct Data_func_ov023_021e8a2c_arg0 *arg0)

{
  uint uVar1;
  uint *puVar2;
  int iVar3;
  
  LoadTwoResources(((u32)target_021f03f4));
  { int index0 = 0;
  do {
    LoadCanvasCharFileWithFormat((struct Data_LoadCanvasCharFileWithFormat_arg0 *)(arg0[1].padding_0 + index0 * 0x28 + 4),
                  *(int **)(index0 * 4 + ((u32)target_021efd30)),0,0);
    index0 = index0 + 1;
  } while (index0 < 0x24); }
  InitCanvasSurface((struct Data_InitCanvasSurface_arg0 *)(arg0[1].padding_0 + 0x5a4),1,1);
  FillBufferRange((struct Data_FillBufferRange_arg0 *)(arg0[1].padding_0 + 0x5a4),0);
  { int index0 = 0;
  do {
    LoadScreenTilemap((struct Data_LoadScreenTilemap_arg0 *)(arg0[1].padding_0 + index0 * 0x14 + 0x5cc),
                  *(int **)(index0 * 4 + ((u32)target_021efdc0)),0,0);
    index0 = index0 + 1;
  } while (index0 < 0x35); }
  { int index0 = 0;
  do {
    LoadScreenTilemap((struct Data_LoadScreenTilemap_arg0 *)(arg0[1].padding_0 + index0 * 0x14 + 0x9f0),
                  *(int **)(index0 * 4 + ((u32)target_021efca4)),0,0);
    index0 = index0 + 1;
  } while (index0 < 0x23); }
  { int index0 = 0;
  do {
    LoadScreenTilemap((struct Data_LoadScreenTilemap_arg0 *)(arg0[1].padding_0 + index0 * 0x14 + 0xcac),
                  *(int **)(index0 * 4 + ((u32)target_021efad4)),0,0);
    index0 = index0 + 1;
  } while (index0 < 0x16); }
  { int index0 = 0;
  do {
    LoadScreenTilemap((struct Data_LoadScreenTilemap_arg0 *)(arg0[1].padding_0 + index0 * 0x14 + 0xe64),
                  *(int **)(index0 * 4 + ((u32)target_021efa8c)),0,0);
    index0 = index0 + 1;
  } while (index0 < 0x12); }
  { int index0 = 0;
  do {
    LoadScreenTilemap((struct Data_LoadScreenTilemap_arg0 *)(arg0[1].padding_0 + index0 * 0x14 + 0xfcc),
                  *(int **)(index0 * 4 + ((u32)target_021eee2c)),0,0);
    index0 = index0 + 1;
  } while (index0 < 4); }
  CopyTilesWithDefault((struct Data_CopyTilesWithDefault_arg0 *)(arg0[1].padding_0 + 0x5a4),0x27,0);
  FillTilemapRange((struct Data_FillTilemapRange_arg0 *)((u32)target_021a0b5c),0);
  if (arg0->field_422ec != 0) {
    FreeHeapLocked(arg0->field_422ec);
    arg0->field_422ec = 0;
  }
  if (arg0->field_422f0 != 0) {
    FreeHeapLocked(arg0->field_422f0);
    arg0->field_422f0 = 0;
  }
  uVar1 = LoadAndRegisterPaletteFile((int)&arg0->field_422f4,((u32)target_021f0400),0);
  arg0->field_422ec = uVar1;
  uVar1 = LoadAndRegisterTextureFile((int)arg0->padding_422f8,((u32)target_021f0410),0);
  arg0->field_422f0 = uVar1;
  if (arg0->field_422fc != 0) {
    FreeHeapLocked(arg0->field_422fc);
    arg0->field_422fc = 0;
  }
  if (arg0->field_42300 != 0) {
    FreeHeapLocked(arg0->field_42300);
    arg0->field_42300 = 0;
  }
  puVar2 = RegisterPaletteFromData(&arg0->field_42304,(struct Data_RegisterPaletteFromData_arg1 *)((u32)target_0223cecc),0);
  arg0->field_422fc = (uint)puVar2;
  puVar2 = RegisterTextureFromData(arg0->padding_42308,(struct Data_RegisterTextureFromData_arg1 *)((u32)target_0223d5b0),0);
  arg0->field_42300 = (uint)puVar2;
  if (arg0->field_4230c != 0) {
    FreeHeapLocked(arg0->field_4230c);
    arg0->field_4230c = 0;
  }
  if (arg0->field_42310 != 0) {
    FreeHeapLocked(arg0->field_42310);
    arg0->field_42310 = 0;
  }
  puVar2 = RegisterPaletteFromData(&arg0->field_42314,(struct Data_RegisterPaletteFromData_arg1 *)((u32)target_0223db3c),0);
  arg0->field_4230c = (uint)puVar2;
  puVar2 = RegisterTextureFromData(arg0->padding_42318,(struct Data_RegisterTextureFromData_arg1 *)((u32)target_0223dfa0),0);
  arg0->field_42310 = (uint)puVar2;
  if (arg0->field_4231c != 0) {
    FreeHeapLocked(arg0->field_4231c);
    arg0->field_4231c = 0;
  }
  if (arg0->field_42320 != 0) {
    FreeHeapLocked(arg0->field_42320);
    arg0->field_42320 = 0;
  }
  puVar2 = RegisterPaletteFromData(&arg0->field_42324,(struct Data_RegisterPaletteFromData_arg1 *)((u32)target_022465c8),0);
  arg0->field_4231c = (uint)puVar2;
  puVar2 = RegisterTextureFromData(arg0 + 1,(struct Data_RegisterTextureFromData_arg1 *)((u32)target_02246c14),0);
  arg0->field_42320 = (uint)puVar2;
  CheckFileExistsWhenIdle((struct Data_CheckFileExistsWhenIdle_arg0 *)((u32)target_020ca010),0x36);
  (*(u32 *)(target_020c94f4+0x30)) = 7;
  (*(u32 *)(target_020c94f4+0x158)) = 7;
  (*(u32 *)(target_020c94f4+0x68)) = 1;
  (*(u32 *)(target_020c94f4+0x6c)) = 1;
  (*(u32 *)(target_020c94f4+0x190)) = 1;
  (*(u32 *)(target_020c94f4+0x194)) = 1;
  return;
}
