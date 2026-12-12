/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitMicrogameSceneDisplay_021e8c64 ov025_021e8c64_usa_ghidra_dwarf_records_proto_relocated
#define LoadScreenTilemap target_02009380_a4
#define FreeHeapLocked target_0200274c_a1
#define RegisterPaletteFromData target_0200b2f4_a3
#define RegisterTextureFromData target_0200b3cc_a3
#define LoadTwoResources target_0200136c_a1
#define CheckFileExistsWhenIdle target_0200604c_a2
#define ResetSoundPromptControls target_021efd98
#define ReadTransferDateField target_021efdc0
#define ProcessTransferStateTable target_021efea0
#define SwapHalfwords_021f0844 target_021f0844
#define InitCanvasSurface target_01ff82f0_a3
#define FillBufferRange target_01ff8398_a2
#define CopyTilesWithDefault target_01ff87cc_a3
#define FillTilemapRange target_02008e20_a2
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

typedef unsigned int uint;
typedef unsigned char byte;
typedef unsigned char uchar;
typedef unsigned short ushort;
typedef unsigned long ulong;
typedef signed char sbyte;
typedef signed char schar;
typedef int bool;
typedef unsigned char undefined;
typedef unsigned char undefined1;
typedef unsigned short undefined2;
typedef unsigned int undefined4;
typedef unsigned long long undefined8;
typedef unsigned long long ulonglong;
typedef long long longlong;
typedef int code();
#define true 1
#define false 0
#define CARRY4(a,b) ((u32)(a) > ~(u32)(b))
#define SBORROW4(a,b) (((((u32)(a)^(u32)(b))&((u32)(a)- (u32)(b)^(u32)(a)))>>31)!=0)
#define SCARRY4(a,b) (((((u32)(a)^(u32)(b))^0xffffffffu)&((u32)(a)+(u32)(b)^(u32)(a)))>>31)
#define LZCOUNT(x) __clz((u32)(x))
#define SUB84(a,n) ((u32)((u64)(a)>>(8*(n))))
#define CONCAT31(a,b) (((u32)(a)<<8)|(u8)(b))
#define CONCAT11(a,b) (((u16)(u8)(a)<<8)|(u8)(b))
#define CONCAT22(a,b) (((u32)(u16)(a)<<16)|(u16)(b))
#define CONCAT44(a,b) (((u64)(u32)(a)<<32)|(u32)(b))
#define CONCAT12(a,b) (((u32)(u8)(a)<<16)|(u16)(b))
#define CONCAT13(a,b) (((u32)(u8)(a)<<24)|((u32)(b)&0xffffff))
#define CONCAT14(a,b) (((u64)(u8)(a)<<32)|(u32)(b))
#define SUB42(a,n) ((u16)((u32)(a)>>(8*(n))))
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
extern u8 ResetSoundPromptControls[];
extern u8 target_021efdac[];
extern u8 ReadTransferDateField[];
extern u8 target_021efdd8[];
extern u8 target_021efe00[];
extern u8 ProcessTransferStateTable[];
extern u8 target_021efec8[];
extern u8 target_021f0810[];
extern u8 target_021f081c[];
extern u8 target_021f0830[];
extern u8 SwapHalfwords_021f0844[];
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
                  *(int **)(iVar2 * 4 + ((u32)ResetSoundPromptControls)),0,0);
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
                  *(int **)(iVar2 * 4 + ((u32)ProcessTransferStateTable)),0,0);
    iVar2 = iVar2 + 1;
  } while (iVar2 < 10);
  iVar2 = 0;
  do {
    LoadScreenTilemap((struct Data_LoadScreenTilemap_arg0 *)(arg0[1].padding_0 + iVar2 * 0x14 + 0x418),
                  *(int **)(iVar2 * 4 + ((u32)ReadTransferDateField)),0,0);
    iVar2 = iVar2 + 1;
  } while (iVar2 < 6);
  LoadScreenTilemap((struct Data_LoadScreenTilemap_arg0 *)(arg0[1].padding_0 + 0x490),(int *)((u32)target_021f081c),0,0);
  LoadScreenTilemap((struct Data_LoadScreenTilemap_arg0 *)(arg0[1].padding_0 + 0x4a4),(int *)((u32)target_021f0830),0,0);
  LoadScreenTilemap((struct Data_LoadScreenTilemap_arg0 *)(arg0[1].padding_0 + 0x4b8),(int *)((u32)SwapHalfwords_021f0844),0,0);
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

