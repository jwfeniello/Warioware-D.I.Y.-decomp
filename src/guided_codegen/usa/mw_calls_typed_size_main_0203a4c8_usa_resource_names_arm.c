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
extern int target_01ff8024();
extern int target_020011ec();
extern unsigned long long target_020b4174();
extern signed char * target_0200c3cc();
extern u8 target_01ffe200[];
extern u8 target_021a2760[];
extern void target_0200c2e0();
extern void target_0200c390();
extern void target_020a8c44();
extern void target_020b68d0();


void main_0203a4c8_usa_resource_names(char *destination)
{
  int randomValue;
  int entryIndex;
  unsigned char *text;
  int character;
  int characterBytes;
  int offset;
  char byte;
  char buffer[36];

  target_0200c2e0((void *)target_021a2760, 29);
  randomValue = target_01ff8024((void *)target_01ffe200);
  entryIndex = (int)(target_020b4174(randomValue, 100) >> 32);
  text = (unsigned char *)target_0200c3cc((void *)target_021a2760, entryIndex + 0x1d0000);
  target_020b68d0(buffer, 36);
  for (character = 0; character < 12; ++character)
  {
    characterBytes = target_020011ec(text);
    if (characterBytes == 0)
      break;
    for (offset = 0; offset < characterBytes; ++offset)
    {
      byte = *text++;
      buffer[3 * character + offset] = byte;
    }
  }
  target_020a8c44(destination, buffer, 36);
  target_0200c390((void *)target_021a2760, 29);
}
