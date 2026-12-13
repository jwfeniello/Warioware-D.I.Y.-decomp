/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitMicrogameSceneDisplay_021e8c54 ov021_021e8c54_usa_ghidra_dwarf_records_proto_relocated
#define LoadScreenTilemap target_02009380_a4
#define LoadCanvasCharFileWithFormat target_01ff8540_a4
#define FreeHeapLocked target_0200274c_a1
#define gScreens target_020c94f4
#define LoadTwoResources target_0200136c_a1
#define CheckFileExistsWhenIdle target_0200604c_a2
#define LoadAndRegisterPaletteFile target_0200b288_a3
#define LoadAndRegisterTextureFile target_0200b360_a3
#define gSound target_020ca010
#define InitCanvasSurface target_01ff82f0_a3
#define FillCanvas target_01ff8398_a2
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
    u8 padding_8[12];
    u16 field_14;
};
struct Data_CheckFileExistsWhenIdle_arg0 {
    u8 padding_0[872496];
    u32 field_d5030;
    u8 padding_d5034[158];
    u8 field_d50d2;
};
struct Data_LoadScreenTilemap_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u8 padding_8[6];
    u16 field_e;
};
struct Data_func_ov021_021e8c54_arg0 {
    u8 padding_0[271084];
    u32 field_422ec;
    u32 field_422f0;
};
extern s32 LoadCanvasCharFileWithFormat(struct Data_LoadCanvasCharFileWithFormat_arg0 *, M2C_UNK *, s32, s32);
extern s32 LoadTwoResources(s32);
extern s32 FreeHeapLocked(s32);
extern s32 CheckFileExistsWhenIdle(struct Data_CheckFileExistsWhenIdle_arg0 *, s32);
extern s32 LoadAndRegisterPaletteFile(s32, s32, s32);
extern s32 LoadAndRegisterTextureFile(s32, s32, s32);
extern u8 gScreens[];
extern u8 gSound[];
extern u8 target_021ed694[];
extern u8 target_021ed6a0[];
extern u8 target_021ed6d0[];
extern u8 target_021ed6e0[];
extern u8 target_021ed720[];
extern u8 target_021ed730[];
extern u8 target_021ed780[];
extern u8 target_021ed7e0[];
extern u8 target_021ed7f8[];
extern u8 target_021ed828[];
extern u8 target_021ed840[];
extern u8 target_021ee15c[];
extern u8 target_021ee168[];
extern u8 target_021ee178[];
extern u8 target_021ee188[];
extern u8 target_021ee198[];
extern u8 target_021ee1a8[];
extern u8 target_021ee1bc[];
extern u8 target_021ee1d0[];
extern u8 target_021ee1e4[];
extern u8 target_021ee1f8[];
extern u8 target_021ee20c[];
extern u8 target_021ee220[];
extern u8 target_021ee234[];
extern void InitCanvasSurface(struct Data_InitCanvasSurface_arg0 *, s32, u32);
extern void FillCanvas(struct Data_FillBufferRange_arg0 *, s32);
extern void LoadScreenTilemap(struct Data_LoadScreenTilemap_arg0 *, M2C_UNK *, s32, s32);

void InitMicrogameSceneDisplay_021e8c54(struct Data_func_ov021_021e8c54_arg0 *arg0)

