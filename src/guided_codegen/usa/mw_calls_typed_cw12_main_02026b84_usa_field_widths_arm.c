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
extern s32 target_020076b4();
extern s32 target_02017914();
extern s32 target_02018be8();
extern s32 target_0201aa14();
extern s32 target_020249b4();
extern s32 target_02030964();
extern s32 target_0208dce0();
extern s32 target_0208dea0();
extern s32 target_02092c0c();
extern s32 target_02094b6c();
extern s32 target_02094b80();
extern s32 target_02098d78();
extern s32 target_02098dc0();
extern s32 target_0209bb10();
extern s32 target_0209bc84();
extern s32 target_0209c234();
extern s32 target_020a1f60();
extern s32 target_020a2450();
extern s32 target_020b3d50();
extern s32 target_02244e78();
extern u32 target_020a1ee0();
extern u8 target_02030fec();
extern u8 target_020ca010[];
extern u8 target_0219f920[];
extern u8 target_021a2b34[];
extern u8 target_0224f604[];
extern u8 target_022557c0[];
extern u8 target_04001000[];
extern void target_01ffd420();
extern void target_01ffd5a8();
extern void target_01ffdbdc();
extern void target_02002730();
extern void target_0200274c();
extern void target_02003110();
extern void target_02005bbc();
extern void target_02006238();
extern void target_02007780();
extern void target_02017ba8();
extern void target_02017e8c();
extern void target_02019b7c();
extern void target_02019bd4();
extern void target_0201a040();
extern void target_0201a950();
extern void target_0201ac50();
extern void target_0201e2ac();
extern void target_02020b8c();
extern void target_02037bd4();
extern void target_0208dd2c();
extern void target_0208fd44();
extern void target_02092b9c();
extern void target_02093bcc();
extern void target_02095568();
extern void target_0209561c();
extern void target_02098a98();
extern void target_021e4664();

int main_02026b84_usa_field_widths(int arg0)

{
  int iVar1;
  uint uVar2;
  int iStack_10;
  int iStack_c;
  
  target_020076b4((undefined *)((u32)target_0219f920));
  if (((u32)*(u8 *)(arg0 + 5) << 25) >> 31 != 0) {
    target_02006238(((u32)target_020ca010),1);
  }
  iVar1 = target_0209bc84((int)&iStack_c,(int)&iStack_10);
  if (iVar1 == 0) {
    *(u8 *)(arg0 + 6) = iStack_c == 1;
    *(u8 *)(arg0 + 7) = iStack_10 == 1;
    target_0209bb10(2,0);
  }
  else {
    *(undefined1 *)(arg0 + 6) = 0;
    *(undefined1 *)(arg0 + 7) = 0;
  }
  target_0208fd44();
  (*(u32 *)target_04001000) = (*(u32 *)target_04001000) & 0xfffeffff;
  if (((u32)*(u8 *)(arg0 + 5) << 28) >> 31 != 0) {
    target_0209c234(0);
    *(byte *)(arg0 + 5) = *(byte *)(arg0 + 5) | 0x10;
  }
  *(undefined1 *)(arg0 + 4) = 1;
  uVar2 = *(byte *)(arg0 + 5) & 0xfffffffe;
  *(char *)(arg0 + 5) = (char)uVar2;
  return uVar2;
}
