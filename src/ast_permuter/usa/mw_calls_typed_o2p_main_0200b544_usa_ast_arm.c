/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SkipTextControlCode_0200b544 main_0200b544_usa_ast
#define GetUtf8SequenceLength target_020011ec
#define GetGraphicsTileBase target_02008ac0
#define GetTilemapCell target_0200967c
#define GetResourceSize target_02009ee8
#define FindBlockCHARAndInit target_020884bc
#define FindBlockPLTTAndInit target_02088554
#define GetNscrScreenData target_020885a0
#define NNS_G2dEntryOamManExOam target_020892c4
#define NNS_G2dApplyOamManExToBaseModule target_02089364
#define InitThreeSlotsInvalid target_020896ec
#define NNS_G2dLoadImage1DMapping target_02089710
#define NNS_G2dMakeCellToOams target_02089b5c
#define NNS_G2dFontFindGlyphIndex target_0208a018
#define NNS_G2dFontGetCharWidthsFromIndex target_0208a060
#define G2_GetBG0ScrPtr target_02090f3c
#define GetSubBg0ScreenBase target_02090f70
#define G2_GetBG1ScrPtr target_02090f90
#define GetSubBg1ScreenBase target_02090fc4
#define G2_GetBG2ScrPtr target_02090fe4
#define G2S_GetBG2ScrPtr target_02091068
#define G2_GetBG3ScrPtr target_020910dc
#define G2S_GetBG3ScrPtr target_02091160
#define GetTilemapCellAddress target_020099ec
#define NNS_G2dEntryOamManagerAffine target_02088d2c
#define GetHeaderU16_02 target_02090efc
#define GetHeaderU16_04 target_02090f0c
#define GetHeaderU16_12 target_02090f1c
#define GetHeaderU16_14 target_02090f2c
#define LoadFile target_02001304
#define AllocWithFlags target_02002730
#define FreeHeapLocked target_0200274c
#define FlushAndStartDmaCopy target_02002ac0
#define FlushAndDmaCopy target_02002b00
#define LoadPaletteData target_02007a08
#define AllocTilemapBuffer target_02008cb4
#define ReleaseTileBuffer target_02008dec
#define FillBackgroundLayerDma target_02008e38
#define CopyGraphicsDataToVram target_02008f1c
#define SetTilemapCell target_020094f0
#define SetTilemapCellPalette target_0200952c
#define NNS_G2dApplyOamManagerToHW target_02088df0
#define NNS_G2dResetOamManagerBuffer target_02088ff4
#define ResetRecordPairTable target_020891a4
#define MTX_ScaleApply22 target_0208f680
#define CopyHalfwords target_020954f0
#define Copy32 target_02095540
#define MemCopy32 target_020955c4
#define MemCopyAsm target_020956d8
#define RegisterGraphicsResourceData target_02095860
#define strncpy target_020ab4f0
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
typedef unsigned short ushort;
typedef unsigned long ulong;
typedef signed char sbyte;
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
#define CONCAT11(a,b) (((u16)(u8)(a)<<8)|(u8)(b))
#define CONCAT22(a,b) (((u32)(u16)(a)<<16)|(u16)(b))
#define CONCAT44(a,b) (((u64)(u32)(a)<<32)|(u32)(b))
extern s32 GetUtf8SequenceLength();
extern s32 GetGraphicsTileBase();
extern s32 GetTilemapCell();
extern s32 GetResourceSize();
extern s32 FindBlockCHARAndInit();
extern s32 FindBlockPLTTAndInit();
extern s32 GetNscrScreenData();
extern s32 NNS_G2dEntryOamManExOam();
extern s32 NNS_G2dApplyOamManExToBaseModule();
extern s32 InitThreeSlotsInvalid();
extern s32 NNS_G2dLoadImage1DMapping();
extern s32 NNS_G2dMakeCellToOams();
extern s32 NNS_G2dFontFindGlyphIndex();
extern s32 NNS_G2dFontGetCharWidthsFromIndex();
extern s32 G2_GetBG0ScrPtr();
extern s32 GetSubBg0ScreenBase();
extern s32 G2_GetBG1ScrPtr();
extern s32 GetSubBg1ScreenBase();
extern s32 G2_GetBG2ScrPtr();
extern s32 G2S_GetBG2ScrPtr();
extern s32 G2_GetBG3ScrPtr();
extern s32 G2S_GetBG3ScrPtr();
extern u16 * GetTilemapCellAddress();
extern u16 NNS_G2dEntryOamManagerAffine();
extern u16 GetHeaderU16_02();
extern u16 GetHeaderU16_04();
extern u16 GetHeaderU16_12();
extern u16 GetHeaderU16_14();
extern u32 target_020b7520;
extern u32 target_020ba9c0;
extern u32 target_020c88a4;
extern u32 target_021a0ad0;
extern u32 target_021a0b70;
extern u32 target_021a0ba8;
extern u32 target_021a2708;
extern void LoadFile();
extern void AllocWithFlags();
extern void FreeHeapLocked();
extern void FlushAndStartDmaCopy();
extern void FlushAndDmaCopy();
extern void LoadPaletteData();
extern void AllocTilemapBuffer();
extern void ReleaseTileBuffer();
extern void FillBackgroundLayerDma();
extern void CopyGraphicsDataToVram();
extern void SetTilemapCell();
extern void SetTilemapCellPalette();
extern void NNS_G2dApplyOamManagerToHW();
extern void NNS_G2dResetOamManagerBuffer();
extern void ResetRecordPairTable();
extern void MTX_ScaleApply22();
extern void CopyHalfwords();
extern void Copy32();
extern void MemCopy32();
extern void MemCopyAsm();
extern void RegisterGraphicsResourceData();
extern void strncpy();


int SkipTextControlCode_0200b544(undefined *arg0)
{
  char *pcVar1;
  if ((*(*((char **) arg0))) == '\x1a')
  {
    pcVar1 = (*((char **) arg0) = (*((char **) arg0)) + 1);
    *((char **) arg0) = pcVar1 + (*pcVar1);
    return 1;
  }
  return 0;
}