{
  uint uVar1;
  int iVar2;
  
  LoadTwoResources(((u32)target_021ee15c));
  InitCanvasSurface((struct Data_InitCanvasSurface_arg0 *)(arg0[1].padding_0 + 0xd8),1,1);
  FillCanvas((struct Data_FillBufferRange_arg0 *)(arg0[1].padding_0 + 0xd8),0);
  iVar2 = 0;
  do {
    LoadScreenTilemap((struct Data_LoadScreenTilemap_arg0 *)(arg0[1].padding_0 + iVar2 * 0x14 + 0x150),
                  *(int **)(iVar2 * 4 + ((u32)target_021ed7e0)),0,0);
    LoadScreenTilemap((struct Data_LoadScreenTilemap_arg0 *)(arg0[1].padding_0 + iVar2 * 0x14 + 0x1c8),
                  *(int **)(iVar2 * 4 + ((u32)target_021ed7f8)),0,0);
    iVar2 = iVar2 + 1;
  } while (iVar2 < 6);
  iVar2 = 0;
  do {
    LoadScreenTilemap((struct Data_LoadScreenTilemap_arg0 *)(arg0[1].padding_0 + iVar2 * 0x14 + 0x240),
                  *(int **)(iVar2 * 4 + ((u32)target_021ed6d0)),0,0);
    LoadScreenTilemap((struct Data_LoadScreenTilemap_arg0 *)(arg0[1].padding_0 + iVar2 * 0x14 + 0x290),
                  *(int **)(iVar2 * 4 + ((u32)target_021ed6e0)),0,0);
    iVar2 = iVar2 + 1;
  } while (iVar2 < 4);
  iVar2 = 0;
  do {
    LoadScreenTilemap((struct Data_LoadScreenTilemap_arg0 *)(arg0[1].padding_0 + iVar2 * 0x14 + 0x2e0),
                  *(int **)(iVar2 * 4 + ((u32)target_021ed720)),0,0);
    LoadScreenTilemap((struct Data_LoadScreenTilemap_arg0 *)(arg0[1].padding_0 + iVar2 * 0x14 + 0x330),
                  *(int **)(iVar2 * 4 + ((u32)target_021ed730)),0,0);
    iVar2 = iVar2 + 1;
  } while (iVar2 < 4);
  iVar2 = 0;
  do {
    LoadScreenTilemap((struct Data_LoadScreenTilemap_arg0 *)(arg0[1].padding_0 + iVar2 * 0x14 + 0x3a8),
                  *(int **)(iVar2 * 4 + ((u32)target_021ed780)),0,0);
    iVar2 = iVar2 + 1;
  } while (iVar2 < 6);
  iVar2 = 0;
  do {
    LoadScreenTilemap((struct Data_LoadScreenTilemap_arg0 *)(arg0[1].padding_0 + iVar2 * 0x14 + 0x420),
                  *(int **)(iVar2 * 4 + ((u32)target_021ed6a0)),0,0);
    iVar2 = iVar2 + 1;
  } while (iVar2 < 4);
  iVar2 = 0;
  do {
    LoadScreenTilemap((struct Data_LoadScreenTilemap_arg0 *)(arg0[1].padding_0 + iVar2 * 0x14 + 0x470),
                  *(int **)(iVar2 * 4 + ((u32)target_021ed828)),0,0);
    iVar2 = iVar2 + 1;
  } while (iVar2 < 6);
  iVar2 = 0;
  do {
    LoadScreenTilemap((struct Data_LoadScreenTilemap_arg0 *)(arg0[1].padding_0 + iVar2 * 0x14 + 0x4e8),
                  *(int **)(iVar2 * 4 + ((u32)target_021ed840)),0,0);
    iVar2 = iVar2 + 1;
  } while (iVar2 < 6);
  iVar2 = 0;
  do {
    LoadScreenTilemap((struct Data_LoadScreenTilemap_arg0 *)(arg0[1].padding_0 + iVar2 * 0x14 + 0x560),
                  *(int **)(iVar2 * 4 + ((u32)target_021ed694)),0,0);
    iVar2 = iVar2 + 1;
  } while (iVar2 < 3);
  LoadScreenTilemap((struct Data_LoadScreenTilemap_arg0 *)(arg0[1].padding_0 + 0x380),(int *)((u32)target_021ee168),0,0);
  LoadScreenTilemap((struct Data_LoadScreenTilemap_arg0 *)(arg0[1].padding_0 + 0x394),(int *)((u32)target_021ee178),0,0);
  CheckFileExistsWhenIdle((struct Data_CheckFileExistsWhenIdle_arg0 *)((u32)gSound),0x35);
  if (arg0->field_422ec != 0) {
    FreeHeapLocked(arg0->field_422ec);
    arg0->field_422ec = 0;
  }
  if (arg0->field_422f0 != 0) {
    FreeHeapLocked(arg0->field_422f0);
    arg0->field_422f0 = 0;
  }
  uVar1 = LoadAndRegisterPaletteFile((int)(arg0 + 1),((u32)target_021ee188),0);
  arg0->field_422ec = uVar1;
  uVar1 = LoadAndRegisterTextureFile((int)(arg0[1].padding_0 + 4),((u32)target_021ee198),0);
  arg0->field_422f0 = uVar1;
  LoadCanvasCharFileWithFormat((struct Data_LoadCanvasCharFileWithFormat_arg0 *)(arg0[1].padding_0 + 0x38),(int *)((u32)target_021ee1a8),0,0);
  LoadCanvasCharFileWithFormat((struct Data_LoadCanvasCharFileWithFormat_arg0 *)(arg0[1].padding_0 + 0x60),(int *)((u32)target_021ee1bc),0,0);
  LoadCanvasCharFileWithFormat((struct Data_LoadCanvasCharFileWithFormat_arg0 *)(arg0[1].padding_0 + 0x88),(int *)((u32)target_021ee1d0),0,0);
  LoadCanvasCharFileWithFormat((struct Data_LoadCanvasCharFileWithFormat_arg0 *)(arg0[1].padding_0 + 0xb0),(int *)((u32)target_021ee1e4),0,0);
  LoadScreenTilemap((struct Data_LoadScreenTilemap_arg0 *)(arg0[1].padding_0 + 0x100),(int *)((u32)target_021ee1f8),0,0);
  LoadScreenTilemap((struct Data_LoadScreenTilemap_arg0 *)(arg0[1].padding_0 + 0x114),(int *)((u32)target_021ee20c),0,0);
  LoadScreenTilemap((struct Data_LoadScreenTilemap_arg0 *)(arg0[1].padding_0 + 0x128),(int *)((u32)target_021ee220),0,0);
  LoadScreenTilemap((struct Data_LoadScreenTilemap_arg0 *)(arg0[1].padding_0 + 0x13c),(int *)((u32)target_021ee234),0,0);
  (*(u32 *)(gScreens+0x1cc)) = 0x80;
  (*(u32 *)(gScreens+0x1d0)) = 0x60;
  return;
}

