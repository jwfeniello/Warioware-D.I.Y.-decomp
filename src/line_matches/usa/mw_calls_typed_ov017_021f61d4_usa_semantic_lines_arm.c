/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SaveGraphicsEditorRecord_021f61d4 ov017_021f61d4_usa_semantic_lines
#define WriteChecksummedSaveBlock target_0202c45c_a4
#define CommitSaveWithWorkerSync target_0202c25c_a1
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
struct Data_func_ov017_021f61d4_arg0 {
    u8 padding_0[9500];
    u32 field_251c;
    u32 field_2520;
    u8 padding_2524[108712];
    u8 field_1cdcc;
    u8 field_1cdcd;
};
extern s32 CommitSaveWithWorkerSync(s32);
extern u8 target_021a2c24[];
extern u8 target_021a2c94[];
extern u8 target_021a2d24[];
extern u8 target_021cad24[];
extern void WriteChecksummedSaveBlock(s32, s32, u32 *, u32);

void SaveGraphicsEditorRecord_021f61d4(struct Data_func_ov017_021f61d4_arg0 *arg0)

{
  if (arg0->field_1cdcc != '\0') {
    if ((*(s32 *)target_021a2c24) == 3) {
      if ((*(s32 *)target_021a2c94) == 2) {
        WriteChecksummedSaveBlock(((u32)target_021a2d24),3,(uint *)arg0->field_251c,0xe00);
      }
      else {
        WriteChecksummedSaveBlock(((u32)target_021a2d24),2,(uint *)arg0->field_251c,0xe00);
      }
    }
    else if ((*(s32 *)target_021a2c94) == 2) {
      WriteChecksummedSaveBlock(((u32)target_021a2d24),1,(uint *)arg0->field_251c,0xe00);
    }
    else {
      WriteChecksummedSaveBlock(((u32)target_021a2d24),0,(uint *)arg0->field_251c,0xe00);
    }
    arg0->field_1cdcc = '\0';
    (*(s8 *)(target_021cad24+0xb08)) = '\x01';
  }
  if (arg0->field_1cdcd != '\0') {
    if ((*(s32 *)target_021a2c24) == 3) {
      if ((*(s32 *)target_021a2c94) == 2) {
        WriteChecksummedSaveBlock(((u32)target_021a2d24),7,(uint *)arg0->field_2520,0xb000);
      }
      else {
        WriteChecksummedSaveBlock(((u32)target_021a2d24),6,(uint *)arg0->field_2520,0xb000);
      }
    }
    else if ((*(s32 *)target_021a2c94) == 2) {
      WriteChecksummedSaveBlock(((u32)target_021a2d24),5,(uint *)arg0->field_2520,0xb000);
    }
    else {
      WriteChecksummedSaveBlock(((u32)target_021a2d24),4,(uint *)arg0->field_2520,0xb000);
    }
    arg0->field_1cdcd = '\0';
    (*(s8 *)(target_021cad24+0xb08)) = '\x01';
  }
  if ((*(u8 *)(target_021cad24+0xb08)) == '\0') {
    return;
  }
  CommitSaveWithWorkerSync(((u32)target_021a2d24));
  return;
}

