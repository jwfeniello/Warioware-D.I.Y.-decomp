/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartSoundChannel main_0208c71c_usa_context
#define StopIfActive main_0208cb70_usa_context
#define SendSoundCommand2 target_02095ec4
#define SendSoundCommand9 target_02095fac
#define GetSoundStatusLocked target_0209681c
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


 target_0208c834();
 target_0208cbf8();
 SendSoundCommand2();
 SendSoundCommand9();
extern s32 GetSoundStatusLocked();

void StartSoundChannel(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 temp_r2;
    void *temp_r4;

    temp_r4 = M2C_FIELD(arg0, void **, 4);
    SendSoundCommand2((s32) M2C_FIELD(arg0, u8 *, 0x3C), arg1, arg2, arg3);
    temp_r2 = M2C_FIELD(temp_r4, s32 *, 0x1C);
    if (temp_r2 != 0) {
        SendSoundCommand9((s32) M2C_FIELD(arg0, u8 *, 0x3C), 0xFFFF, temp_r2);
    }
    target_0208c834(arg0);
    M2C_FIELD(arg0, s32 *, 0x30) = GetSoundStatusLocked();
    M2C_FIELD(arg0, s8 *, 0x2F) = 1;
    M2C_FIELD(arg0, s8 *, 0x2C) = 1;
}

void StopIfActive(void *arg0) {
    if (((s32) (M2C_FIELD(arg0, s32 *, 0x24) << 0x1F) >> 0x1F) == 0) {
        return;
    }
    target_0208cbf8((s32 **) arg0);
}

