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
class CallbackOwner;
typedef void (CallbackOwner::*Callback)();
extern "C" M2C_UNK ** target_0200dcd0(...);
extern "C" M2C_UNK ** target_021def14(...);
extern "C" s32 target_02012898(...);
extern "C" s32 target_0203d6e4(...);
extern "C" s32 target_02094c8c(...);
extern "C" s8 * target_0200c084(...);
extern "C" u8 target_02206464[];
extern "C" u8 target_02206e84[];
extern "C" u8 target_02206ee4[];
extern "C" u8 target_02206f54[];
extern "C" u8 target_022082b0[];
extern "C" void * target_02005b54(...);
extern "C" void * target_02008c44(...);
extern "C" void * target_02011758(...);
extern "C" void * target_02011f90(...);
extern "C" void * target_02035084(...);
extern "C" void * target_02039e10(...);
extern "C" void * target_0203d4f4(...);
extern "C" void * target_0203d560(...);
extern "C" void * target_02040814(...);
extern "C" void * target_021def48(...);
extern "C" void target_01ff81c4(...);
extern "C" void target_0200138c(...);
extern "C" u32 target_02002730(...);
extern "C" void *target_02002840(...);
extern "C" void target_02008c18(...);
extern "C" void target_0200c034(...);
extern "C" void target_0209561c(...);
extern "C" void target_020b5f70(...);
extern "C" void target_021deefc(...);
extern "C" void target_021dfba8(...);

extern "C" undefined * ov005_021df008_usa_Function(undefined *arg0)

