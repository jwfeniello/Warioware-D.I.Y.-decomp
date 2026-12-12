/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetRecordScreenModeControls ov020_021e4354_usa_embedded_dispatch
#define SetControlVisibility target_0200ea20
#define ReleaseHandleAlt target_0208c2dc
#define PlaySoundEffect target_02005ba4
#define NNS_SndPlayerStopSeqByPlayerNo target_0208c240
#define WakeThreadIfNotDone target_020933e0
#define OS_IsThreadTerminated target_02093410
#define WakeThreadLocked target_020934dc
#define PlaySoundEffectAlt target_02005bb0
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

struct Data_SetControlVisibility_arg0 {
    u8 padding_0[32];
    u8 field_20;
    u8 field_21;
};
struct Data_WakeThreadIfNotDone_arg0 {
    u8 padding_0[100];
    u32 field_64;
};
struct Data_OS_IsThreadTerminated_arg0 {
    u8 padding_0[100];
    u32 field_64;
};
struct Data_WakeThreadLocked_arg0 {
    u8 padding_0[100];
    u32 field_64;
};
struct Data_func_ov020_021e4354_arg0_field0 {
    u8 padding_0[304];
    u32 field_130;
    u32 field_134;
};
struct Data_func_ov020_021e4354_arg0 {
    struct Data_func_ov020_021e4354_arg0_field0 * field_0;
    u8 padding_4[266708];
    u8 field_411d8;
    u8 padding_411d9[3];
    u32 field_411dc;
    u32 field_411e0;
};
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_021a0a6c;
extern M2C_UNK target_021a2b3c;
extern u32 target_021a2c38;
extern "C" s32 WakeThreadIfNotDone(struct Data_WakeThreadIfNotDone_arg0 *);
extern "C" s32 OS_IsThreadTerminated(struct Data_OS_IsThreadTerminated_arg0 *);
extern "C" s32 WakeThreadLocked(struct Data_WakeThreadLocked_arg0 *);
extern "C" void PlaySoundEffect(void *, s32);
extern "C" void PlaySoundEffectAlt(void *, s32);
extern "C" void SetControlVisibility(struct Data_SetControlVisibility_arg0 *, s32);
extern "C" void NNS_SndPlayerStopSeqByPlayerNo(s32, s32);
extern "C" void ReleaseHandleAlt(u32 *, s32);


