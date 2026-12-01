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
extern int target_0200355c();
extern int target_020038a0();
extern int target_02003928();
extern int target_02003ab4();
extern int target_02003acc();
extern int target_02007600();
extern int target_020076b4();
extern int target_020094d4();
extern int target_0200967c();
extern int target_02088b00();
extern int target_02089220();
extern int target_02089290();
extern int target_020892c4();
extern int target_020896ec();
extern int target_02089710();
extern int target_02090f70();
extern int target_02090fc4();
extern int target_02092c0c();
extern int target_02093410();
extern int target_020b3f68();
extern int target_020b4174();
extern u8 target_020b7520[];
extern u8 target_020ba9c0[];
extern u8 target_020c88a4[];
extern u8 target_020c94f4[];
extern u8 target_0219f120[];
extern u8 target_021a0ad0[];
extern u8 target_021a0ba8[];
extern u8 target_021a2708[];
extern u8 target_021d4680[];
extern unsigned int target_020936a8();
extern unsigned short * target_020099ec();
extern void * target_02090f3c();
extern void * target_02090f90();
extern void * target_02090fe4();
extern void * target_02091068();
extern void * target_020910dc();
extern void * target_02091160();
extern void target_02002730();
extern void target_0200274c();
extern void target_02002b00();
extern void target_02002b4c();
extern void target_02003110();
extern void target_02007780();
extern void target_02008dec();
extern void target_02008e38();
extern void target_020094f0();
extern void target_0200952c();
extern void target_02088a40();
extern void target_02088df0();
extern void target_02088ff4();
extern void target_020891a4();
extern void target_02089364();
extern void target_0208f680();
extern void target_02092b80();
extern void target_02092b9c();
extern void target_02092bb8();
extern void target_020936b0();
extern void target_02093bcc();
extern void target_02093be4();
extern void target_02093c68();
extern void target_02093df0();
extern void target_02093e0c();
extern void target_02095540();
extern void target_02095568();

void  main_0200a90c_usa_graphics_arguments(void *a1)
{
  int v2; 
  int v3; 
  int v4; 
  int v5; 
  u32 v6[4]; 

  v6[0] = ((signed short *)target_020ba9c0)[2 * ((int)*((unsigned short *)a1 + 10) >> 4) + 1];
  v6[1] = ((signed short *)target_020ba9c0)[2 * ((int)*((unsigned short *)a1 + 10) >> 4)];
  v6[2] = -((signed short *)target_020ba9c0)[2 * ((int)*((unsigned short *)a1 + 10) >> 4)];
  v6[3] = ((signed short *)target_020ba9c0)[2 * ((int)*((unsigned short *)a1 + 10) >> 4) + 1];
  target_0208f680(v6, (char *)a1 + 124, *((u32 *)a1 + 3), *((u32 *)a1 + 4));
  v2 = *((u32 *)a1 + 3);
  v3 = *((u32 *)a1 + 4);
  if ( v2 >= -10 && v2 <= 10 )
    v2 = 10;
  if ( v3 >= -10 && v3 <= 10 )
    v3 = 10;
  v4 = target_020b3f68(0x1000000, v2);
  v5 = target_020b3f68(0x1000000, v3);
  target_0208f680(v6, (char *)a1 + 140, v4, v5);
}
