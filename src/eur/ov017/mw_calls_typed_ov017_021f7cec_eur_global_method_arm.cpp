/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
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
typedef unsigned char undefined;
typedef unsigned char undefined1;
typedef unsigned short undefined2;
typedef unsigned int undefined4;
typedef unsigned long long undefined8;
typedef unsigned long long ulonglong;
typedef long long longlong;
typedef int code(...);
#define CARRY4(a,b) ((u32)(a) > ~(u32)(b))
#define SBORROW4(a,b) (((((u32)(a)^(u32)(b))&((u32)(a)- (u32)(b)^(u32)(a)))>>31)!=0)
#define SCARRY4(a,b) (((((u32)(a)^(u32)(b))^0xffffffffu)&((u32)(a)+(u32)(b)^(u32)(a)))>>31)
#define CONCAT11(a,b) (((u16)(u8)(a)<<8)|(u8)(b))
#define CONCAT22(a,b) (((u32)(u16)(a)<<16)|(u16)(b))
#define CONCAT44(a,b) (((u64)(u32)(a)<<32)|(u32)(b))
#define CONCAT12(a,b) (((u32)(u8)(a)<<16)|(u16)(b))
#define CONCAT13(a,b) (((u32)(u8)(a)<<24)|((u32)(b)&0xffffff))
#define CONCAT14(a,b) (((u64)(u8)(a)<<32)|(u32)(b))
#define SUB42(a,n) ((u16)((u32)(a)>>(8*(n))))
extern "C" M2C_UNK ** target_020129e4(...);
extern "C" M2C_UNK ** target_0203b620(...);
extern "C" M2C_UNK ** target_020469cc(...);
extern "C" M2C_UNK ** target_02047844(...);
extern "C" s32 target_02005c10(...);
extern "C" s32 target_0200cde0(...);
extern "C" s32 target_02012974(...);
extern "C" u8 target_022065a8[];
extern "C" u8 target_02206718[];
extern "C" u8 target_02206778[];
extern "C" u8 target_022067e8[];
extern "C" void * target_01ff81fc(...);
extern "C" void * target_02008ce4(...);
extern "C" void * target_0203606c(...);
extern "C" void target_020027ec(...);
extern "C" void target_02002918(...);
extern "C" void target_0200c430(...);
extern "C" void target_020b6c44(...);

struct Object_021a3460 {
    void method_0200c430(s32);
};
extern "C" Object_021a3460 target_021a3460;
extern "C" undefined4 * ov017_021f7cec_eur_global_method(undefined4 *param_1)

