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
extern s32 target_0200e460();
extern s32 target_02026428();
extern s32 target_0202669c();
extern s32 target_020267b0();
extern s32 target_0202c25c();
extern s32 target_020ab084();
extern s32 target_020ab570();
extern s32 target_021de788();
extern s32 target_021ea9f4();
extern s32 target_021f09f4();
extern s32 target_021f0b54();
extern s32 target_021f0bbc();
extern s32 target_021f0cf0();
extern s32 target_021f0d38();
extern s32 target_021f2d08();
extern s32 target_021fc1d8();
extern s32 target_021fcb2c();
extern s32 target_021fe940();
extern s32 target_021ff514();
extern s32 target_0220193c();
extern s32 target_0220247c();
extern s32 target_022034c8();
extern s32 target_02203508();
extern u16 * target_020059b4();
extern u32 target_0200c084();
extern u32 target_0200c250();
extern u32 target_020263b8();
extern u32 target_021f09b0();
extern u32 target_021f0b10();
extern u32 target_021f37a0();
extern u32 target_021fc6c4();
extern u32 target_021fff00();
extern u32 target_02200620();
extern u32 target_02202904();
extern u64 target_020b3f68();
extern u8 * target_0200c3cc();
extern u8 target_020c94f4[];
extern u8 target_020c97d8[];
extern u8 target_021a2760[];
extern u8 target_021a2b5f[];
extern u8 target_021a2b65[];
extern u8 target_021a2b80[];
extern u8 target_021a2b84[];
extern u8 target_021a2b90[];
extern u8 target_021a2bc8[];
extern u8 target_021a2d24[];
extern u8 target_021a4d24[];
extern u8 target_021a59f8[];
extern u8 target_021cad24[];
extern u8 target_02203ae4[];
extern u8 target_02203ae8[];
extern u8 target_02203af0[];
extern u8 target_02203af4[];
extern u8 target_02203af8[];
extern u8 target_02204fa0[];
extern u8 target_02204fa8[];
extern u8 target_022053a0[];
extern u8 target_022053d8[];
extern u8 target_022053e0[];
extern u8 target_022053e8[];
extern u8 target_02205468[];
extern u8 target_02205520[];
extern u8 target_02205fa0[];
extern u8 target_02206028[];
extern u8 target_02206408[];
extern u8 target_022082b0[];
extern u8 target_022084c8[];
extern u8 target_022084d0[];
extern void * target_020ab428();
extern void * target_020ab540();
extern void target_02005ba4();
extern void target_02005bb0();
extern void target_0200aa2c();
extern void target_02011960();
extern void target_02026634();
extern void target_02026664();
extern void target_020266c4();
extern void target_020266d4();
extern void target_02026738();
extern void target_0202b44c();
extern void target_02038290();
extern void target_02038514();
extern void target_020386ec();
extern void target_0203b55c();
extern void target_0209561c();
extern void target_020956d8();
extern void target_020b68d0();
extern void target_021de888();
extern void target_021e3bb0();
extern void target_021e3bd0();
extern void target_021eff84();
extern void target_021effe0();
extern void target_021f0d7c();
extern void target_021f384c();
extern void target_021f43c0();
extern void target_021f6f20();
extern void target_021f8284();
extern void target_021f8304();
extern void target_021f84b0();
extern void target_021f8598();
extern void target_021f8634();
extern void target_021f8c80();
extern void target_021f9d50();
extern void target_021f9f98();
extern void target_021fb6cc();
extern void target_021fbd50();
extern void target_021fc004();
extern void target_021fc71c();
extern void target_021ff5e0();
extern void target_021ff694();
extern void target_02200088();
extern void target_0220185c();
extern void target_02201a5c();
extern void target_02201b00();
extern void target_02201bec();
extern void target_0220276c();
extern void target_02202800();
extern void target_02202a14();

void ov005_021f702c_usa_point_update(void *param_1, int param_2, u32 slot_2, undefined4 slot_3)

{

  int iVar1;
  
  target_021f37a0(param_1,(void *)param_2,*(int *)((*(s32 *)target_021a2b90) + 0xf68) + -1,slot_3);
  {
      struct Point { int x,y; } point;
      point.x = (*(u32 *)(target_02204fa0+0x538));
      point.y = ((*(s32 *)(target_02204fa0+0x53c)) + -0x70);
      *(struct Point *)&(*(undefined4 *)(param_2 + 0x74)) = point;
  }
  {
      struct Point { int x,y; } point;
      point.x = (*(u32 *)(target_02204fa0+0x530));
      point.y = ((*(s32 *)(target_02204fa0+0x534)) + -0x70);
      *(struct Point *)&(*(undefined4 *)(param_2 + 0x7c)) = point;
  }
  {
      struct Point { int x,y; } point;
      point.x = (*(u32 *)(target_02204fa0+0x528));
      point.y = ((*(s32 *)(target_02204fa0+0x52c)) + -0x70);
      *(struct Point *)&(*(undefined4 *)(param_2 + 0x5c)) = point;
  }
  *(undefined4 *)((*(s32 *)target_021a2b90) + 0xf80) = 8;
  return;
}
