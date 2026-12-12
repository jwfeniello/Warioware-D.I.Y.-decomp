/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetOrCreateChannel_ProcessBufferRangeA main_0208e30c_usa_m2c_stackargs_sweep_sp2p4_natural
#define GetOrCreateChannel_ProcessBufferRangeB main_0208e378_usa_m2c_stackargs_sweep_sp2p4_natural
#define GetOrCreateChannel_SoundBufferCmd1F main_0208e3e4_usa_m2c_stackargs_sweep_sp2p4_natural
#define GetGlobal021d38f0 target_0208d774
#define SetChannelField14 target_0208daf4
#define ProcessBufferRange target_0208e61c
#define SetupSoundBufferCommand1F target_0208e644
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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
void * GetGlobal021d38f0(void);
void * target_0208dacc(u32);
void * target_0208e26c(u32, void *, void *, u32, s32 *);
void SetChannelField14(u32, void *);
void ProcessBufferRange(s32, s32, s32, u32);
void SetupSoundBufferCommand1F(s32, s32, s32, u32);

void * GetOrCreateChannel_ProcessBufferRangeA(u32 arg0, s32 *arg1, u8 arg2) {
    s32 *outgoing_0;
    void *var_r2;
    void *var_r4;

    var_r4 = target_0208dacc(arg0);
    if (var_r4 == NULL) {
        if (arg2 == 0) {
            var_r2 = NULL;
        } else {
            var_r2 = GetGlobal021d38f0();
        }
        outgoing_0 = arg1;
        var_r4 = target_0208e26c(arg0, ProcessBufferRange, var_r2, arg0, outgoing_0);
        if ((arg2 != 0) && (var_r4 != NULL)) {
            SetChannelField14(arg0, var_r4);
        }
    }
    return var_r4;
}

void * GetOrCreateChannel_ProcessBufferRangeB(u32 arg0, s32 *arg1, u8 arg2) {
    s32 *outgoing_0;
    void *var_r2;
    void *var_r4;

    var_r4 = target_0208dacc(arg0);
    if (var_r4 == NULL) {
        if (arg2 == 0) {
            var_r2 = NULL;
        } else {
            var_r2 = GetGlobal021d38f0();
        }
        outgoing_0 = arg1;
        var_r4 = target_0208e26c(arg0, ProcessBufferRange, var_r2, arg0, outgoing_0);
        if ((arg2 != 0) && (var_r4 != NULL)) {
            SetChannelField14(arg0, var_r4);
        }
    }
    return var_r4;
}

void * GetOrCreateChannel_SoundBufferCmd1F(u32 arg0, s32 *arg1, u8 arg2) {
    s32 *outgoing_0;
    void *var_r2;
    void *var_r4;

    var_r4 = target_0208dacc(arg0);
    if (var_r4 == NULL) {
        if (arg2 == 0) {
            var_r2 = NULL;
        } else {
            var_r2 = GetGlobal021d38f0();
        }
        outgoing_0 = arg1;
        var_r4 = target_0208e26c(arg0, SetupSoundBufferCommand1F, var_r2, arg0, outgoing_0);
        if ((arg2 != 0) && (var_r4 != NULL)) {
            SetChannelField14(arg0, var_r4);
        }
    }
    return var_r4;
}