{
  *param_1 = ((u32)target_02206718);
  param_1[0x6c8c] = ((u32)target_022067e8);
  param_1[0xe] = ((u32)target_02206778);
  if (param_1[0x932] != 0) {
    target_020027ec();
    param_1[0x932] = 0;
  }
  if (param_1[0x933] != 0) {
    target_020027ec();
    param_1[0x933] = 0;
  }
  target_021a3460.method_0200c430((s32)(0x10));
  target_021a3460.method_0200c430((s32)(0x11));
  target_021a3460.method_0200c430((s32)(0xe));
  target_021a3460.method_0200c430((s32)(0xf));
  target_0203b620((undefined *)(param_1 + 0x3ef6));
  target_02047844((undefined *)(param_1 + 0x3e2d));
  target_02005c10((undefined *)(param_1 + 0x3e26));
  target_0200cde0((undefined *)(param_1 + 0x3dff));
  target_020469cc((undefined *)(param_1 + 0x3cfa));
  target_02012974((undefined *)(param_1 + 0x3c9e));
  target_020b6c44((undefined *)(param_1 + 0x3c42),1,0x170,target_02012974);
  target_020129e4((undefined *)(param_1 + 0x3c0c));
  target_020b6c44((undefined *)(param_1 + 0x364c),0x10,0x170,target_02012974);
  target_020b6c44((undefined *)(param_1 + 0x34dc),4,0x170,target_02012974);
  target_020b6c44((undefined *)(param_1 + 0x336c),4,0x170,target_02012974);
  target_020b6c44((undefined *)(param_1 + 0x31fc),4,0x170,target_02012974);
  target_020b6c44((undefined *)(param_1 + 0x3124),4,0xd8,target_020129e4);
  target_020129e4((undefined *)(param_1 + 0x30ee));
  target_02012974((undefined *)(param_1 + 0x3092));
  target_020b6c44((undefined *)(param_1 + 0x2f22),4,0x170,target_02012974);
  target_02012974((undefined *)(param_1 + 0x2ec6));
  target_02012974((undefined *)(param_1 + 0x2e6a));
  target_020b6c44((undefined *)(param_1 + 0x2cfa),4,0x170,target_02012974);
  target_020b6c44((undefined *)(param_1 + 0x2c22),4,0xd8,target_020129e4);
  target_020129e4((undefined *)(param_1 + 0x2bec));
  target_020b6c44((undefined *)(param_1 + 0x2a7c),4,0x170,target_02012974);
  target_020129e4((undefined *)(param_1 + 0x2a46));
  target_020b6c44((undefined *)(param_1 + 0x28d6),4,0x170,target_02012974);
  target_020129e4((undefined *)(param_1 + 0x28a0));
  target_020b6c44((undefined *)(param_1 + 0x27e8),2,0x170,target_02012974);
  target_020129e4((undefined *)(param_1 + 0x27b2));
  target_020b6c44((undefined *)(param_1 + 0x26fa),2,0x170,target_02012974);
  target_020129e4((undefined *)(param_1 + 0x26c4));
  target_020b6c44((undefined *)(param_1 + 0x2668),1,0x170,target_02012974);
  target_020129e4((undefined *)(param_1 + 0x2632));
  target_020b6c44((undefined *)(param_1 + 0x240a),6,0x170,target_02012974);
  target_020129e4((undefined *)(param_1 + 0x23d4));
  target_020b6c44((undefined *)(param_1 + 0x22c0),3,0x170,target_02012974);
  target_020129e4((undefined *)(param_1 + 0x228a));
  target_020b6c44((undefined *)(param_1 + 0x2006),7,0x170,target_02012974);
  target_020129e4((undefined *)(param_1 + 0x1fd0));
  target_020b6c44((undefined *)(param_1 + 0x1a10),0x10,0x170,target_02012974);
  target_020129e4((undefined *)(param_1 + 0x19da));
  target_020b6c44((undefined *)(param_1 + 0xda2),0x22,0x170,target_02012974);
  target_020129e4((undefined *)(param_1 + 0xd6c));
  target_020b6c44((undefined *)(param_1 + 0x9d4),10,0x170,target_02012974);
  target_020129e4((undefined *)(param_1 + 0x99e));
  target_02005c10((undefined *)(param_1 + 0x99c));
  target_02005c10((undefined *)(param_1 + 0x99a));
  target_02008ce4((undefined *)(param_1 + 0x995));
  target_02008ce4((undefined *)(param_1 + 0x990));
  target_02008ce4((undefined *)(param_1 + 0x98b));
  target_02008ce4((undefined *)(param_1 + 0x986));
  target_02008ce4((undefined *)(param_1 + 0x981));
  target_02008ce4((undefined *)(param_1 + 0x97c));
  target_01ff81fc((undefined *)(param_1 + 0x972));
  target_01ff81fc((undefined *)(param_1 + 0x968));
  target_020b6c44((undefined *)(param_1 + 0x940),4,0x28,target_01ff81fc);
  target_01ff81fc((undefined *)(param_1 + 0x936));
  target_0203606c((undefined *)param_1,(undefined *)((u32)target_022065a8));
  target_02002918((undefined *)param_1);
  return param_1;
}

