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
typedef signed char schar;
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
extern "C" M2C_UNK ** target_02012908(...);
extern "C" M2C_UNK ** target_02012908_a1(M2C_UNK **);
extern "C" s32 target_0200274c_a1(s32);
extern "C" s32 target_02005b70_a1(s32);
extern "C" s32 target_0200cd04_a1(s32);
extern "C" s32 target_02012898(...);
extern "C" s32 target_02012898_a1(s32);
extern "C" s32 target_020129c0(...);
extern "C" u32 * target_01ff81fc(...);
extern "C" u32 * target_01ff81fc_a1(u32 *);
extern "C" u32 * target_02008c44_a1(u32 *);
extern "C" u32 * target_02012a18_a1(u32 *);
extern "C" u32 * target_02012b0c(...);
extern "C" u32 * target_02012b0c_a1(u32 *);
extern "C" u32 * target_02046c20_a1(u32 *);
extern "C" u8 target_021a2c94[];
extern "C" u8 target_02202c28[];
extern "C" u8 target_02203358[];
extern "C" u8 target_022033b8[];
extern "C" u8 target_02203428[];
extern "C" void * target_0203553c_a2(void *, void *);
extern "C" void ** target_02045da8_a1(void **);
extern "C" void target_0200c390_a2(M2C_UNK *, s32);
extern "C" void target_020b6020_a4(void *, s32, s32, void *);
extern "C" void target_021f61d4_a1(void *);

struct Object_021a2760 {
    void method_0200c390(s32);
};
extern "C" Object_021a2760 target_021a2760;
extern "C" void target_02002878(void *);
extern "C" void * ov017_021df994_usa_deleting(void *arg0)

