/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadGraphicsSlotFile_021f593c ov017_021f593c_usa_arena
#define CopyCanvasLayerBuffer target_02012c1c_a2
#define LoadFile target_02001304_a2
#define LoadTwoResources target_0200136c_a1
#define FreeHeapLocked target_0200274c_a1
#define ClearAndInitRecord_0202e7c0 target_0202e7c0_a1
#define AllocWithFlags target_02002730_a2
#define ReleaseImageBuffer target_01ff8364_a1
#define WritePackedTileRegion target_01ff8bc4_a2
#define LoadAndValidateSaveRecord target_0202d79c_a3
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
struct Data_ReleaseImageBuffer_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u32 field_8;
    u32 field_c;
    u32 field_10;
};
struct Data_WritePackedTileRegion_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u8 padding_8[4];
    u32 field_c;
    u8 padding_10[4];
    u16 field_14;
    u8 padding_16[2];
    s32 field_18;
    s32 field_1c;
    s32 field_20;
    s32 field_24;
};
struct Data_CopyCanvasLayerBuffer_arg1 {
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
    u32 field_28;
};
struct Data_CopyCanvasLayerBuffer_arg0 {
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
    u32 field_28;
    u8 padding_2c[56];
    u32 field_64;
    u32 field_68;
    u32 field_6c;
    u32 field_70;
};
struct Data_LoadAndValidateSaveRecord_arg0 {
    u16 field_0;
    u16 field_2;
    u32 field_4;
    u8 padding_8[8];
    u32 field_10;
    u32 field_14;
    u8 padding_18[140];
    u8 field_a4;
    u8 padding_a5[91];
    u8 field_100;
    u8 field_101;
    u8 field_102;
    u8 padding_103[3];
    u8 field_106;
};
struct Data_func_ov017_021f593c_arg0_field23e58 {
    u16 field_0;
    u16 field_2;
    u32 field_4;
    u8 padding_8[8];
    u32 field_10;
    u32 field_14;
    u8 padding_18[140];
    u8 field_a4;
    u8 padding_a5[91];
    u8 field_100;
    u8 field_101;
    u8 field_102;
    u8 padding_103[3];
    u8 field_106;
};
struct Data_func_ov017_021f593c_arg0 {
    u8 padding_0[118340];
    u32 field_1ce44;
    u32 field_1ce48;
    u32 field_1ce4c;
    u32 field_1ce50;
    u16 field_1ce54;
    u8 padding_1ce56[2];
    u32 field_1ce58;
    u32 field_1ce5c;
    u32 field_1ce60;
    u32 field_1ce64;
    u32 field_1ce68;
    u8 padding_1ce6c[2776];
    u32 field_1d944;
    u32 field_1d948;
    u32 field_1d94c;
    u32 field_1d950;
    u16 field_1d954;
    u8 padding_1d956[2];
    s32 field_1d958;
    s32 field_1d95c;
    s32 field_1d960;
    s32 field_1d964;
    u32 field_1d968;
    u8 padding_1d96c[56];
    u32 field_1d9a4;
    u32 field_1d9a8;
    u32 field_1d9ac;
    u32 field_1d9b0;
    u8 padding_1d9b4[25764];
    struct Data_func_ov017_021f593c_arg0_field23e58 * field_23e58;
};
extern M2C_UNK * CopyCanvasLayerBuffer(struct Data_CopyCanvasLayerBuffer_arg0 *, struct Data_CopyCanvasLayerBuffer_arg1 *);
extern s32 LoadFile(s32, s32);
extern s32 LoadTwoResources(s32);
extern s32 FreeHeapLocked(s32);
extern s32 ClearAndInitRecord_0202e7c0(s32);
extern u8 target_02205520[];
extern void * AllocWithFlags(u32, s32);
extern void ReleaseImageBuffer(struct Data_ReleaseImageBuffer_arg0 *);
extern void WritePackedTileRegion(struct Data_WritePackedTileRegion_arg0 *, u8 *);
extern void LoadAndValidateSaveRecord(struct Data_LoadAndValidateSaveRecord_arg0 *, s32, s32);

void LoadGraphicsSlotFile_021f593c(struct Data_func_ov017_021f593c_arg0 *arg0,int arg1)

{
  struct Data_func_ov017_021f593c_arg0_field23e58 *arg0_00;
  int iVar1;
  
  LoadTwoResources(((u32)target_02205520));
  if (arg0->field_23e58 != (struct Data_func_ov017_021f593c_arg0_field23e58 *)0x0) {
    FreeHeapLocked((int)arg0->field_23e58);
    arg0->field_23e58 = (struct Data_func_ov017_021f593c_arg0_field23e58 *)0x0;
  }
  arg0_00 = AllocWithFlags(0x10000,1);
  arg0->field_23e58 = arg0_00;
  ClearAndInitRecord_0202e7c0((int)arg0_00);
  LoadFile(arg1,(int)arg0->field_23e58);
  LoadAndValidateSaveRecord((struct Data_LoadAndValidateSaveRecord_arg0 *)arg0->field_23e58,0,0);
  iVar1 = 0;
  do {
    ReleaseImageBuffer((struct Data_ReleaseImageBuffer_arg0 *)(arg0->padding_1ce6c + iVar1 * 0x80 + 0xad4));
    iVar1 = iVar1 + 1;
  } while (iVar1 < 4);
  CopyCanvasLayerBuffer((struct Data_CopyCanvasLayerBuffer_arg0 *)(arg0->padding_1ce6c + 0xad4),
                (struct Data_CopyCanvasLayerBuffer_arg1 *)(arg0->padding_0 + 0x1ce40));
  WritePackedTileRegion((struct Data_WritePackedTileRegion_arg0 *)(arg0->padding_1ce6c + 0xad4),
                &arg0->field_23e58->field_100);
  return;
}

