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
#define SLOBYTE(v) (((s8 *)&(v))[0])
#define SLOWORD(v) (((s16 *)&(v))[0])
#define __PAIR64__(hi,lo) (((u64)(u32)(hi)<<32)|(u32)(lo))
#define __SPAIR64__(hi,lo) ((s64)__PAIR64__(hi,lo))
#define __PAIR32__(hi,lo) (((u32)(u16)(hi)<<16)|(u16)(lo))
extern int * target_020263b8();
extern int target_020199fc();
extern int target_02019c64();
extern int target_0201d91c();
extern int target_0201daf4();
extern int target_0201dc28();
extern int target_020264ac();
extern int target_020264d8();
extern int target_02026504();
extern int target_020267f0();
extern int target_02026800();
extern int target_021deaa8();
extern int target_021ea9f4();
extern int target_021f5b68();
extern int target_021fc1d8();
extern int target_021fc6c4();
extern int target_021fe940();
extern int target_021ff998();
extern int target_02200328();
extern int target_022004ac();
extern int target_0220247c();
extern int target_0220286c();
extern int target_02202b54();
extern int target_02202b90();
extern signed char * target_0200c3cc();
extern u8 target_0219f010[];
extern u8 target_021a2760[];
extern u8 target_021a2b34[];
extern u8 target_021a2b80[];
extern u8 target_021a2b84[];
extern u8 target_021a2b90[];
extern u8 target_021a2bc8[];
extern u8 target_021a2bd0[];
extern u8 target_021a2d24[];
extern u8 target_021a5d24[];
extern u8 target_02204fa0[];
extern u8 target_02205fa0[];
extern unsigned char target_0201dc54();
extern unsigned char target_02026714();
extern unsigned char target_021e5a34();
extern unsigned int target_0200e360();
extern unsigned int target_0201e1ac();
extern void target_02005ba4();
extern void target_02005bb0();
extern void target_0200ea20();
extern void target_0200ee2c();
extern void target_02011960();
extern void target_02012198();
extern void target_020186dc();
extern void target_02018744();
extern void target_0201896c();
extern void target_02018c48();
extern void target_0201db08();
extern void target_02026418();
extern void target_02026584();
extern void target_02026724();
extern void target_0202bff0();
extern void target_020386ec();
extern void target_020387d4();
extern void target_020422a8();
extern void target_02042710();
extern void target_021e6cbc();
extern void target_021fc004();
extern void target_021fcb2c();
extern void target_021fecd8();
extern void target_021fee74();
extern void target_021ff5e0();
extern void target_021ff694();
extern void target_021ffbb4();
extern void target_021ffc0c();
extern void target_021ffddc();
extern void target_021fff00();
extern void target_02200164();
extern void target_02200344();
extern void target_022003f0();
extern void target_02201a5c();
extern void target_02201e48();
extern void target_022022b0();
extern void target_022026c4();

void  ov005_021ff748_usa_variable_lifetimes(void *a1, char a2)
{
  int v7; 
  int v4; 
  int v6; 
  void *v3; 
  void *v8; 
  int v9; 
  unsigned int v10; 

  v3 = (void *)(*(u32 *)target_021a2b34);
  v4 = *((u32 *)a1 + 41887);
  v6 = target_0201d91c((void *)(*(u32 *)target_021a2b34));
  v7 = *(u32 *)(v4 + 156);
  v8 = (void *)v6;
  if ( v7 == 1 )
  {
    v9 = 0;
  }
  else if ( v7 == 2 )
  {
    v9 = 0;
  }
  else
  {
    target_021e6cbc((void *)v4);
    target_02018744((void *)(v4 + 152), 0);
    *(u32 *)(v4 + 192) = 12;
    target_02018744((void *)(v4 + 152), 0);
    *(u32 *)(v4 + 196) = 0;
    target_02018744((void *)(v4 + 152), 0);
    *(u32 *)(v4 + 200) = 1;
    v10 = target_0201e1ac(v3, 0);
    target_02018744((void *)(v4 + 152), 0);
    *(u32 *)(v4 + 204) = v10;
    *(u8 *)(v4 + 292) = a2;
    target_0201896c((void *)(v4 + 152), (void *)(v4 + 292), 1);
    target_020199fc(v8, (void *)(v4 + 152));
    v9 = 1;
  }
  if ( v9 == 0 )
    *((u8 *)a1 + 167564) = 1;
}
