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
extern int ** target_02012908();
extern int target_02005b70();
extern int target_020060e8();
extern int target_0200cd04();
extern int target_0203465c();
extern int target_020346b8();
extern int target_0208dea0();
extern int target_0208e9f8();
extern int target_020b3f68();
extern int target_021de508();
extern int target_021de824();
extern int target_021e023c();
extern int target_021e039c();
extern int target_021e1174();
extern unsigned short * target_020059b4();
extern unsigned short target_02034698();
extern unsigned short target_0208fa18();
extern void * target_02035084();
extern void * target_0203553c();
extern void * target_021de7ac();
extern void * target_021de98c();
extern void target_0200138c();
extern void target_0200274c();
extern void target_02002878();
extern void target_02005ba4();
extern void target_020061c8();
extern void target_0200a90c();
extern void target_0200d814();
extern void target_0200ea20();
extern void target_0200f084();
extern void target_02011960();
extern void target_02012198();
extern void target_020346e8();
extern void target_0203566c();
extern void target_02035ad4();
extern void target_02037bd4();
extern void target_0208c368();
extern void target_0208c3b0();
extern void target_0208c3d0();
extern void target_0208c3f0();
extern void target_0208dd2c();
extern void target_020b6020();
extern void target_021deb74();
extern void target_021debac();
extern void target_021decb4();
extern void target_021dece0();
extern void target_021df880();
extern void target_021e0fd8();
extern void target_021e1030();
extern void target_021e1204();
extern void target_021e1310();


struct SharedState {
    unsigned char padding[0xB2C];
    unsigned char *entry;
};
extern struct SharedState target_021cad24;

int ov027_021e1174_usa_global_field(int a1, int a2)
{
  return 120 * target_020b3f68(30720 * a2 / 2048, 10 * target_021cad24.entry[0x101] + 60);
}
