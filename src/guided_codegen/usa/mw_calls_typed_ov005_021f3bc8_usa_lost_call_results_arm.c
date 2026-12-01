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
extern int * target_02202524();
extern int target_0202686c();
extern int target_020b3f68();
extern int target_021ea9f4();
extern int target_021f478c();
extern int target_021f5b68();
extern int target_021f5cd0();
extern int target_021f60fc();
extern int target_021fc1f4();
extern int target_02202898();
extern int target_02202ae0();
extern int target_02202b54();
extern signed char * target_0200c084();
extern signed char * target_0200c3cc();
extern u8 target_020c94f4[];
extern u8 target_021a0ae4[];
extern u8 target_021a2760[];
extern u8 target_021a2b80[];
extern u8 target_021a2b90[];
extern u8 target_02203aec[];
extern u8 target_02203af8[];
extern u8 target_02204fa0[];
extern u8 target_02204fa4[];
extern u8 target_02205fa0[];
extern unsigned char target_021f5c58();
extern unsigned int target_0200e360();
extern unsigned int target_02088938();
extern void * target_021f096c();
extern void * target_021f0ac8();
extern void * target_021f0bbc();
extern void * target_021f5bb4();
extern void target_02005ba4();
extern void target_02005bb0();
extern void target_0200906c();
extern void target_0200aa2c();
extern void target_0200ac00();
extern void target_0200c250();
extern void target_0200ea20();
extern void target_020266e4();
extern void target_0203812c();
extern void target_02038290();
extern void target_02038600();
extern void target_020386ec();
extern void target_020387d4();
extern void target_02038880();
extern void target_021dea28();
extern void target_021eff84();
extern void target_021f031c();
extern unsigned int target_021f0d7c();
extern void target_021f2db0();
extern void target_021f384c();
extern void target_021f3868();
extern void target_021f3acc();
extern void target_021f3d1c();
extern void target_021f43c0();
extern void target_021f46a4();
extern void target_021f473c();
extern void target_021f5310();
extern void target_021f543c();
extern void target_021f5544();
extern void target_021f5654();
extern void target_021f57c4();
extern void target_021f5970();
extern void target_021f5a68();
extern void target_021f5b2c();
extern void target_021f6de4();
extern void target_021f9d50();
extern void target_021fa5b0();
extern void target_021fa784();
extern void target_021fc004();
extern void target_021fc71c();
extern void target_021fcb2c();
extern void target_0220185c();
extern void target_0220193c();
extern void target_02201a5c();
extern void target_02201b00();
extern void target_02201bec();
extern void target_02201e48();
extern void target_022021d4();
extern void target_022022b0();
extern void target_02202574();
extern void target_022025a8();
extern void target_022026f8();
extern void target_02202e40();
extern void target_02202e78();
extern void target_02202f1c();

void  ov005_021f3bc8_usa_lost_call_results(void *a1)
{
  int v2; 
  int v3; 
  unsigned int v4; 

  (*(u32 *)(target_020c94f4 + 0x6c)) = 0;
  (*(u32 *)(target_020c94f4 + 0x68)) = 1;
  (*(u32 *)(target_020c94f4 + 0x64)) = 2;
  (*(u32 *)(target_020c94f4 + 0x70)) = 3;
  target_021f3acc(a1, 1);
  (*(u32 *)(target_020c94f4 + 0xc8)) = 0;
  target_0200906c(((void *)target_021a0ae4), 2, 8, 0x1Cu, 0xEu, (char *)a1 + 166592, 0, 0);
  v2 = (*(u32 *)target_021a2b90);
  v3 = *(u32 *)((*(u32 *)target_021a2b90) + 3988);
  v4 = target_021f0d7c((int)a1, v3);
  target_021f031c(a1, v4, (int *)(v2 + 6300 + 221 * v3), 0);
}
