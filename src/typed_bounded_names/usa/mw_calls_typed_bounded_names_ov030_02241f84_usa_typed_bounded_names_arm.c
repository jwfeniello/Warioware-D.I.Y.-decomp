/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HaltForever target_02094ec0
#define FS_OpenFile target_02098d78
#define FileResetSeekState target_02098dc0
#define InitFileHandle target_02098a98
#define RegisterGraphicsResourceData target_02095860
#define FileRead target_02098f14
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
#define SHIDWORD(v) (((s32 *)&(v))[1])
#define SLOBYTE(v) (((s8 *)&(v))[0])
#define SLOWORD(v) (((s16 *)&(v))[0])
#define __PAIR64__(hi,lo) (((u64)(u32)(hi)<<32)|(u32)(lo))
#define __SPAIR64__(hi,lo) ((s64)__PAIR64__(hi,lo))
#define __PAIR32__(hi,lo) (((u32)(u16)(hi)<<16)|(u16)(lo))
extern int HaltForever();
extern int FS_OpenFile();
extern int FileResetSeekState();
extern int target_022420ac();
extern int target_022438b4();
extern int target_022438d8();
extern unsigned int * InitFileHandle();
extern void * target_02242908();
extern void RegisterGraphicsResourceData();
extern void FileRead();

int * ov030_02241f84_usa_typed_bounded_names(int *a1, unsigned int *a2, int a3)
{
  unsigned int v6; 
  int v7; 
  unsigned int v9; 
  unsigned int *v10; 
  unsigned int *v11; 
  unsigned int v12[18]; 

  target_02242908(*(void **)((*(u32 *)0x22557d0u) + 132));
  InitFileHandle(v12);
  if ( FS_OpenFile(v12, (char *)a1) == 0 )
    HaltForever();
  v6 = v12[10] - v12[9];
  if ( a2 != 0 )
    *a2 = v6;
  if ( target_022420ac((unsigned char *)a1, (0x2251e54u), 2) != 0 )
    v7 = -4;
  else
    v7 = a3;
  v11 = (unsigned int *)target_022438b4(v6, v7);
  FileRead(v12, (int)v11, v6);
  FileResetSeekState(v12);
  if ( v7 > 0 )
    return (int *)v11;
  v9 = *v11 >> 8;
  if ( a2 != 0 )
    *a2 = v9;
  v10 = (unsigned int *)target_022438b4(v9, a3);
  RegisterGraphicsResourceData(v11, v10);
  target_022438d8((unsigned int *)&v11);
  return (int *)v10;
}