{
  undefined *arg0_00;
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  undefined *puVar4;
  undefined1 auStack_1c [8];
  
  target_0200138c(arg0 + 0x4bb9c);
  target_02035084(arg0,(undefined *)((u32)target_02206464));
  *(undefined4 *)arg0 = ((u32)target_02206e84);
  *(undefined4 *)(arg0 + 0x4bb9c) = ((u32)target_02206f54);
  *(undefined4 *)(arg0 + 0x38) = ((u32)target_02206ee4);
  puVar4 = arg0 + 0x24c8;
  do {
    target_021deefc(puVar4);
    puVar4 = puVar4 + 0x10;
  } while (puVar4 < arg0 + 0x2528);
  *(undefined4 *)(arg0 + 0x2528) = 0;
  *(undefined4 *)(arg0 + 0x252c) = 0;
  arg0[0x2530] = 0;
  *(undefined4 *)(arg0 + 0x2534) = 0;
  arg0[0x2538] = 0;
  *reinterpret_cast<Callback *>(&(*(undefined4 *)(arg0 + 0x253c))) = 0;
  *reinterpret_cast<Callback *>(&(*(undefined4 *)(arg0 + 0x2544))) = 0;
  arg0[0x254c] = 0;
  arg0[0x254d] = 0;
  arg0[0x254e] = 0;
  arg0[0x254f] = 0;
  arg0[0x2550] = 0;
  arg0[0x2551] = 1;
  *(undefined4 *)(arg0 + 0x2554) = 0;
  *(undefined4 *)(arg0 + 0x2558) = 0;
  *(undefined4 *)(arg0 + 0x255c) = 0;
  *reinterpret_cast<Callback *>(&(*(undefined4 *)(arg0 + 0x2560))) = 0;
  *reinterpret_cast<Callback *>(&(*(undefined4 *)(arg0 + 0x2568))) = 0;
  *reinterpret_cast<Callback *>(&(*(undefined4 *)(arg0 + 0x2570))) = 0;
  *reinterpret_cast<Callback *>(&(*(undefined4 *)(arg0 + 0x2578))) = 0;
  *reinterpret_cast<Callback *>(&(*(undefined4 *)(arg0 + 0x2580))) = 0;
  *reinterpret_cast<Callback *>(&(*(undefined4 *)(arg0 + 0x2588))) = 0;
  *reinterpret_cast<Callback *>(&(*(undefined4 *)(arg0 + 0x2590))) = 0;
  arg0[0x25a0] = 0;
  arg0[0x25a1] = 0;
  *(undefined4 *)(arg0 + 0x25a4) = 0;
  arg0[0x25a8] = 0;
  arg0[0x25a9] = 0;
  arg0[0x25aa] = 0;
  arg0[0x25ab] = 0;
  arg0[0x25ac] = 0;
  arg0[0x25ad] = 0;
  arg0[0x25ae] = 0;
  arg0[0x25af] = 0;
  *(undefined4 *)(arg0 + 0x25b0) = 0;
  arg0[0x25b4] = 0;
  arg0[0x25b5] = 0;
  *(undefined4 *)(arg0 + 0x25b8) = 0;
  *(undefined4 *)(arg0 + 0x25bc) = 0;
  *(undefined4 *)(arg0 + 0x25c0) = 0;
  *(undefined4 *)(arg0 + 0x25c4) = 0;
  *(undefined4 *)(arg0 + 0x25c8) = 0;
  *(undefined4 *)(arg0 + 0x25cc) = 0;
  *(undefined4 *)(arg0 + 0x25d0) = 0;
  *(undefined4 *)(arg0 + 0x25d4) = 0;
  *(undefined4 *)(arg0 + 0x25d8) = 0;
  arg0[0x25dc] = 0;
  arg0[0x25dd] = 0;
  arg0[0x25de] = 1;
  arg0[0x25df] = 0;
  *(undefined4 *)(arg0 + 0x25e0) = 0;
  *(undefined4 *)(arg0 + 0x25e4) = 0;
  *(undefined4 *)(arg0 + 0x25e8) = 0;
  *(undefined4 *)(arg0 + 0x25ec) = 0;
  *(undefined4 *)(arg0 + 0x25f0) = 0;
  arg0[0x25f4] = 0;
  arg0[0x25f5] = 0;
  arg0[0x25f6] = 0;
  arg0[0x25f7] = 0;
  *(undefined4 *)(arg0 + 0x25f8) = 0;
  *(undefined4 *)(arg0 + 0x25fc) = 0;
  *reinterpret_cast<Callback *>(&(*(undefined4 *)(arg0 + 0x2600))) = 0;
  *(undefined4 *)(arg0 + 0x2608) = 0;
  *(undefined4 *)(arg0 + 0x260c) = 0;
  *(undefined4 *)(arg0 + 0x2610) = 0;
  *(undefined4 *)(arg0 + 0x2614) = 0;
  *(undefined4 *)(arg0 + 0x2618) = 0;
  arg0[0x261c] = 0;
  arg0[0x261d] = 0;
  arg0[0x261e] = 0;
  arg0[0x261f] = 0;
  arg0[0x2620] = 0;
  arg0[0x2621] = 0;
  target_021def14(arg0 + 0x262c);
  target_021def14(arg0 + 0x2704);
  target_020b5f70((int)(arg0 + 0x27dc),7,0x170,target_02011758,((u32)target_02012898));
  target_021def14(arg0 + 0x31ec);
  target_020b5f70((int)(arg0 + 0x32c4),3,0x170,target_02011758,((u32)target_02012898));
  target_021def14(arg0 + 0x3714);
  target_020b5f70((int)(arg0 + 0x37ec),2,0x170,target_02011758,((u32)target_02012898));
  target_020b5f70((int)(arg0 + 0x3acc),4,0x170,target_02011758,((u32)target_02012898));
  target_020b5f70((int)(arg0 + 0x408c),3,0x170,target_02011758,((u32)target_02012898));
  target_021def14(arg0 + 0x44dc);
  target_020b5f70((int)(arg0 + 0x45b4),3,0x170,target_02011758,((u32)target_02012898));
  target_021def14(arg0 + 0x4a04);
  target_020b5f70((int)(arg0 + 0x4adc),0x17,0x170,target_02011758,((u32)target_02012898));
  target_021def14(arg0 + 0x6bec);
  target_021def14(arg0 + 0x6cc4);
  target_021def14(arg0 + 0x6d9c);
  target_020b5f70((int)(arg0 + 0x6e74),0x1a,0x170,target_02011758,((u32)target_02012898));
  target_021def14(arg0 + 0x93d4);
  target_020b5f70((int)(arg0 + 0x94ac),4,0x170,target_02011758,((u32)target_02012898));
  target_021def14(arg0 + 0x9a6c);
  target_020b5f70((int)(arg0 + 0x9b44),5,0x170,target_02011758,((u32)target_02012898));
  target_020b5f70((int)(arg0 + 0xa274),5,0x170,target_02011758,((u32)target_02012898));
  target_020b5f70((int)(arg0 + 0xa9a4),10,0x170,target_02011758,((u32)target_02012898));
  target_020b5f70((int)(arg0 + 0xb804),0x1e,0x170,target_02011758,((u32)target_02012898));
  target_021def14(arg0 + 0xe324);
  target_020b5f70((int)(arg0 + 0xe3fc),10,0x170,target_02011758,((u32)target_02012898));
  target_020b5f70((int)(arg0 + 0xf25c),10,0x170,target_02011758,((u32)target_02012898));
  target_021def14(arg0 + 0x100bc);
  target_020b5f70((int)(arg0 + 0x10194),2,0x170,target_02011758,((u32)target_02012898));
  target_021def14(arg0 + 0x10474);
  target_020b5f70((int)(arg0 + 0x1054c),3,0x170,target_02011758,((u32)target_02012898));
  target_020b5f70((int)(arg0 + 0x1099c),6,0x174,target_0203d4f4,((u32)target_0203d6e4));
  target_020b5f70((int)(arg0 + 0x11254),6,0x170,target_02011758,((u32)target_02012898));
  target_021def14(arg0 + 0x11af4);
  target_020b5f70((int)(arg0 + 0x11bcc),0x18,0x170,target_02011758,((u32)target_02012898));
  target_021def14(arg0 + 0x13e4c);
  target_020b5f70((int)(arg0 + 0x13f24),4,0x170,target_02011758,((u32)target_02012898));
  target_021def14(arg0 + 0x144e4);
  target_021def14(arg0 + 0x145bc);
  target_020b5f70((int)(arg0 + 0x14694),8,0x170,target_02011758,((u32)target_02012898));
  target_020b5f70((int)(arg0 + 0x15214),8,0x174,target_0203d4f4,((u32)target_0203d6e4));
  target_020b5f70((int)(arg0 + 0x15db4),8,0x170,target_02011758,((u32)target_02012898));
  target_020b5f70((int)(arg0 + 0x16934),8,0x170,target_02011758,((u32)target_02012898));
  target_021def14(arg0 + 0x174b4);
  target_020b5f70((int)(arg0 + 0x1758c),8,0x170,target_02011758,((u32)target_02012898));
  target_02011758(arg0 + 0x1810c);
  target_021def14(arg0 + 0x1827c);
  target_02011758(arg0 + 0x18354);
  target_02011758(arg0 + 0x184c4);
  target_021def14(arg0 + 0x18634);
  target_021def14(arg0 + 0x1870c);
  target_020b5f70((int)(arg0 + 0x187e4),3,0x170,target_02011758,((u32)target_02012898));
  target_020b5f70((int)(arg0 + 0x18c34),3,0x170,target_02011758,((u32)target_02012898));
  target_02011758(arg0 + 0x19084);
  target_0203d560(arg0 + 0x191f4);
  *(undefined4 *)(arg0 + 0x22bd8) = 0;
  target_02040814(arg0 + 0x22bdc);
  target_020b5f70((int)(arg0 + 0x22e98),0x24,0x170,target_02011758,((u32)target_02012898));
  target_02011758(arg0 + 0x26258);
  target_02011758(arg0 + 0x263c8);
  target_021def14(arg0 + 0x26538);
  target_020b5f70((int)(arg0 + 0x26610),0xc,0x170,target_02011758,((u32)target_02012898));
  target_02039e10(arg0 + 0x27750);
  target_02039e10(arg0 + 0x278e0);
  target_020b5f70((int)(arg0 + 0x27a70),3,0x170,target_02011758,((u32)target_02012898));
  target_020b5f70((int)(arg0 + 0x27ec0),4,0x170,target_02011758,((u32)target_02012898));
  target_0200dcd0(arg0 + 0x28480);
  target_0200dcd0(arg0 + 0x28548);
  target_0200dcd0(arg0 + 0x28610);
  target_0200dcd0(arg0 + 0x286d8);
  target_02011f90(arg0 + 0x287a0);
  target_020b5f70((int)(arg0 + 0x2887c),4,0x14,target_02008c18,((u32)target_02008c44));
  target_020b5f70((int)(arg0 + 0x288cc),0x1a,0x14,target_02008c18,((u32)target_02008c44));
  target_02008c18(arg0 + 0x28ad4);
  target_02008c18(arg0 + 0x28ae8);
  target_02008c18(arg0 + 0x28afc);
  target_02008c18(arg0 + 0x28b10);
  target_02008c18(arg0 + 0x28b24);
  target_02008c18(arg0 + 0x28b38);
  target_02008c18(arg0 + 0x28b4c);
  target_02008c18(arg0 + 0x28b60);
  target_02008c18(arg0 + 0x28b74);
  target_01ff81c4(arg0 + 0x28b88);
  target_01ff81c4(arg0 + 0x28bd8);
  target_01ff81c4(arg0 + 0x28c28);
  target_01ff81c4(arg0 + 0x28c78);
  target_0200c034(arg0 + 0x28cc8);
  *(undefined4 *)(arg0 + 0x28d14) = 3;
  *(undefined4 *)(arg0 + 0x28d18) = 0;
  *(undefined4 *)(arg0 + 0x28d1c) = 0;
  *(undefined4 *)(arg0 + 0x28d20) = 0;
  arg0[0x28d2c] = 0;
  *(undefined4 *)(arg0 + 0x28d30) = 0;
  arg0[0x28d34] = 1;
  *reinterpret_cast<Callback *>(&(*(undefined4 *)(arg0 + 0x28d38))) = 0;
  *(undefined4 *)(arg0 + 0x28d40) = 0;
  *reinterpret_cast<Callback *>(&(*(undefined4 *)(arg0 + 0x28d44))) = 0;
  *(undefined4 *)(arg0 + 0x28d4c) = 0;
  *(undefined4 *)(arg0 + 0x28d50) = 0;
  *(undefined4 *)(arg0 + 0x28e0c) = 0;
  arg0[0x28e10] = 0;
  arg0[0x28e11] = 0;
  arg0[0x28e12] = 0;
  *(undefined4 *)(arg0 + 0x28e14) = 3;
  *(undefined4 *)(arg0 + 0x28e18) = 0;
  *(undefined4 *)(arg0 + 0x28e1c) = 0;
  *(undefined4 *)(arg0 + 0x28e20) = 3;
  *(undefined4 *)(arg0 + 0x28e24) = 0;
  *(undefined4 *)(arg0 + 0x28e28) = 0;
  *(undefined4 *)(arg0 + 0x28e2c) = 0;
  *(undefined4 *)(arg0 + 0x28e30) = 3;
  *(undefined4 *)(arg0 + 0x28e34) = 0;
  arg0[0x28e38] = 0;
  *(undefined4 *)(arg0 + 0x28e3c) = 0;
  arg0[0x28e40] = 0;
  arg0[0x28e41] = 0;
  arg0[0x28e42] = 0;
  *(undefined4 *)(arg0 + 0x28e44) = 0;
  *(undefined4 *)(arg0 + 0x28e48) = 0;
  *(undefined4 *)(arg0 + 0x28e4c) = 0;
  *(undefined4 *)(arg0 + 0x28e50) = 0;
  *(undefined4 *)(arg0 + 0x28e54) = 0;
  *(undefined4 *)(arg0 + 0x28e58) = 0;
  *(undefined4 *)(arg0 + 0x28e5c) = 0;
  arg0[0x28e60] = 0;
  *reinterpret_cast<Callback *>(&(*(undefined4 *)(arg0 + 0x28e64))) = 0;
  *reinterpret_cast<Callback *>(&(*(undefined4 *)(arg0 + 0x28e6c))) = 0;
  *reinterpret_cast<Callback *>(&(*(undefined4 *)(arg0 + 0x28e74))) = 0;
  *(undefined4 *)(arg0 + 0x28e7c) = 0;
  arg0[0x28e80] = 0;
  arg0[0x28e81] = 0;
  arg0[0x28e82] = 0;
  *reinterpret_cast<Callback *>(&(*(undefined4 *)(arg0 + 0x28e84))) = 0;
  arg0[0x28e8c] = 0;
  arg0[0x28e8d] = 0;
  *(undefined4 *)(arg0 + 0x28e90) = 0;
  arg0[0x28e94] = 0;
  arg0[0x28e95] = 0;
  *reinterpret_cast<Callback *>(&(*(undefined4 *)(arg0 + 0x28e98))) = 0;
  arg0[0x28ea0] = 0;
  arg0[0x28ea1] = 0;
  *(undefined **)(arg0 + 0x39fa4) = arg0 + 0x28ea4;
  *(undefined4 *)(arg0 + 0x39fa8) = 0;
  *(undefined4 *)(arg0 + 0x39fac) = 0;
  *(undefined4 *)(arg0 + 0x39fb0) = 0;
  *(undefined4 *)(arg0 + 0x4b1a8) = 0;
  *(undefined4 *)(arg0 + 0x4b1ac) = 0;
  *(undefined4 *)(arg0 + 0x4b1b0) = 0;
  *(undefined4 *)(arg0 + 0x4b1b4) = 0;
  *(undefined4 *)(arg0 + 0x4b1b8) = 0;
  arg0[0x4ba7c] = 0;
  target_02005b54(arg0 + 0x4bb80);
  target_02005b54(arg0 + 0x4bb88);
  *(undefined4 *)(arg0 + 0x4bb90) = 0;
  *(undefined4 *)(arg0 + 0x4bb94) = 0;
  arg0[0x4bb98] = 0;
  iVar2 = 0;
  do {
    iVar3 = iVar2 + 1;
    *reinterpret_cast<Callback *>(&(*(undefined4 *)(arg0 + iVar2 * 8 + 0x28d54))) = 0;
    iVar2 = iVar3;
  } while (iVar3 < 0x17);
  arg0_00 = (undefined *)target_02002840(0x128);
  puVar4 = arg0_00;
  if (arg0_00 != (undefined *)0x0) {
    puVar4 = (unsigned char *)(target_021def48(arg0_00));
  }
  target_021dfba8(arg0 + 0x28e7c,puVar4);
  target_0209561c(*(uint *)(arg0 + 0x39fa4),0,0x11100);
  *(undefined4 *)(arg0 + 0x39fac) = target_02002730(0x20,0);
  *(undefined4 *)(arg0 + 0x39fb0) = target_02002730(0x20,0);
  target_0200c084(arg0 + 0x28cc8,(undefined *)((u32)target_022082b0));
  iVar2 = 0;
  do {
    iVar3 = iVar2 + 1;
    arg0[iVar2 + 0x28d24] = 1;
    iVar2 = iVar3;
  } while (iVar3 < 8);
  puVar4 = arg0;
  if (arg0 != (undefined *)0x0) {
    puVar4 = arg0 + 0x38;
  }
  *(undefined **)(arg0 + 0x90) = puVar4;
  target_02094c8c((int)auStack_1c);
  return arg0;
}

