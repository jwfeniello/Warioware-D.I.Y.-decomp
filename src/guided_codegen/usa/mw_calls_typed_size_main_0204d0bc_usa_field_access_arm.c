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
extern int target_0200136c();
extern int target_02005f8c();
extern int target_02009b20();
extern int target_0200b288();
extern int target_0200b360();
extern int target_020114b0();
extern int target_02012198();
extern int target_02045e50();
extern int target_02046d6c();
extern int target_0204e794();
extern int target_0204f2b4();
extern int target_0204f530();
extern int target_0204f558();
extern int target_0204fbf4();
extern int target_020500e8();
extern int target_020500fc();
extern int target_02050140();
extern int target_020501f4();
extern int target_02050380();
extern int target_020504d8();
extern int target_02050be0();
extern int target_02051770();
extern int target_0205330c();
extern int target_0205340c();
extern int target_02056f1c();
extern int target_0205701c();
extern int target_02057304();
extern int target_02057324();
extern int target_0205756c();
extern int target_020576ac();
extern int target_02057848();
extern int target_0205cc78();
extern int target_0205eb30();
extern int target_0205f760();
extern int target_02060b9c();
extern int target_02060e18();
extern int target_02060f68();
extern int target_02063a80();
extern int target_02065750();
extern int target_0206579c();
extern int target_020657d8();
extern int target_02066fe0();
extern int target_02069ec4();
extern int target_02069ee4();
extern int target_02069fbc();
extern int target_0206a23c();
extern int target_02072070();
extern int target_020720d4();
extern int target_02072248();
extern int target_0207a358();
extern int target_0207b43c();
extern int target_0207b504();
extern int target_0207b528();
extern int target_0207b564();
extern int target_0207b9d0();
extern int target_0207bf40();
extern int target_0207c324();
extern int target_0207c784();
extern int target_0207c968();
extern int target_0207cc44();
extern int target_0207ccc8();
extern int target_0207cce4();
extern int target_0207cd58();
extern int target_0207cd80();
extern int target_02088374();
extern int target_02092cfc();
extern int target_02093140();
extern int target_020934dc();
extern int target_0209397c();
extern int target_02093a10();
extern int target_02093b50();
extern int target_02094b6c();
extern int target_02094b80();
extern int target_020a67b8();
extern int target_020a78f4();
extern int target_020a8cb0();
extern int target_020a8d1c();
extern int target_020ab40c();
extern int target_020ab684();
extern signed char * target_020ab7b4();
extern signed char target_0204d2f8();
extern signed char target_0204d3b4();
extern u8 target_020b8718[];
extern u8 target_020c28d0[];
extern u8 target_020c29cc[];
extern u8 target_020c2ce8[];
extern u8 target_020c2cf0[];
extern u8 target_020c2cfc[];
extern u8 target_020c2d08[];
extern u8 target_020c2d18[];
extern u8 target_020c2d28[];
extern u8 target_020c2d34[];
extern u8 target_020c2d40[];
extern u8 target_020c2d4c[];
extern u8 target_020c41cc[];
extern u8 target_020c48cc[];
extern u8 target_020c48dc[];
extern u8 target_020c4958[];
extern u8 target_020c495c[];
extern u8 target_020c4988[];
extern u8 target_020c4990[];
extern u8 target_020c49a0[];
extern u8 target_020c49a8[];
extern u8 target_020c49b0[];
extern u8 target_020c49b8[];
extern u8 target_020c49c0[];
extern u8 target_020c49c8[];
extern u8 target_020c49f0[];
extern u8 target_020c4bd4[];
extern u8 target_020c4c10[];
extern u8 target_020c5b3c[];
extern u8 target_020c5b48[];
extern u8 target_020c5bac[];
extern u8 target_020c69d4[];
extern u8 target_020c7028[];
extern u8 target_020c7084[];
extern u8 target_020c7960[];
extern u8 target_020c7964[];
extern u8 target_020c796c[];
extern u8 target_020c94f4[];
extern u8 target_020c97d8[];
extern u8 target_020ca010[];
extern u8 target_021a0a6c[];
extern u8 target_021a0ad0[];
extern u8 target_021a0ae4[];
extern u8 target_021a0af8[];
extern u8 target_021a0b0c[];
extern u8 target_021a0b20[];
extern u8 target_021a0b34[];
extern u8 target_021a2760[];
extern u8 target_021a2d24[];
extern u8 target_021cc990[];
extern u8 target_021cc9dc[];
extern u8 target_021cca7c[];
extern u8 target_021cca94[];
extern u8 target_021ccaa4[];
extern u8 target_021ccab8[];
extern u8 target_021ccaf8[];
extern u8 target_021cd208[];
extern u8 target_021cd254[];
extern u8 target_021cd45c[];
extern u8 target_021cdb44[];
extern u8 target_021cdbc4[];
extern u8 target_021cdbce[];
extern u8 target_021cdc88[];
extern u8 target_021cdcec[];
extern u8 target_021cddac[];
extern u8 target_021ce02c[];
extern u8 target_021ceb80[];
extern u8 target_021cf380[];
extern u8 target_021d4680[];
extern unsigned char * target_0200c3cc();
extern unsigned int * target_0204f4ac();
extern unsigned int target_0202a4b4();
extern unsigned int target_0204f4e0();
extern unsigned int target_02050664();
extern unsigned int target_02051608();
extern unsigned int target_020551f8();
extern unsigned int target_02055200();
extern unsigned int target_0206f3e4();
extern unsigned int target_020937b0();
extern unsigned int target_020937e4();
extern unsigned long long target_02094654();
extern unsigned short * target_020059b4();
extern unsigned short target_0206f448();
extern unsigned short target_0207b388();
extern unsigned short target_0207b458();
extern void * target_02048db8();
extern void * target_0204d598();
extern void * target_0204d67c();
extern void * target_020672cc();
extern void * target_0207cbe0();
extern void target_02000b98();
extern void target_02003b50();
extern void target_02003e9c();
extern void target_02005ba4();
extern void target_02007f08();
extern void target_020085c0();
extern void target_020088e0();
extern void target_02008e20();
extern void target_02009380();
extern void target_0200aa2c();
extern void target_0200aff0();
extern void target_0200c390();
extern void target_0200ea20();
extern void target_0200f084();
extern void target_0200f274();
extern void target_02010eb0();
extern void target_020116a4();
extern void target_020118bc();
extern void target_0202a4a0();
extern void target_02035678();
extern void target_020386ec();
extern void target_020388fc();
extern void target_02039d9c();
extern void target_0203a2dc();
extern void target_02046ca8();
extern void target_0204ed34();
extern void target_0204f500();
extern void target_0204f580();
extern void target_0204f7b8();
extern void target_0204fd30();
extern void target_02050520();
extern void target_0205052c();
extern void target_02050538();
extern void target_020506bc();
extern void target_02050bc4();
extern void target_020511fc();
extern void target_02051214();
extern void target_0205122c();
extern void target_02051740();
extern void target_02051a64();
extern void target_02058030();
extern void target_02059fc8();
extern void target_0205a01c();
extern void target_02061350();
extern void target_02067160();
extern void target_0206a260();
extern void target_0206f47c();
extern void target_0206fbc4();
extern void target_020716c4();
extern void target_020716f4();
extern void target_02071794();
extern void target_02071db4();
extern void target_02071f48();
extern void target_02078590();
extern void target_0207ad40();
extern void target_0207baa0();
extern void target_0207be18();
extern void target_0207c868();
extern void target_0208766c();
extern void target_02087678();
extern void target_02093548();
extern void target_02094c8c();
extern void target_0209561c();
extern void target_020956d8();
extern void target_020a8c44();
extern void target_020a8c64();
extern void target_020ad0a4();

void  main_0204d0bc_usa_field_access(void *a1)
{
  unsigned short *v2; 
  unsigned short v3; 

  if ( *((u32 *)a1 + 72) != 0 )
  {
    v2 = (unsigned short *)target_020059b4(((void *)target_020c97d8));
    v3 = 1;
    while ( v2 != 0 )
    {
      if ( v2[2] != 0 )
      {
        *(u32 *)(*((u32 *)a1 + 72) + 244) = 0;
        target_0200f084(*((void **)a1 + 72), (short)*v2, (short)(v2[1] + 192), v3, 1u);
        return;
      }
      v2 += 4 * *((unsigned char *)a1 + 220);
      ++v3;
      if ( (unsigned int)v2 >= *((u32 *)a1 + 194) + 8 * *((u32 *)a1 + 56) )
        return;
    }
  }
}
