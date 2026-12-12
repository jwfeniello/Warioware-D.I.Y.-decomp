/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ProcessWdsInfo target_0220f920
#define OS_IsThreadTerminated target_02093410
#define OS_GetTick target_02094654
#define Strlen_020ab40c target_020ab40c
#define strcmp target_020ab570
#define SvlParseHttp target_02213e14
#define UnsignedLongLongDivide target_020b3f00
#define OS_Sleep target_020936b0
#define MemCopyAsm target_020956d8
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

#define LOBYTE(v) (((u8 *)&(v))[0])
#define HIBYTE(v) (((u8 *)&(v))[1])
#define LOWORD(v) (((u16 *)&(v))[0])
#define HIWORD(v) (((u16 *)&(v))[1])
#define LODWORD(v) (((u32 *)&(v))[0])
#define HIDWORD(v) (((u32 *)&(v))[1])
#define SBYTE1(v) (((s8 *)&(v))[1])
#define SBYTE2(v) (((s8 *)&(v))[2])
#define BYTE1(v) (((u8 *)&(v))[1])
#define BYTE2(v) (((u8 *)&(v))[2])
#define BYTE3(v) (((u8 *)&(v))[3])
#define SLOBYTE(v) (((s8 *)&(v))[0])
#define SLOWORD(v) (((s16 *)&(v))[0])
#define __PAIR64__(hi,lo) (((u64)(u32)(hi)<<32)|(u32)(lo))
#define __SPAIR64__(hi,lo) ((s64)__PAIR64__(hi,lo))
#define __PAIR32__(hi,lo) (((u32)(u16)(hi)<<16)|(u16)(lo))
extern int target_0205d4bc();
extern int target_0205db20();
extern int target_0205dcb0();
extern int target_0205dd50();
extern int target_0206c9f4();
extern int target_0207fe50();
extern int target_020856c0();
extern int OS_IsThreadTerminated();
extern int OS_GetTick();
extern int Strlen_020ab40c();
extern int strcmp();
extern int target_0220c4a8();
extern int target_0220c578();
extern int target_0220c66c();
extern int target_0220f8b0();
extern int ProcessWdsInfo();
extern int SvlParseHttp();
extern int target_02215c0c();
extern int target_02215f40();
extern int target_02216230();
extern int target_02217b68();
extern int target_02218df8();
extern int target_022196bc();
extern int target_02219704();
extern int target_022197a0();
extern int target_02219d0c();
extern int target_02219dd0();
extern int target_02219f1c();
extern int target_0221c16c();
extern int target_0221c370();
extern int target_0221c57c();
extern int target_0221c5b0();
extern int target_0221c654();
extern int target_0221c79c();
extern int target_0221d1f8();
extern int target_0221ea68();
extern int target_0221ec50();
extern int target_0221eff0();
extern int target_02220984();
extern int target_02244e10();
extern int target_02244e40();
extern int target_02244ea4();
extern int target_02245634();
extern u8 target_021ccdd4[];
extern u8 target_021cced4[];
extern u8 target_02250820[];
extern u8 target_0225084c[];
extern u8 target_022527f8[];
extern u8 target_02252850[];
extern u8 target_02252874[];
extern u8 target_0225287c[];
extern u8 target_02252a08[];
extern u8 target_02252a1c[];
extern unsigned char target_022209f4();
extern unsigned int UnsignedLongLongDivide();
extern unsigned int target_0221a00c();
extern unsigned int target_02220a58();
extern unsigned int target_02220f80();
extern void * target_02218530();
extern void * target_02221b20();
extern void target_02071188();
extern void target_0207406c();
extern void target_020742c8();
extern void OS_Sleep();
extern void MemCopyAsm();
extern void target_0220fc58();
extern void target_0220fc74();
extern void target_02211974();
extern void target_02215b30();
extern void target_02215b6c();
extern void target_02215d24();
extern void target_02215e8c();
extern void target_02217a2c();
extern void target_02217b48();
extern void target_0221837c();
extern void target_0221908c();
extern void target_02219854();
extern void target_02219c7c();
extern void target_02219cb4();
extern void target_0221a9cc();
extern void target_0221a9f4();
extern void target_0221bebc();
extern void target_0221bf78();
extern void target_0221c2e8();
extern void target_0221cb50();
extern void target_0221fde8();
extern void target_022200b8();
extern void target_02220abc();
extern void target_02221b30();
extern void target_02221ffc();
extern void target_02222250();
extern void target_02244edc();
extern void target_02244f24();
extern void target_02244f70();
extern void target_02244fa0();
extern void target_02244fd0();
extern void target_02245758();
extern void target_0224578c();

int  ov030_02215f40_usa_compiled_candidate()
{
  int v0; 
  int v1; 
  int result; 
  int v3; 

  result = (int)((void *)target_02252850);
  v3 = (*(u32 *)(target_02252850 + 0x4));
  if ( (*(u32 *)(target_02252850 + 0x4)) != 0 )
  {
    result = *(u32 *)((*(u32 *)(target_02252850 + 0x4)) + 16);
    switch ( result )
    {
      case 1:
        *(u32 *)(*(u32 *)(target_02252850 + 0x4)) = 0;
        result = ProcessWdsInfo(0, v3, v0, v1);
        *(u32 *)((*(u32 *)(target_02252850 + 0x4)) + 16) = result;
        break;
      case 2:
        target_0220fc74();
        target_02215e8c(
          (void *)((*(u32 *)(target_02252850 + 0x4)) + 20),
          (void *)((*(u32 *)(target_02252850 + 0x4)) + 52),
          *(u32 *)((*(u32 *)(target_02252850 + 0x4)) + 84),
          (void *)((*(u32 *)(target_02252850 + 0x4)) + 88),
          8);
        result = (*(u32 *)(target_02252850 + 0x4));
        *(u32 *)((*(u32 *)(target_02252850 + 0x4)) + 16) = 0;
        break;
      case 3:
        target_0220fc74();
        *(u32 *)(*(u32 *)(target_02252850 + 0x4)) = -1;
        result = (*(u32 *)(target_02252850 + 0x4));
        *(u8 *)((*(u32 *)(target_02252850 + 0x4)) + 12) = 1;
        break;
      case 4:
      case 5:
        return result;
      default:
        result = *(unsigned short *)((*(u32 *)(target_02252850 + 0x4)) + 4);
        if ( result == 2 )
        {
          result = target_0220c4a8();
          *(u32 *)(*(u32 *)(target_02252850 + 0x4)) = result;
        }
        else if ( result == 4 )
        {
          result = *(unsigned short *)((*(u32 *)(target_02252850 + 0x4)) + 6);
          if ( *(u16 *)((*(u32 *)(target_02252850 + 0x4)) + 6) != 0 )
          {
            result = target_020856c0();
            if ( result != 9 )
            {
              *(u16 *)((*(u32 *)(target_02252850 + 0x4)) + 6) = 0;
              result = (*(u32 *)(target_02252850 + 0x4));
              *(u16 *)((*(u32 *)(target_02252850 + 0x4)) + 4) = 6;
            }
          }
        }
        break;
    }
  }
  return result;
}
