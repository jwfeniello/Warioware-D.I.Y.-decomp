/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RecoveredRoutine_02212444 ov030_02212444_usa_RecoveredRoutine
#define Strlen_020ab40c target_020ab40c
#define DecodeBase64 target_022141e4
#define OS_IsThreadTerminated target_02093410
#define memcmp target_020a8d1c
#define strcmp target_020ab570
#define StrChr target_020ab6b8
#define StrToLongBase10 target_020ad0a4
#define ProcessWdsInfo target_0220f920
#define ParseHttpResponse target_0221214c
#define SvlParseHttp target_02213e14
#define ClearQuad_02093bcc target_02093bcc
#define MemFill32_0209561c target_0209561c
#define MemCopyAsm target_020956d8
#define strcpy target_020ab428
#define strncpy target_020ab4f0
#define RecvBuddyMessage target_02217e68
#define FriendProcess target_022191a8
#define GetReverseBuddiesCallback target_0221a7e4
#define TransportProcess target_022220b8
#define DisplaySetupRow target_0222d038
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
extern s32 target_020514c0();
extern s32 target_0205d470();
extern s32 target_0205d4f0();
extern s32 target_0205d9e0();
extern s32 target_0205da30();
extern s32 target_0205db20();
extern s32 target_0205dcb0();
extern s32 target_0205e0f0();
extern s32 target_0206a8a0();
extern s32 target_0206a8c0();
extern s32 target_0207fe50();
extern s32 target_02092cfc();
extern s32 OS_IsThreadTerminated();
extern s32 memcmp();
extern s32 Strlen_020ab40c();
extern s32 strcmp();
extern s32 StrChr();
extern s32 target_020acf44();
extern s32 StrToLongBase10();
extern s32 target_0220c578();
extern s32 target_0220c66c();
extern s32 target_0220f8b0();
extern s32 ProcessWdsInfo();
extern s32 target_0220fc58();
extern s32 target_0220fc74();
extern s32 target_02211d64();
extern s32 ParseHttpResponse();
extern s32 target_02212444();
extern s32 target_022137d8();
extern s32 SvlParseHttp();
extern s32 DecodeBase64();
extern s32 target_02215b50();
extern s32 target_02215b6c();
extern s32 target_02215bc8();
extern s32 target_02215c0c();
extern s32 target_02215d24();
extern s32 target_02215f40();
extern s32 target_02216230();
extern s32 target_02216518();
extern s32 target_02218530();
extern s32 target_02218df8();
extern s32 target_022196bc();
extern s32 target_02219704();
extern s32 target_022198f0();
extern s32 target_02219dd0();
extern s32 target_02219f1c();
extern s32 target_02219f50();
extern s32 target_0221a7a8();
extern s32 target_02242408();
extern s32 target_022427ac();
extern s32 target_022427d8();
extern s32 target_02243f14();
extern s32 target_02244e10();
extern s32 target_02244e40();
extern s32 target_02244ea4();
extern s32 target_02245634();
extern s8 * target_022123ec();
extern u32 target_02216d20();
extern u32 target_02217bc8();
extern u32 target_0221a00c();
extern u8 target_021de1a0[];
extern u8 target_0224e570[];
extern u8 target_0224e58c[];
extern u8 target_0224e600[];
extern u8 target_0224e604[];
extern u8 target_0224e608[];
extern u8 target_0224e610[];
extern u8 target_0224e614[];
extern u8 target_0224e628[];
extern u8 target_0224e630[];
extern u8 target_0224e634[];
extern u8 target_0224e638[];
extern u8 target_0224e640[];
extern u8 target_0224e644[];
extern u8 target_0224e648[];
extern u8 target_0224e650[];
extern u8 target_0224e658[];
extern u8 target_0224f004[];
extern u8 target_0224f560[];
extern u8 target_0224f5b4[];
extern u8 target_0224f5f0[];
extern u8 target_0224f604[];
extern u8 target_0224f618[];
extern u8 target_0224f644[];
extern u8 target_0224f664[];
extern u8 target_0224f684[];
extern u8 target_0224f6a0[];
extern u8 target_0224f6dc[];
extern u8 target_0224f6f8[];
extern u8 target_0224f73c[];
extern u8 target_0224f750[];
extern u8 target_0224f958[];
extern u8 target_0224f99c[];
extern u8 target_0224f9a4[];
extern u8 target_0224f9b0[];
extern u8 target_0224f9bc[];
extern u8 target_0224f9c4[];
extern u8 target_0224f9d4[];
extern u8 target_0224f9e0[];
extern u8 target_02250824[];
extern u8 target_0225082c[];
extern u8 target_02250834[];
extern u8 target_02250838[];
extern u8 target_02250d0c[];
extern u8 target_02252768[];
extern u8 target_022527f8[];
extern u8 target_02252840[];
extern u8 target_02252850[];
extern u8 target_02252874[];
extern u8 target_02252a08[];
extern u8 target_02255668[];
extern u8 target_022556b0[];
extern u8 target_022556bc[];
extern u8 target_022556c0[];
extern void * target_0224222c();
extern void * target_02242dc0();
extern void * target_022438b4();
extern void target_0206a830();
extern void target_020711e4();
extern void ClearQuad_02093bcc();
extern void MemFill32_0209561c();
extern void MemCopyAsm();
extern void strcpy();
extern void strncpy();
extern void target_02211974();
extern void target_022127f8();
extern void target_02217b44();
extern void target_02217b48();
extern void target_02217e30();
extern void RecvBuddyMessage();
extern void target_02218400();
extern void target_02218438();
extern void target_0221854c();
extern void FriendProcess();
extern void target_02219534();
extern void target_022195bc();
extern void target_02219608();
extern void target_02219638();
extern void target_02219854();
extern void target_022199ac();
extern void target_02219c7c();
extern void target_02219cb4();
extern void GetReverseBuddiesCallback();
extern void target_0221adbc();
extern void target_0221be18();
extern void TransportProcess();
extern void target_02229838();
extern void target_0222a254();
extern void target_0222a980();
extern void target_0222b144();
extern void target_0222b174();
extern void target_0222b62c();
extern void target_0222b8a8();
extern void target_0222b9f4();
extern void target_0222c69c();
extern void DisplaySetupRow();
extern void target_0224241c();
extern void target_02242540();
extern void target_02242630();
extern void target_02242718();
extern void target_022432e8();
extern void target_0224349c();
extern void target_02244b80();
extern void target_02244c20();
extern void target_02244c28();
extern void target_02244edc();
extern void target_02244f24();
extern void target_02244f70();
extern void target_02244fa0();
extern void target_02245758();
extern void target_0224578c();


int RecoveredRoutine_02212444(undefined *arg0,uint arg1,int arg2,int arg3)

{
  undefined *arg0_00;
  int arg1_00;
  uint uVar1;
  
  arg0_00 = target_022123ec(arg0,(undefined *)arg1);
  if (arg0_00 == (undefined *)0x0) {
    return 0;
  }
  arg1_00 = Strlen_020ab40c(arg0_00);
  uVar1 = DecodeBase64((int)arg0_00,arg1_00,arg2,arg3);
  if (uVar1 == 0xffffffff || uVar1 >= (uint)arg3) {
    return uVar1;
  }
  *(undefined1 *)(arg2 + uVar1) = 0;
  return uVar1;
}
