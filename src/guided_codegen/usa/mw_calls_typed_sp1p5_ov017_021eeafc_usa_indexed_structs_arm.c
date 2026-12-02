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
extern int target_0200c4b8();
extern int target_02026910();
extern int target_02027f3c();
extern int target_0207c324();
extern int target_0209b9ac();
extern int target_0209c634();
extern int target_020a8d1c();
extern int target_02248fcc();
extern int target_0224a764();
extern u8 target_021cdb44[];
extern u8 target_0225624c[];
extern u8 target_02256254[];
extern unsigned int target_0200cdc4();
extern unsigned long long target_020b3f68();
extern void target_01ff813c();
extern void target_02005ba4();
extern void target_02005bb0();
extern void target_02006cb0();
extern void target_0200a90c();
extern void target_0200ea20();
extern void target_0200ee2c();
extern void target_0201856c();
extern void target_0201dd94();
extern void target_0201def8();
extern void target_02020b8c();
extern void target_0203c1b8();
extern void target_0203c72c();
extern void target_0203c7e0();
extern void target_0203c8e4();
extern void target_0203c940();
extern void target_0203c970();
extern void target_0207fdb0();
extern void target_0208b7c8();
extern void target_0208b9cc();
extern void target_0208f680();
extern void target_02093548();
extern void target_0209561c();
extern void target_020956d8();
extern void target_020b68d0();
extern void target_021e896c();
extern void target_021e94fc();
extern void target_021e95a0();
extern void target_021fd478();
extern void target_021ff934();
extern void target_02214378();
extern void target_0223cadc();
extern void target_022470a0();
extern void target_02247498();
extern void target_0224a720();

void  ov017_021eeafc_usa_indexed_structs(void *a1)
{
  int v2; 
  int v3; 

  v2 = *((int *)a1 + 20247) >> 12;
  target_0200ea20((char *)a1 + 80976, v2 - 12 >= 0);
  if ( v2 - 12 >= 0 )
  {
    v3 = target_0200c4b8(v2 - 12, 0, 8, 0x2000, 4096);
    if ( v2 - 12 >= 8 )
      v3 = 4096;
    u32 *scale=(u32 *)((char *)a1+81176);
    scale[3] = v3;
    scale[4] = v3;
    target_0200a90c(scale);
  }
}
