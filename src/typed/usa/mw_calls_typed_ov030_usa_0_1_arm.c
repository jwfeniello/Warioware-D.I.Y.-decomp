/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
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
extern int target_0220eba8();
extern int target_0220ebfc();
extern unsigned char target_0220cb6c();
extern void MemCopyAsm();

void  ov030_0220eae8_usa_typed(void *a1, void *a2, void *a3, int a4)
{
  unsigned int v7; 
  unsigned char *v8; 

  MemCopyAsm((int)((void *)0x224BC74u), (unsigned int)a3, 0x58u, a4);
  *((u32 *)a3 + 1) = *(u32 *)a1;
  *((u32 *)a3 + 2) = *((u32 *)a1 + 1);
  v7 = *((unsigned char *)a2 + 3341);
  if ( v7 < 6 )
  {
    v8 = (unsigned char *)a2 + 256 * target_0220cb6c(v7);
    if ( v8[192] != 0 )
    {
      *((u32 *)a3 + 3) = 0;
      *((u32 *)a3 + 4) = target_0220eba8(v8 + 192);
      *((u32 *)a3 + 5) = target_0220ebfc(v8[208]);
      *((u32 *)a3 + 6) = target_0220eba8(v8 + 196);
      *((u32 *)a3 + 7) = target_0220eba8(v8 + 200);
      *((u32 *)a3 + 8) = target_0220eba8(v8 + 204);
    }
    else
    {
      *((u32 *)a3 + 3) = 1;
      *((u32 *)a3 + 4) = 0;
      *((u32 *)a3 + 5) = 0;
      *((u32 *)a3 + 6) = 0;
      *((u32 *)a3 + 7) = 0;
      *((u32 *)a3 + 8) = 0;
    }
  }
}

