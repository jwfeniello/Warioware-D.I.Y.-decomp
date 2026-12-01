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
extern "C" M2C_UNK ** target_02012908_a1(M2C_UNK **);
extern "C" s32 target_01ff9ca0_a1(s32);
extern "C" s32 target_0200274c_a1(s32);
extern "C" s32 target_02005b70_a1(s32);
extern "C" s32 target_0200c05c_a1(s32);
extern "C" s32 target_0200cd04_a1(s32);
extern "C" s32 target_02012898(...);
extern "C" s32 target_02012898_a1(s32);
extern "C" s32 target_0203237c(...);
extern "C" s32 target_0203237c_a1(s32);
extern "C" u32 * target_01ff81fc(...);
extern "C" u32 * target_01ff81fc_a1(u32 *);
extern "C" u32 * target_0200794c_a1(u32 *);
extern "C" u32 * target_02008c44_a1(u32 *);
extern "C" u32 * target_02012b0c_a1(u32 *);
extern "C" u32 * target_02046c20_a1(u32 *);
extern "C" u8 * target_02033344_a1(u8 *);
extern "C" u8 target_0220be54[];
extern "C" u8 target_0220c104[];
extern "C" u8 target_0220c164[];
extern "C" u8 target_0220c1d4[];
extern "C" void * target_0203553c_a2(void *, void *);
extern "C" void ** target_02045da8_a1(void **);
extern "C" void target_0200c390_a2(M2C_UNK *, s32);
extern "C" void target_020b6020_a4(void *, s32, s32, void *);

struct Object_021a2760 {
    void method_0200c390(s32);
};
extern "C" Object_021a2760 target_021a2760;
extern "C" void * ov019_021df03c_usa_global_method(void *arg0)

