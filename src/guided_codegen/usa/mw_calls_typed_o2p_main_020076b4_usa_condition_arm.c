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
extern s32 target_02002c04();
extern s32 target_02002c48();
extern s32 target_02002c8c();
extern s32 target_02002e78();
extern s32 target_02002efc();
extern s32 target_02003274();
extern s32 target_02003314();
extern s32 target_020033c8();
extern s32 target_02003418();
extern s32 target_02003474();
extern s32 target_0200355c();
extern s32 target_020038a0();
extern s32 target_02003928();
extern s32 target_02003ab4();
extern s32 target_02003acc();
extern s32 target_02007600();
extern s32 target_020076b4();
extern s32 target_02088554();
extern s32 target_0208dce0();
extern s32 target_0208dea0();
extern s32 target_0208e894();
extern s32 target_02092c0c();
extern s32 target_02093410();
extern s32 target_020936a8();
extern s32 target_020936b0();
extern u32 target_0208db34();
extern u8 target_02003068();
extern u8 target_020b7500[];
extern u8 target_020b7508[];
extern u8 target_020b7520[];
extern u8 target_020bfef8[];
extern u8 target_020bff18[];
extern u8 target_020bff34[];
extern u8 target_020c88a4[];
extern u8 target_020c94a8[];
extern u8 target_020c94b8[];
extern u8 target_0219f120[];
extern u8 target_0219f920[];
extern u8 target_021d4680[];
extern u8 target_04000000[];
extern u8 target_04000006[];
extern u8 target_04000008[];
extern u8 target_0400000a[];
extern u8 target_0400000c[];
extern u8 target_0400000e[];
extern u8 target_04000010[];
extern u8 target_04000014[];
extern u8 target_04000018[];
extern u8 target_0400001c[];
extern u8 target_04000040[];
extern u8 target_04000042[];
extern u8 target_04000044[];
extern u8 target_04000046[];
extern u8 target_04000048[];
extern u8 target_0400004a[];
extern u8 target_04000050[];
extern u8 target_040001a1[];
extern u8 target_040001a4[];
extern u8 target_040001a8[];
extern u8 target_040001a9[];
extern u8 target_040001aa[];
extern u8 target_040001ab[];
extern u8 target_040001ac[];
extern u8 target_040001ad[];
extern u8 target_040001ae[];
extern u8 target_040001af[];
extern u8 target_04001000[];
extern u8 target_04001008[];
extern u8 target_0400100a[];
extern u8 target_0400100c[];
extern u8 target_0400100e[];
extern u8 target_04001010[];
extern u8 target_04001014[];
extern u8 target_04001018[];
extern u8 target_0400101c[];
extern u8 target_04001040[];
extern u8 target_04001042[];
extern u8 target_04001044[];
extern u8 target_04001046[];
extern u8 target_04001048[];
extern u8 target_0400104a[];
extern u8 target_04001050[];
extern u8 target_04100010[];
extern void target_02001304();
extern void target_02002730();
extern void target_0200274c();
extern void target_02002b00();
extern void target_02002b8c();
extern void target_02003054();
extern void target_020030a0();
extern void target_020030b4();
extern void target_020030e8();
extern void target_02003110();
extern void target_02004b64();
extern void target_02004b98();
extern void target_02004bcc();
extern void target_02004bf8();
extern void target_02004c24();
extern void target_02004c50();
extern void target_02004c7c();
extern void target_02004cb0();
extern void target_02004ce4();
extern void target_02004d10();
extern void target_02004d3c();
extern void target_02004d68();
extern void target_02005ca0();
extern void target_02005e68();
extern void target_020061c8();
extern void target_02007780();
extern void target_02007994();
extern void target_02007a08();
extern void target_0208beb4();
extern void target_0208bf6c();
extern void target_0208c33c();
extern void target_0208d440();
extern void target_0208dba4();
extern void target_0208dd2c();
extern void target_0208eff8();
extern void target_0208f148();
extern void target_0208f6d8();
extern void target_0208fdc8();
extern void target_0208fe30();
extern void target_0208fe4c();
extern void target_02091324();
extern void target_020913d4();
extern void target_02091418();
extern void target_02092b80();
extern void target_02092b9c();
extern void target_02092bb8();
extern void target_02093bcc();
extern void target_02093be4();
extern void target_02093c68();
extern void target_02093df0();
extern void target_02093e0c();
extern void target_02093e28();
extern void target_02094eec();
extern void target_02094f6c();
extern void target_02094fdc();
extern void target_0209505c();
extern void target_0209528c();
extern void target_02095408();
extern void target_02095468();
extern void target_02095540();
extern void target_02095568();
extern void target_020955c4();

int main_020076b4_usa_condition(undefined *arg0)

{
  int iVar1;
  int iVar2;
  
  iVar1 = 0;
  for (iVar2 = 0; iVar2 < 0x10; iVar2 = iVar2 + 1) {
    target_02007780(arg0);
    iVar1 = target_02003acc();
    target_02092b9c(*(uint *)(arg0 + 0x10cc) & 0xffff);
    if (iVar1 == 0) break;
    target_02007780(arg0);
    target_020038a0();
    target_02092b9c(*(uint *)(arg0 + 0x10cc) & 0xffff);
  }
  {
      int choice;
      switch (iVar1) {
      default:
          choice = 0;
          break;
      case 0:
          choice = 1;
          break;
      }
      return choice;
  }
}
