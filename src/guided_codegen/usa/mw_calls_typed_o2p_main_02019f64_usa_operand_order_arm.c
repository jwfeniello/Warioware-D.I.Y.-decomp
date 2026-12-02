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
#define CONCAT12(a,b) (((u32)(u8)(a)<<16)|(u16)(b))
#define CONCAT13(a,b) (((u32)(u8)(a)<<24)|((u32)(b)&0xffffff))
#define CONCAT14(a,b) (((u64)(u8)(a)<<32)|(u32)(b))
#define SUB42(a,n) ((u16)((u32)(a)>>(8*(n))))
extern s32 target_020011ec();
extern s32 target_0200b738();
extern s32 target_02017914();
extern s32 target_02018a0c();
extern s32 target_02018ba0();
extern s32 target_02018be8();
extern s32 target_02019878();
extern s32 target_0201aa14();
extern s32 target_0201bebc();
extern s32 target_0201c684();
extern s32 target_0201d4bc();
extern s32 target_0201d4f8();
extern s32 target_0201e23c();
extern s32 target_02093934();
extern s32 target_02094b6c();
extern s32 target_02094b80();
extern s32 target_0209b2dc();
extern s32 target_0209f914();
extern s32 target_020a7c48();
extern s32 target_020b3d50();
extern u16 target_02019234();
extern u16 target_0201a64c();
extern u16 target_0201d3ec();
extern u16 target_0201d454();
extern u32 target_02018578();
extern u32 target_020189dc();
extern u32 target_02018d64();
extern u32 target_02018dc0();
extern u32 target_0201966c();
extern u32 target_0201996c();
extern u32 target_0201c350();
extern u32 target_0208f6f8();
extern u8 * target_02018080();
extern u8 target_020180a4();
extern u8 target_020b757c[];
extern u8 target_020ba9c0[];
extern u8 target_020c090c[];
extern u8 target_020c090e[];
extern u8 target_020c0910[];
extern u8 target_020c0912[];
extern u8 target_020c0914[];
extern u8 target_020c091c[];
extern u8 target_020c0924[];
extern u8 target_020c0928[];
extern u8 target_020c09b8[];
extern u8 target_020c94f4[];
extern u8 target_021a2b34[];
extern void * target_020196a0();
extern void * target_020196e4();
extern void * target_02019710();
extern void * target_0201c9d4();
extern void target_02002730();
extern void target_0200b7d4();
extern void target_02017330();
extern void target_02017370();
extern void target_020175e4();
extern void target_02017828();
extern void target_02017858();
extern void target_02017a84();
extern void target_02017b60();
extern void target_02017ba8();
extern void target_02017e8c();
extern void target_02017ef0();
extern void target_0201856c();
extern void target_020186dc();
extern void target_02018774();
extern void target_020187e4();
extern void target_02018934();
extern void target_02018b30();
extern void target_02018c00();
extern void target_02019b7c();
extern void target_02019bd4();
extern void target_02019f64();
extern void target_0201a040();
extern void target_0201a67c();
extern void target_0201a6dc();
extern void target_0201a73c();
extern void target_0201a85c();
extern void target_0201a870();
extern void target_0201a950();
extern void target_0201a9a0();
extern void target_0201a9c4();
extern void target_0201a9e8();
extern void target_0201abac();
extern void target_0201ac1c();
extern void target_0201ac50();
extern void target_0201acb0();
extern void target_0201ace4();
extern void target_0201ae58();
extern void target_0201aef4();
extern void target_0201af2c();
extern void target_0201b098();
extern void target_0201b32c();
extern void target_0201b520();
extern void target_0201b56c();
extern void target_0201ba70();
extern void target_0201bac4();
extern void target_0201bb20();
extern void target_0201bbc4();
extern void target_0201c168();
extern void target_0201c3c8();
extern void target_0201c3f8();
extern void target_0201c4c0();
extern void target_0201c6ac();
extern void target_0201cce4();
extern void target_0201cd90();
extern void target_0201cfc8();
extern void target_0201d3a0();
extern void target_0201e2ac();
extern void target_0201fdf4();
extern void target_0208f6d8();
extern void target_02093e28();
extern void target_0209561c();
extern void target_020956d8();
extern void target_020a63b4();
extern void target_020a6680();
extern void target_020a8c44();
extern void target_020b5f70();

void main_02019f64_usa_operand_order(undefined *arg0)

{
  target_0201a040(arg0);
  target_02019bd4(arg0);
  target_02019b7c(arg0,arg0 + 0x8f4);
  target_02019b7c(arg0,arg0 + 0x944);
  u32 *global = (*(u32 * *)target_021a2b34);
  if (*(int *)(arg0 + 0x1620) != 0) {
    target_0201e2ac(global,*(int *)(arg0 + 0x1620));
    *(undefined4 *)(arg0 + 0x1620) = 0;
  }
  *(undefined4 *)(arg0 + 0x1624) = 0;
  *(undefined4 *)(arg0 + 0x1628) = 0;
  target_0201ac50(arg0);
  target_0201a950(arg0);
  return;
}
