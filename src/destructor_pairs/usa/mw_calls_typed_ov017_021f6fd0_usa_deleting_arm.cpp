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
extern "C" s32 ** target_0203aa6c_a1(s32 **);
extern "C" s32 target_0200274c_a1(s32);
extern "C" s32 target_02005b70_a1(s32);
extern "C" s32 target_0200cd04_a1(s32);
extern "C" s32 target_02012898(...);
extern "C" s32 target_02012898_a1(s32);
extern "C" u32 * target_01ff81fc(...);
extern "C" u32 * target_01ff81fc_a1(u32 *);
extern "C" u32 * target_02008c44_a1(u32 *);
extern "C" u32 * target_02046c20_a1(u32 *);
extern "C" u8 target_02205888[];
extern "C" u8 target_022059f8[];
extern "C" u8 target_02205a58[];
extern "C" u8 target_02205ac8[];
extern "C" void * target_0203553c_a2(void *, void *);
extern "C" void ** target_02045da8_a1(void **);
extern "C" void target_0200c390_a2(M2C_UNK *, s32);
extern "C" void target_020b6020_a4(void *, s32, s32, void *);

struct Object_021a2760 {
    void method_0200c390(s32);
};
extern "C" Object_021a2760 target_021a2760;
extern "C" void target_02002878(void *);
extern "C" void * ov017_021f6fd0_usa_deleting(void *arg0)

{
  *(undefined4 *)arg0 = ((u32)target_022059f8);
  *(undefined4 *)((int)((u8 *)arg0) + 0x1b230) = ((u32)target_02205ac8);
  *(undefined4 *)((int)((u8 *)arg0) + 0x38) = ((u32)target_02205a58);
  if (*(int *)((int)((u8 *)arg0) + 0x24c8) != 0) {
    target_0200274c_a1(*(int *)((int)((u8 *)arg0) + 0x24c8));
    *(undefined4 *)((int)((u8 *)arg0) + 0x24c8) = 0;
  }
  if (*(int *)((int)((u8 *)arg0) + 0x24cc) != 0) {
    target_0200274c_a1(*(int *)((int)((u8 *)arg0) + 0x24cc));
    *(undefined4 *)((int)((u8 *)arg0) + 0x24cc) = 0;
  }
  target_021a2760.method_0200c390((s32)(0x10));
  target_021a2760.method_0200c390((s32)(0x11));
  target_021a2760.method_0200c390((s32)(0xe));
  target_021a2760.method_0200c390((s32)(0xf));
  target_0203aa6c_a1((int **)((int)((u8 *)arg0) + 0xfbd8));
  target_02046c20_a1((uint *)((int)((u8 *)arg0) + 0xf8b4));
  target_02005b70_a1((int)((u8 *)arg0) + 0xf898);
  target_0200cd04_a1((int)((u8 *)arg0) + 0xf7fc);
  target_02045da8_a1((void **)((int)((u8 *)arg0) + 0xf3e8));
  target_02012898_a1((int)((u8 *)arg0) + 0xf278);
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0xf108),1,0x170,target_02012898);
  target_02012908_a1((int **)((int)((u8 *)arg0) + 0xf030));
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0xd930),0x10,0x170,target_02012898);
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0xd370),4,0x170,target_02012898);
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0xcdb0),4,0x170,target_02012898);
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0xc7f0),4,0x170,target_02012898);
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0xc490),4,0xd8,target_02012908);
  target_02012908_a1((int **)((int)((u8 *)arg0) + 0xc3b8));
  target_02012898_a1((int)((u8 *)arg0) + 0xc248);
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0xbc88),4,0x170,target_02012898);
  target_02012898_a1((int)((u8 *)arg0) + 0xbb18);
  target_02012898_a1((int)((u8 *)arg0) + 0xb9a8);
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0xb3e8),4,0x170,target_02012898);
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0xb088),4,0xd8,target_02012908);
  target_02012908_a1((int **)((int)((u8 *)arg0) + 0xafb0));
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0xa9f0),4,0x170,target_02012898);
  target_02012908_a1((int **)((int)((u8 *)arg0) + 0xa918));
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0xa358),4,0x170,target_02012898);
  target_02012908_a1((int **)((int)((u8 *)arg0) + 0xa280));
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x9fa0),2,0x170,target_02012898);
  target_02012908_a1((int **)((int)((u8 *)arg0) + 0x9ec8));
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x9be8),2,0x170,target_02012898);
  target_02012908_a1((int **)((int)((u8 *)arg0) + 0x9b10));
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x99a0),1,0x170,target_02012898);
  target_02012908_a1((int **)((int)((u8 *)arg0) + 0x98c8));
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x9028),6,0x170,target_02012898);
  target_02012908_a1((int **)((int)((u8 *)arg0) + 0x8f50));
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x8b00),3,0x170,target_02012898);
  target_02012908_a1((int **)((int)((u8 *)arg0) + 0x8a28));
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x8018),7,0x170,target_02012898);
  target_02012908_a1((int **)((int)((u8 *)arg0) + 0x7f40));
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x6840),0x10,0x170,target_02012898);
  target_02012908_a1((int **)((int)((u8 *)arg0) + 0x6768));
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x3688),0x22,0x170,target_02012898);
  target_02012908_a1((int **)((int)((u8 *)arg0) + 0x35b0));
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x2750),10,0x170,target_02012898);
  target_02012908_a1((int **)((int)((u8 *)arg0) + 0x2678));
  target_02005b70_a1((int)((u8 *)arg0) + 0x2670);
  target_02005b70_a1((int)((u8 *)arg0) + 0x2668);
  target_02008c44_a1((uint *)((int)((u8 *)arg0) + 0x2654));
  target_02008c44_a1((uint *)((int)((u8 *)arg0) + 0x2640));
  target_02008c44_a1((uint *)((int)((u8 *)arg0) + 0x262c));
  target_02008c44_a1((uint *)((int)((u8 *)arg0) + 0x2618));
  target_02008c44_a1((uint *)((int)((u8 *)arg0) + 0x2604));
  target_02008c44_a1((uint *)((int)((u8 *)arg0) + 0x25f0));
  target_01ff81fc_a1((uint *)((int)((u8 *)arg0) + 0x25c8));
  target_01ff81fc_a1((uint *)((int)((u8 *)arg0) + 0x25a0));
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x2500),4,0x28,target_01ff81fc);
  target_01ff81fc_a1((uint *)((int)((u8 *)arg0) + 0x24d8));
  target_0203553c_a2(arg0,(void *)((u32)target_02205888));
  target_02002878((void *)arg0);
    return arg0;
}