{
  int arg0_00;
  int iVar1;
  
  *(undefined4 *)arg0 = ((u32)target_02203358);
  *(undefined4 *)((int)((u8 *)arg0) + 0x23e5c) = ((u32)target_02203428);
  *(undefined4 *)((int)((u8 *)arg0) + 0x38) = ((u32)target_022033b8);
  target_021f61d4_a1(arg0);
  if (*(int *)((int)((u8 *)arg0) + 0x24c8) != 0) {
    target_0200274c_a1(*(int *)((int)((u8 *)arg0) + 0x24c8));
    *(undefined4 *)((int)((u8 *)arg0) + 0x24c8) = 0;
  }
  if (*(int *)((int)((u8 *)arg0) + 0x24cc) != 0) {
    target_0200274c_a1(*(int *)((int)((u8 *)arg0) + 0x24cc));
    *(undefined4 *)((int)((u8 *)arg0) + 0x24cc) = 0;
  }
  if (*(int *)((int)((u8 *)arg0) + 0x24d8) != 0) {
    target_0200274c_a1(*(int *)((int)((u8 *)arg0) + 0x24d8));
    *(undefined4 *)((int)((u8 *)arg0) + 0x24d8) = 0;
  }
  if (*(int *)((int)((u8 *)arg0) + 0x24dc) != 0) {
    target_0200274c_a1(*(int *)((int)((u8 *)arg0) + 0x24dc));
    *(undefined4 *)((int)((u8 *)arg0) + 0x24dc) = 0;
  }
  if (*(int *)((int)((u8 *)arg0) + 0x24e8) != 0) {
    target_0200274c_a1(*(int *)((int)((u8 *)arg0) + 0x24e8));
    *(undefined4 *)((int)((u8 *)arg0) + 0x24e8) = 0;
  }
  if (*(int *)((int)((u8 *)arg0) + 0x24ec) != 0) {
    target_0200274c_a1(*(int *)((int)((u8 *)arg0) + 0x24ec));
    *(undefined4 *)((int)((u8 *)arg0) + 0x24ec) = 0;
  }
  iVar1 = 0;
  do {
    arg0_00 = *(int *)((int)((u8 *)arg0) + iVar1 * 4 + 0x24f8);
    if (arg0_00 != 0) {
      target_0200274c_a1(arg0_00);
      *(undefined4 *)((int)((u8 *)arg0) + iVar1 * 4 + 0x24f8) = 0;
    }
    iVar1 = iVar1 + 1;
  } while (iVar1 < 3);
  if (*(int *)((int)((u8 *)arg0) + 0x23e58) != 0) {
    target_0200274c_a1(*(int *)((int)((u8 *)arg0) + 0x23e58));
    *(undefined4 *)((int)((u8 *)arg0) + 0x23e58) = 0;
  }
  if (*(int *)((int)((u8 *)arg0) + 0x251c) != 0) {
    target_0200274c_a1(*(int *)((int)((u8 *)arg0) + 0x251c));
    *(undefined4 *)((int)((u8 *)arg0) + 0x251c) = 0;
  }
  if (*(int *)((int)((u8 *)arg0) + 0x2520) != 0) {
    target_0200274c_a1(*(int *)((int)((u8 *)arg0) + 0x2520));
    *(undefined4 *)((int)((u8 *)arg0) + 0x2520) = 0;
  }
  target_021a2760.method_0200c390((s32)(0xe));
  target_021a2760.method_0200c390((s32)(0xf));
  if ((*(s32 *)target_021a2c94) - 3U <= 2) {
    target_021a2760.method_0200c390((s32)(0x34));
    target_021a2760.method_0200c390((s32)(0x35));
  }
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x1db40),4,0x80,target_02012b0c);
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x1d940),4,0x80,target_02012b0c);
  target_02012b0c_a1((uint *)((int)((u8 *)arg0) + 0x1d8c0));
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x1d6c0),4,0x80,target_02012b0c);
  target_02012b0c_a1((uint *)((int)((u8 *)arg0) + 0x1d640));
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x1d440),4,0x80,target_02012b0c);
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x1d240),4,0x80,target_02012b0c);
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x1ce40),8,0x80,target_02012b0c);
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x1cab0),2,0x170,target_02012898);
  target_02012898_a1((int)((u8 *)arg0) + 0x1c940);
  target_02012898_a1((int)((u8 *)arg0) + 0x1c7d0);
  target_02012898_a1((int)((u8 *)arg0) + 0x1c660);
  target_02012898_a1((int)((u8 *)arg0) + 0x1c4f0);
  target_02012898_a1((int)((u8 *)arg0) + 0x1c380);
  target_02046c20_a1((uint *)((int)((u8 *)arg0) + 0x1c074));
  target_02012898_a1((int)((u8 *)arg0) + 0x1bf04);
  target_02005b70_a1((int)((u8 *)arg0) + 0x1bee8);
  target_0200cd04_a1((int)((u8 *)arg0) + 0x1be4c);
  target_02045da8_a1((void **)((int)((u8 *)arg0) + 0x1ba38));
  target_02005b70_a1((int)((u8 *)arg0) + 0x1ba30);
  target_0200cd04_a1((int)((u8 *)arg0) + 0x1b994);
  target_02012898_a1((int)((u8 *)arg0) + 0x1b800);
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x1b240),4,0x170,target_02012898);
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x1ac80),4,0x170,target_02012898);
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x1a6c0),4,0x170,target_02012898);
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x1a100),4,0x170,target_02012898);
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x19da0),4,0xd8,target_02012908);
  target_02012908_a1((int **)((int)((u8 *)arg0) + 0x19cc8));
  target_02012898_a1((int)((u8 *)arg0) + 0x19b58);
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x19598),4,0x170,target_02012898);
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x18fd8),4,0x170,target_02012898);
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x18a18),4,0x170,target_02012898);
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x18458),4,0x170,target_02012898);
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x180f8),4,0xd8,target_02012908);
  target_02012908_a1((int **)((int)((u8 *)arg0) + 0x18020));
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x14af0),0x25,0x170,target_02012898);
  target_02012908_a1((int **)((int)((u8 *)arg0) + 0x14a18));
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x14008),7,0x170,target_02012898);
  target_02012908_a1((int **)((int)((u8 *)arg0) + 0x13f30));
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x13240),9,0x170,target_02012898);
  target_02012908_a1((int **)((int)((u8 *)arg0) + 0x13168));
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x11bd8),0xf,0x170,target_02012898);
  target_02012908_a1((int **)((int)((u8 *)arg0) + 0x11b00));
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x116b0),3,0x170,target_02012898);
  target_02012908_a1((int **)((int)((u8 *)arg0) + 0x115d8));
  target_02012898_a1((int)((u8 *)arg0) + 0x11468);
  target_02012898_a1((int)((u8 *)arg0) + 0x112f8);
  target_02012898_a1((int)((u8 *)arg0) + 0x11188);
  target_02012898_a1((int)((u8 *)arg0) + 0x11018);
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x10a58),4,0x170,target_02012898);
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x10498),4,0x170,target_02012898);
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0xfed8),4,0x170,target_02012898);
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0xf918),4,0x170,target_02012898);
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0xf358),4,0x170,target_02012898);
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0xeff8),4,0xd8,target_02012908);
  target_02012908_a1((int **)((int)((u8 *)arg0) + 0xef20));
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0xe680),6,0x170,target_02012898);
  target_02012908_a1((int **)((int)((u8 *)arg0) + 0xe5a8));
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0xd8b8),9,0x170,target_02012898);
  target_02012908_a1((int **)((int)((u8 *)arg0) + 0xd7e0));
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0xbe00),0x12,0x170,target_02012898);
  target_02012908_a1((int **)((int)((u8 *)arg0) + 0xbd28));
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x8f28),0x20,0x170,target_02012898);
  target_02012908_a1((int **)((int)((u8 *)arg0) + 0x8e50));
  target_02012898_a1((int)((u8 *)arg0) + 0x8ce0);
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x7ce4),0xb,0x174,target_020129c0);
  target_02012a18_a1((uint *)((int)((u8 *)arg0) + 0x7bfc));
  target_02012898_a1((int)((u8 *)arg0) + 0x7a8c);
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x6634),0xe,0x174,target_020129c0);
  target_02012a18_a1((uint *)((int)((u8 *)arg0) + 0x654c));
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x5e08),5,0x174,target_020129c0);
  target_02012a18_a1((uint *)((int)((u8 *)arg0) + 0x5d20));
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x5a38),2,0x174,target_020129c0);
  target_02012a18_a1((uint *)((int)((u8 *)arg0) + 0x5950));
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x520c),5,0x174,target_020129c0);
  target_02012a18_a1((uint *)((int)((u8 *)arg0) + 0x5124));
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x49e0),5,0x174,target_020129c0);
  target_02012a18_a1((uint *)((int)((u8 *)arg0) + 0x48f8));
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x3be4),9,0x174,target_020129c0);
  target_02012a18_a1((uint *)((int)((u8 *)arg0) + 0x3afc));
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x2c74),10,0x174,target_020129c0);
  target_02012a18_a1((uint *)((int)((u8 *)arg0) + 0x2b8c));
  target_02005b70_a1((int)((u8 *)arg0) + 0x2b84);
  target_02005b70_a1((int)((u8 *)arg0) + 0x2b7c);
  target_02005b70_a1((int)((u8 *)arg0) + 0x2b74);
  target_02005b70_a1((int)((u8 *)arg0) + 0x2b6c);
  target_02005b70_a1((int)((u8 *)arg0) + 0x2b64);
  target_02008c44_a1((uint *)((int)((u8 *)arg0) + 0x2b50));
  target_02008c44_a1((uint *)((int)((u8 *)arg0) + 0x2b3c));
  target_02008c44_a1((uint *)((int)((u8 *)arg0) + 0x2b28));
  target_02008c44_a1((uint *)((int)((u8 *)arg0) + 0x2b14));
  target_02008c44_a1((uint *)((int)((u8 *)arg0) + 0x2b00));
  target_02008c44_a1((uint *)((int)((u8 *)arg0) + 0x2aec));
  target_02008c44_a1((uint *)((int)((u8 *)arg0) + 0x2ad8));
  target_02008c44_a1((uint *)((int)((u8 *)arg0) + 0x2ac4));
  target_02008c44_a1((uint *)((int)((u8 *)arg0) + 0x2ab0));
  target_02008c44_a1((uint *)((int)((u8 *)arg0) + 0x2a9c));
  target_02008c44_a1((uint *)((int)((u8 *)arg0) + 0x2a88));
  target_02008c44_a1((uint *)((int)((u8 *)arg0) + 0x2a74));
  target_02008c44_a1((uint *)((int)((u8 *)arg0) + 0x2a60));
  target_02008c44_a1((uint *)((int)((u8 *)arg0) + 0x2a4c));
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x2894),0xb,0x28,target_01ff81fc);
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x2664),0xe,0x28,target_01ff81fc);
  target_01ff81fc_a1((uint *)((int)((u8 *)arg0) + 0x263c));
  target_01ff81fc_a1((uint *)((int)((u8 *)arg0) + 0x2614));
  target_01ff81fc_a1((uint *)((int)((u8 *)arg0) + 0x25ec));
  target_01ff81fc_a1((uint *)((int)((u8 *)arg0) + 0x25c4));
  target_01ff81fc_a1((uint *)((int)((u8 *)arg0) + 0x259c));
  target_01ff81fc_a1((uint *)((int)((u8 *)arg0) + 0x2574));
  target_01ff81fc_a1((uint *)((int)((u8 *)arg0) + 0x254c));
  target_01ff81fc_a1((uint *)((int)((u8 *)arg0) + 0x2524));
  target_0203553c_a2(arg0,(void *)((u32)target_02202c28));
  target_02002878((void *)arg0);
    return arg0;
}