struct CallTable76 { virtual int method0(); virtual int method1(); virtual int method2(); virtual int method3(); virtual int method4(); virtual int method5(); virtual int method6(); virtual int method7(); virtual int method8(); virtual int method9(); virtual int method10(); virtual int method11(); virtual int method12(); virtual int method13(); virtual int method14(); virtual int method15(); virtual int method16(); virtual int method17(); virtual int method18(); virtual int method19(); virtual int method20(); virtual int method21(); virtual int method22(); virtual int method23(); virtual int method24(); virtual int method25(); virtual int method26(); virtual int method27(); virtual int method28(); virtual int method29(); virtual int method30(); virtual int method31(); virtual int method32(); virtual int method33(); virtual int method34(); virtual int method35(); virtual int method36(); virtual int method37(); virtual int method38(); virtual int method39(); virtual int method40(); virtual int method41(); virtual int method42(); virtual int method43(); virtual int method44(); virtual int method45(); virtual int method46(); virtual int method47(); virtual int method48(); virtual int method49(); virtual int method50(); virtual int method51(); virtual int method52(); virtual int method53(); virtual int method54(); virtual int method55(); virtual int method56(); virtual int method57(); virtual int method58(); virtual int method59(); virtual int method60(); virtual int method61(); virtual int method62(); virtual int method63(); virtual int method64(); virtual int method65(); virtual int method66(); virtual int method67(); virtual int method68(); virtual int method69(); virtual int method70(); virtual int method71(); virtual int method72(); virtual int method73(); virtual int method74(); virtual int method75(); virtual int method76(); };
struct CallTable77 { virtual int method0(); virtual int method1(); virtual int method2(); virtual int method3(); virtual int method4(); virtual int method5(); virtual int method6(); virtual int method7(); virtual int method8(); virtual int method9(); virtual int method10(); virtual int method11(); virtual int method12(); virtual int method13(); virtual int method14(); virtual int method15(); virtual int method16(); virtual int method17(); virtual int method18(); virtual int method19(); virtual int method20(); virtual int method21(); virtual int method22(); virtual int method23(); virtual int method24(); virtual int method25(); virtual int method26(); virtual int method27(); virtual int method28(); virtual int method29(); virtual int method30(); virtual int method31(); virtual int method32(); virtual int method33(); virtual int method34(); virtual int method35(); virtual int method36(); virtual int method37(); virtual int method38(); virtual int method39(); virtual int method40(); virtual int method41(); virtual int method42(); virtual int method43(); virtual int method44(); virtual int method45(); virtual int method46(); virtual int method47(); virtual int method48(); virtual int method49(); virtual int method50(); virtual int method51(); virtual int method52(); virtual int method53(); virtual int method54(); virtual int method55(); virtual int method56(); virtual int method57(); virtual int method58(); virtual int method59(); virtual int method60(); virtual int method61(); virtual int method62(); virtual int method63(); virtual int method64(); virtual int method65(); virtual int method66(); virtual int method67(); virtual int method68(); virtual int method69(); virtual int method70(); virtual int method71(); virtual int method72(); virtual int method73(); virtual int method74(); virtual int method75(); virtual int method76(); virtual int method77(); };
extern "C" void SetRecordScreenModeControls(struct Data_func_ov020_021e4354_arg0 *arg0) {
    s32 var_r6;
    s32 var_r1;

    if (target_021a2c38 == 6) {
        return;
    }
    if (arg0->field_411d8 == 0) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    arg0->field_411d8 = var_r1;
    if (var_r1 & 0xFF) {
        if (OS_IsThreadTerminated((struct Data_OS_IsThreadTerminated_arg0 *) (&arg0->padding_4[0x228] + 0x41000)) == 0) {
            WakeThreadLocked((struct Data_WakeThreadLocked_arg0 *) (&arg0->padding_4[0x228] + 0x41000));
        }
        WakeThreadIfNotDone((struct Data_WakeThreadIfNotDone_arg0 *) (&arg0->padding_4[0x228] + 0x41000));
        SetControlVisibility((struct Data_SetControlVisibility_arg0 *) (&arg0->padding_4[0x28] + 0x2C00), 0);
        SetControlVisibility((struct Data_SetControlVisibility_arg0 *) (&arg0->padding_4[0x300] + 0x2400), 0);
        SetControlVisibility((struct Data_SetControlVisibility_arg0 *) (&arg0->padding_4[0x38] + 0x7000), 0);
        SetControlVisibility((struct Data_SetControlVisibility_arg0 *) (&arg0->padding_4[0x280] + 0x6400), 1);
        arg0->field_411dc = M2C_FIELD(&target_020c94f4, u32 *, 0x10);
        arg0->field_411e0 = M2C_FIELD(&target_020c94f4, u32 *, 0x138);
        M2C_FIELD(&target_020c94f4, u32 *, 0x10) = 0x10U;
        M2C_FIELD(&target_020c94f4, u32 *, 0x138) = 0x10U;
        PlaySoundEffectAlt(&arg0->padding_4[0x408F0], 0);
        var_r6 = 0;
        do {
            NNS_SndPlayerStopSeqByPlayerNo(var_r6 + 0xB, 0);
            var_r6 += 1;
        } while (var_r6 < 4);
        NNS_SndPlayerStopSeqByPlayerNo(0xF, 0);
        ReleaseHandleAlt((u32 *) (&arg0->padding_4[0x1C4] + 0x41000), 1);
        ReleaseHandleAlt((u32 *) (&arg0->padding_4[0x1CC] + 0x41000), 1);
        PlaySoundEffect(&arg0->padding_4[0x11BC] + 0x40000, 0x20);
        ((CallTable76 *)((u8 *)arg0 + 0x0))->method76();
        *M2C_FIELD(&target_021a0a6c, s16 **, 4) = 0;
        *M2C_FIELD(&target_021a0a6c, s16 **, 0x1C) = 0;
        M2C_FIELD(&target_021a2b3c, u8 *, 5) = (u8) (M2C_FIELD(&target_021a2b3c, u8 *, 5) & ~0x40);
        return;
    }
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *) (&arg0->padding_4[0x28] + 0x2C00), 1);
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *) (&arg0->padding_4[0x300] + 0x2400), 1);
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *) (&arg0->padding_4[0x38] + 0x7000), 1);
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *) (&arg0->padding_4[0x280] + 0x6400), 0);
    M2C_FIELD(&target_020c94f4, u32 *, 0x10) = (u32) arg0->field_411dc;
    M2C_FIELD(&target_020c94f4, u32 *, 0x138) = (u32) arg0->field_411e0;
    void * call_value_50_0 = (void *)(&arg0->padding_4[0x11BC] + 0x40000);
    ReleaseHandleAlt((u32 *) (&arg0->padding_4[0x1C4] + 0x41000), 0);
    ReleaseHandleAlt((u32 *) (&arg0->padding_4[0x1CC] + 0x41000), 0);
    PlaySoundEffect(call_value_50_0, 0x1F);
    ((CallTable77 *)((u8 *)arg0 + 0x0))->method77();
    *M2C_FIELD(&target_021a0a6c, s16 **, 4) = 0x7FFF;
    *M2C_FIELD(&target_021a0a6c, s16 **, 0x1C) = 0x7FFF;
    M2C_FIELD(&target_021a2b3c, u8 *, 5) = (u8) (M2C_FIELD(&target_021a2b3c, u8 *, 5) | 0x40);
}