{
  *(undefined4 *)arg0 = ((u32)target_0220c104);
  *(undefined4 *)((int)((u8 *)arg0) + 0x5fedc) = ((u32)target_0220c1d4);
  *(undefined4 *)((int)((u8 *)arg0) + 0x38) = ((u32)target_0220c164);
  if (*(int *)((int)((u8 *)arg0) + 0x24c8) != 0) {
    target_0200274c_a1(*(int *)((int)((u8 *)arg0) + 0x24c8));
    *(undefined4 *)((int)((u8 *)arg0) + 0x24c8) = 0;
  }
  if (*(int *)((int)((u8 *)arg0) + 0x24cc) != 0) {
    target_0200274c_a1(*(int *)((int)((u8 *)arg0) + 0x24cc));
    *(undefined4 *)((int)((u8 *)arg0) + 0x24cc) = 0;
  }
  if (*(int *)((int)((u8 *)arg0) + 0x24d0) != 0) {
    target_0200274c_a1(*(int *)((int)((u8 *)arg0) + 0x24d0));
    *(undefined4 *)((int)((u8 *)arg0) + 0x24d0) = 0;
  }
  if (*(int *)((int)((u8 *)arg0) + 0x24d4) != 0) {
    target_0200274c_a1(*(int *)((int)((u8 *)arg0) + 0x24d4));
    *(undefined4 *)((int)((u8 *)arg0) + 0x24d4) = 0;
  }
  target_021a2760.method_0200c390((s32)(0x14));
  target_021a2760.method_0200c390((s32)(0x15));
  target_0200c05c_a1((int)((u8 *)arg0) + 0x5fe90);
  target_02033344_a1((uchar *)((int)((u8 *)arg0) + 0x5ed08));
  target_02033344_a1((uchar *)((int)((u8 *)arg0) + 0x5db80));
  target_01ff9ca0_a1((int)((u8 *)arg0) + 0x2b99c);
  target_02012b0c_a1((uint *)((int)((u8 *)arg0) + 0x2b8f8));
  target_02012b0c_a1((uint *)((int)((u8 *)arg0) + 0x2b878));
  target_02046c20_a1((uint *)((int)((u8 *)arg0) + 0x2b424));
  target_02012898_a1((int)((u8 *)arg0) + 0x2b2b4);
  target_02005b70_a1((int)((u8 *)arg0) + 0x2b298);
  target_0200cd04_a1((int)((u8 *)arg0) + 0x2b1fc);
  target_02045da8_a1((void **)((int)((u8 *)arg0) + 0x2ade8));
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x27468),0x28,0x170,target_02012898);
  target_02012908_a1((int **)((int)((u8 *)arg0) + 0x27390));
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x25e00),0xf,0x170,target_02012898);
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x24870),0xf,0x170,target_02012898);
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x232e0),0xf,0x170,target_02012898);
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x23000),2,0x170,target_02012898);
  target_02012908_a1((int **)((int)((u8 *)arg0) + 0x22f28));
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x22db8),1,0x170,target_02012898);
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x21828),0xf,0x170,target_02012898);
  target_02012908_a1((int **)((int)((u8 *)arg0) + 0x21750));
  target_02012908_a1((int **)((int)((u8 *)arg0) + 0x21678));
  target_02012908_a1((int **)((int)((u8 *)arg0) + 0x215a0));
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x212c0),2,0x170,target_02012898);
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x20a20),6,0x170,target_02012898);
  target_02012908_a1((int **)((int)((u8 *)arg0) + 0x20948));
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x1f978),0xb,0x170,target_02012898);
  target_0203237c_a1((int)((u8 *)arg0) + 0x1f860);
  target_02012908_a1((int **)((int)((u8 *)arg0) + 0x1f788));
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x1f618),1,0x170,target_02012898);
  target_02012908_a1((int **)((int)((u8 *)arg0) + 0x1f540));
  target_0203237c_a1((int)((u8 *)arg0) + 0x1f428);
  target_0203237c_a1((int)((u8 *)arg0) + 0x1f310);
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x1eec0),3,0x170,target_02012898);
  target_02012908_a1((int **)((int)((u8 *)arg0) + 0x1ede8));
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x1e6b8),5,0x170,target_02012898);
  target_02012908_a1((int **)((int)((u8 *)arg0) + 0x1e5e0));
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x1deb0),5,0x170,target_02012898);
  target_02012908_a1((int **)((int)((u8 *)arg0) + 0x1ddd8));
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x1d538),6,0x170,target_02012898);
  target_02012908_a1((int **)((int)((u8 *)arg0) + 0x1d460));
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x1cd30),5,0x170,target_02012898);
  target_02012908_a1((int **)((int)((u8 *)arg0) + 0x1cc58));
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x1c528),5,0x170,target_02012898);
  target_02012908_a1((int **)((int)((u8 *)arg0) + 0x1c450));
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x1b5f0),10,0x170,target_02012898);
  target_02012908_a1((int **)((int)((u8 *)arg0) + 0x1b518));
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x185a8),0x21,0x170,target_02012898);
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x18148),4,0x118,target_0203237c);
  target_02012908_a1((int **)((int)((u8 *)arg0) + 0x18070));
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x17940),5,0x170,target_02012898);
  target_02012908_a1((int **)((int)((u8 *)arg0) + 0x17868));
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x16898),0xb,0x170,target_02012898);
  target_02012908_a1((int **)((int)((u8 *)arg0) + 0x167c0));
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x15510),0xd,0x170,target_02012898);
  target_02012908_a1((int **)((int)((u8 *)arg0) + 0x15438));
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x148b8),8,0x170,target_02012898);
  target_02012908_a1((int **)((int)((u8 *)arg0) + 0x147e0));
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x12840),0x16,0x170,target_02012898);
  target_02012908_a1((int **)((int)((u8 *)arg0) + 0x12768));
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x11d58),7,0x170,target_02012898);
  target_02012908_a1((int **)((int)((u8 *)arg0) + 0x11c80));
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x11b10),1,0x170,target_02012898);
  target_02012908_a1((int **)((int)((u8 *)arg0) + 0x11a38));
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x118c8),1,0x170,target_02012898);
  target_02012908_a1((int **)((int)((u8 *)arg0) + 0x117f0));
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x110c0),5,0x170,target_02012898);
  target_02012908_a1((int **)((int)((u8 *)arg0) + 0x10fe8));
  target_0203237c_a1((int)((u8 *)arg0) + 0x10ed0);
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0xff00),0xb,0x170,target_02012898);
  target_02012908_a1((int **)((int)((u8 *)arg0) + 0xfe28));
  target_0203237c_a1((int)((u8 *)arg0) + 0xfd10);
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0xf8c0),3,0x170,target_02012898);
  target_02012908_a1((int **)((int)((u8 *)arg0) + 0xf7e8));
  target_0203237c_a1((int)((u8 *)arg0) + 0xf6d0);
  target_0203237c_a1((int)((u8 *)arg0) + 0xf5b8);
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0xf448),1,0x170,target_02012898);
  target_02012908_a1((int **)((int)((u8 *)arg0) + 0xf370));
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0xedb0),4,0x170,target_02012898);
  target_02012908_a1((int **)((int)((u8 *)arg0) + 0xecd8));
  target_02012908_a1((int **)((int)((u8 *)arg0) + 0xec00));
  target_0203237c_a1((int)((u8 *)arg0) + 0xeae8);
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0xd9a8),0xc,0x170,target_02012898);
  target_02012908_a1((int **)((int)((u8 *)arg0) + 0xd8d0));
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0xaad0),0x20,0x170,target_02012898);
  target_02012908_a1((int **)((int)((u8 *)arg0) + 0xa9f8));
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x9468),0xf,0x170,target_02012898);
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x7ed8),0xf,0x170,target_02012898);
  target_02012898_a1((int)((u8 *)arg0) + 0x7d68);
  target_02005b70_a1((int)((u8 *)arg0) + 0x7d60);
  target_0200cd04_a1((int)((u8 *)arg0) + 0x7cc4);
  target_02012908_a1((int **)((int)((u8 *)arg0) + 0x7bc8));
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x78e8),2,0x170,target_02012898);
  target_02012908_a1((int **)((int)((u8 *)arg0) + 0x7810));
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x6f70),6,0x170,target_02012898);
  target_02012908_a1((int **)((int)((u8 *)arg0) + 0x6e98));
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x6488),7,0x170,target_02012898);
  target_02012908_a1((int **)((int)((u8 *)arg0) + 0x63b0));
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x56c0),9,0x170,target_02012898);
  target_02012908_a1((int **)((int)((u8 *)arg0) + 0x55e8));
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x2ac8),0x1e,0x170,target_02012898);
  target_02012908_a1((int **)((int)((u8 *)arg0) + 0x29f0));
  target_02005b70_a1((int)((u8 *)arg0) + 0x29e8);
  target_02005b70_a1((int)((u8 *)arg0) + 0x29e0);
  target_02005b70_a1((int)((u8 *)arg0) + 0x29d8);
  target_02008c44_a1((uint *)((int)((u8 *)arg0) + 0x29c4));
  target_02008c44_a1((uint *)((int)((u8 *)arg0) + 0x29b0));
  target_02008c44_a1((uint *)((int)((u8 *)arg0) + 0x299c));
  target_02008c44_a1((uint *)((int)((u8 *)arg0) + 0x2988));
  target_02008c44_a1((uint *)((int)((u8 *)arg0) + 0x2974));
  target_02008c44_a1((uint *)((int)((u8 *)arg0) + 0x2960));
  target_02008c44_a1((uint *)((int)((u8 *)arg0) + 0x294c));
  target_02008c44_a1((uint *)((int)((u8 *)arg0) + 0x2938));
  target_02008c44_a1((uint *)((int)((u8 *)arg0) + 0x2924));
  target_02008c44_a1((uint *)((int)((u8 *)arg0) + 0x2910));
  target_02008c44_a1((uint *)((int)((u8 *)arg0) + 0x28fc));
  target_02008c44_a1((uint *)((int)((u8 *)arg0) + 0x28e8));
  target_01ff81fc_a1((uint *)((int)((u8 *)arg0) + 0x28c0));
  target_01ff81fc_a1((uint *)((int)((u8 *)arg0) + 0x2898));
  target_01ff81fc_a1((uint *)((int)((u8 *)arg0) + 0x2870));
  target_01ff81fc_a1((uint *)((int)((u8 *)arg0) + 0x2848));
  target_020b6020_a4((void *)((int)((u8 *)arg0) + 0x25f0),0xf,0x28,target_01ff81fc);
  target_01ff81fc_a1((uint *)((int)((u8 *)arg0) + 0x25c8));
  target_01ff81fc_a1((uint *)((int)((u8 *)arg0) + 0x25a0));
  target_01ff81fc_a1((uint *)((int)((u8 *)arg0) + 0x2578));
  target_01ff81fc_a1((uint *)((int)((u8 *)arg0) + 0x2550));
  target_01ff81fc_a1((uint *)((int)((u8 *)arg0) + 0x2528));
  target_01ff81fc_a1((uint *)((int)((u8 *)arg0) + 0x2500));
  target_0200794c_a1((uint *)((int)((u8 *)arg0) + 0x24f4));
  target_0200794c_a1((uint *)((int)((u8 *)arg0) + 0x24e8));
  target_0203553c_a2(arg0,(void *)((u32)target_0220be54));
  return arg0;
}

