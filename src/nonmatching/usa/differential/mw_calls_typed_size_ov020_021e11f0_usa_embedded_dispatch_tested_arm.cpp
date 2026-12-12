/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetSpriteShapeSizeIndex target_02007eb0
#define SetupSpriteWithResource target_02007a40
#define SetControlVisibility target_0200ea20
#define _s32_div_f target_020b3f68
#define WakeThreadLocked target_020934dc
#define CopyTilesWithDefault target_01ff87cc
#define ApplySpriteIfEnabled target_02005b84
#define SetSceneLayerParams target_02008ddc
#define FillTilemapRange target_02008e20
#define LoadTileResourceAt target_02008fac
#define AttachChildToVector_02010eb0 target_02010eb0
#define OS_CreateThread target_02093140
#define WakeThreadIfNotDone target_020933e0
#define OS_IsThreadTerminated target_02093410
#define HasCurrentRoundEntryValue target_021e1980
#define GetSceneRoundValue target_021e4c80
#define GetMenuEntryStatus target_0202a48c
#define CallChildVirtual24 target_01ffae74
#define PlaySoundEffectAlt target_02005bb0
#define ReloadSlotSound target_02006014
#define SetSpriteAnimationIndex target_0200aa2c
#define SetMenuEntryStatus target_0202a478
#define SetDailyRecordEntry target_0202a688
#define ProcessField116C target_020343f4
#define LoadSceneGraphicsData target_02034408
#define SetSceneTrackPitch target_021e41c4
#define LoadRoundSceneData target_021e490c
#define CallWithStoredByte_021e7a94 target_021e7a94
#define IsMicrogameTimeUp target_01ffd2b8
#define IsSequenceBeatMinus13 target_01ffdd64
#define IsSequenceBeatMinus9 target_01ffddbc
#define IsSequenceBeatMinus5 target_01ffde14
#define LoadSoundDataWhenIdle target_02005fb0
#define LinearInterpolate target_0200c4b8
#define ReadSceneScrollInput target_021e4870
#define IsSpecialRoundMode target_021e4d1c
#define ShouldFinishRound target_021e4fc8
#define GetMessageString target_0200c3cc
#define CopyBufferRange target_01ff87e8
#define UpdateMicrogameInputAndSimulation target_01ffae8c
#define SetSceneDirtyFlag target_020022b0
#define FreeHeapLocked target_0200274c
#define PlaySoundEffect target_02005ba4
#define LoadPaletteResourceAt target_02007a24
#define ScalePaletteColors target_02007d10
#define LoadObjPaletteSlot target_020086c4
#define SetupBgWithResource target_02008fc8
#define SetWidgetSpritePriority target_0200a90c
#define UpdateAnimationTimer target_0200d814
#define RestartControlAnimation target_0200f274
#define AttachSpriteWidgetToVector target_020114b0
#define SetWidgetListVisibility target_020116a4
#define SetSpriteAnimParams target_020118bc
#define ShowControlWithParams target_02012198
#define BuildTextGlyphs target_020123a0
#define CommitSaveWithWorkerSync target_0202c25c
#define ActivateButtonAndPlaySound target_02037bd4
#define ReleaseHandle_0208c230 target_0208c230
#define sprintf target_020ab084
#define MemClear target_020b68d0
#define SetSceneTimerFields target_021e089c
#define ResetScenePosition target_021e32a8
#define SetupSceneObjects target_021e32fc
#define StartSceneRound target_021e3cc0
#define ResetNextScenePosition target_021e3fbc
#define ResetConditionalScenePosition target_021e4034
#define UpdatePaletteCycleAnimation target_021e45ac
#define InsertRoundScore target_021e4794
#define ResetRecordBuffer_021e4e04 target_021e4e04
#define SelectNextRoundEntry target_021e4e28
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
extern M2C_UNK *target_021a2c54;
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_021a0a78;
extern M2C_UNK target_021a0a84;
extern M2C_UNK target_021a0a90;
extern M2C_UNK target_021a0af8;
extern M2C_UNK target_021a0b0c;
extern M2C_UNK target_021a0b20;
extern M2C_UNK target_021a0b48;
extern M2C_UNK target_021a0b5c;
extern M2C_UNK target_021a2b3c;
extern M2C_UNK target_021a57a6;
extern M2C_UNK target_021a5d24;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_021e77e0;
extern s32 target_020c0b70;
extern s32 target_020c97d8;
extern s32 target_020ca010;
extern s32 target_021a0a6c;
extern s32 target_021a0ad0;
extern s32 target_021a2760;
extern s32 target_021a2c44;
extern s32 target_021a2d24;
extern s32 target_021e790c;
extern s32 CallWithStoredByte_021e7a94;
extern s32 target_021e8074;
extern u32 target_021a2c38;
extern u32 target_021a2c78;
extern u32 target_021a2c80;
extern "C" u64 target_020b3f68_pair(...);
extern void *target_021a2c6c;
extern "C" s32 IsMicrogameTimeUp(...);
extern "C" s32 IsSequenceBeatMinus13(...);
extern "C" s32 IsSequenceBeatMinus9(...);
extern "C" s32 IsSequenceBeatMinus5(...);
extern "C" s32 LoadSoundDataWhenIdle(...);
extern "C" s32 GetSpriteShapeSizeIndex(...);
extern "C" s32 LinearInterpolate(...);
extern "C" s32 OS_CreateThread(...);
extern "C" s32 WakeThreadIfNotDone(...);
extern "C" s32 OS_IsThreadTerminated(...);
extern "C" s32 WakeThreadLocked(...);
extern "C" s32 _s32_div_f(...);
extern "C" s32 HasCurrentRoundEntryValue(...);
extern "C" s32 ReadSceneScrollInput(...);
extern "C" s32 GetSceneRoundValue(...);
extern "C" s32 IsSpecialRoundMode(...);
extern "C" s32 ShouldFinishRound(...);
extern "C" s8 * GetMessageString(...);
extern "C" u8 GetMenuEntryStatus(...);
extern "C" void CopyTilesWithDefault(...);
extern "C" void CopyBufferRange(...);
extern "C" void CallChildVirtual24(...);
extern "C" void UpdateMicrogameInputAndSimulation(...);
extern "C" void SetSceneDirtyFlag(...);
extern "C" void FreeHeapLocked(...);
extern "C" void ApplySpriteIfEnabled(...);
extern "C" void PlaySoundEffect(...);
extern "C" void PlaySoundEffectAlt(...);
extern "C" void ReloadSlotSound(...);
extern "C" void LoadPaletteResourceAt(...);
extern "C" void SetupSpriteWithResource(...);
extern "C" void ScalePaletteColors(...);
extern "C" void LoadObjPaletteSlot(...);
extern "C" void SetSceneLayerParams(...);
extern "C" void FillTilemapRange(...);
extern "C" void LoadTileResourceAt(...);
extern "C" void SetupBgWithResource(...);
extern "C" void SetWidgetSpritePriority(...);
extern "C" void SetSpriteAnimationIndex(...);
extern "C" void UpdateAnimationTimer(...);
extern "C" void SetControlVisibility(...);
extern "C" void RestartControlAnimation(...);
extern "C" void AttachChildToVector_02010eb0(...);
extern "C" void AttachSpriteWidgetToVector(...);
extern "C" void SetWidgetListVisibility(...);
extern "C" void SetSpriteAnimParams(...);
extern "C" void ShowControlWithParams(...);
extern "C" void BuildTextGlyphs(...);
extern "C" void SetMenuEntryStatus(...);
extern "C" void SetDailyRecordEntry(...);
extern "C" void CommitSaveWithWorkerSync(...);
extern "C" void ProcessField116C(...);
extern "C" void LoadSceneGraphicsData(...);
extern "C" void ActivateButtonAndPlaySound(...);
extern "C" void ReleaseHandle_0208c230(...);
extern "C" void sprintf(...);
extern "C" void MemClear(...);
extern "C" void SetSceneTimerFields(...);
extern "C" void ResetScenePosition(...);
extern "C" void SetupSceneObjects(...);
extern "C" void StartSceneRound(...);
extern "C" void ResetNextScenePosition(...);
extern "C" void ResetConditionalScenePosition(...);
extern "C" void SetSceneTrackPitch(...);
extern "C" void UpdatePaletteCycleAnimation(...);
extern "C" void InsertRoundScore(...);
extern "C" void LoadRoundSceneData(...);
extern "C" void ResetRecordBuffer_021e4e04(...);
extern "C" void SelectNextRoundEntry(...);


struct MethodTable50 {
    virtual void reserved_0();
    virtual void reserved_1();
    virtual void reserved_2();
    virtual void reserved_3();
    virtual void reserved_4();
    virtual void reserved_5();
    virtual void reserved_6();
    virtual void reserved_7();
    virtual void reserved_8();
    virtual void reserved_9();
    virtual void reserved_10();
    virtual void reserved_11();
    virtual void reserved_12();
    virtual void reserved_13();
    virtual void reserved_14();
    virtual void reserved_15();
    virtual void reserved_16();
    virtual void reserved_17();
    virtual void reserved_18();
    virtual void reserved_19();
    virtual void reserved_20();
    virtual void reserved_21();
    virtual void reserved_22();
    virtual void reserved_23();
    virtual void reserved_24();
    virtual void reserved_25();
    virtual void reserved_26();
    virtual void reserved_27();
    virtual void reserved_28();
    virtual void reserved_29();
    virtual void reserved_30();
    virtual void reserved_31();
    virtual void reserved_32();
    virtual void reserved_33();
    virtual void reserved_34();
    virtual void reserved_35();
    virtual void reserved_36();
    virtual void reserved_37();
    virtual void reserved_38();
    virtual void reserved_39();
    virtual void reserved_40();
    virtual void reserved_41();
    virtual void reserved_42();
    virtual void reserved_43();
    virtual void reserved_44();
    virtual void reserved_45();
    virtual void reserved_46();
    virtual void reserved_47();
    virtual void reserved_48();
    virtual void reserved_49();
    virtual M2C_UNK invoke(...);
};
struct MethodTable16 {
    virtual void reserved_0();
    virtual void reserved_1();
    virtual void reserved_2();
    virtual void reserved_3();
    virtual void reserved_4();
    virtual void reserved_5();
    virtual void reserved_6();
    virtual void reserved_7();
    virtual void reserved_8();
    virtual void reserved_9();
    virtual void reserved_10();
    virtual void reserved_11();
    virtual void reserved_12();
    virtual void reserved_13();
    virtual void reserved_14();
    virtual void reserved_15();
    virtual M2C_UNK invoke(...);
};
struct MethodTable49 {
    virtual void reserved_0();
    virtual void reserved_1();
    virtual void reserved_2();
    virtual void reserved_3();
    virtual void reserved_4();
    virtual void reserved_5();
    virtual void reserved_6();
    virtual void reserved_7();
    virtual void reserved_8();
    virtual void reserved_9();
    virtual void reserved_10();
    virtual void reserved_11();
    virtual void reserved_12();
    virtual void reserved_13();
    virtual void reserved_14();
    virtual void reserved_15();
    virtual void reserved_16();
    virtual void reserved_17();
    virtual void reserved_18();
    virtual void reserved_19();
    virtual void reserved_20();
    virtual void reserved_21();
    virtual void reserved_22();
    virtual void reserved_23();
    virtual void reserved_24();
    virtual void reserved_25();
    virtual void reserved_26();
    virtual void reserved_27();
    virtual void reserved_28();
    virtual void reserved_29();
    virtual void reserved_30();
    virtual void reserved_31();
    virtual void reserved_32();
    virtual void reserved_33();
    virtual void reserved_34();
    virtual void reserved_35();
    virtual void reserved_36();
    virtual void reserved_37();
    virtual void reserved_38();
    virtual void reserved_39();
    virtual void reserved_40();
    virtual void reserved_41();
    virtual void reserved_42();
    virtual void reserved_43();
    virtual void reserved_44();
    virtual void reserved_45();
    virtual void reserved_46();
    virtual void reserved_47();
    virtual void reserved_48();
    virtual M2C_UNK invoke(...);
};
struct MethodTable48 {
    virtual void reserved_0();
    virtual void reserved_1();
    virtual void reserved_2();
    virtual void reserved_3();
    virtual void reserved_4();
    virtual void reserved_5();
    virtual void reserved_6();
    virtual void reserved_7();
    virtual void reserved_8();
    virtual void reserved_9();
    virtual void reserved_10();
    virtual void reserved_11();
    virtual void reserved_12();
    virtual void reserved_13();
    virtual void reserved_14();
    virtual void reserved_15();
    virtual void reserved_16();
    virtual void reserved_17();
    virtual void reserved_18();
    virtual void reserved_19();
    virtual void reserved_20();
    virtual void reserved_21();
    virtual void reserved_22();
    virtual void reserved_23();
    virtual void reserved_24();
    virtual void reserved_25();
    virtual void reserved_26();
    virtual void reserved_27();
    virtual void reserved_28();
    virtual void reserved_29();
    virtual void reserved_30();
    virtual void reserved_31();
    virtual void reserved_32();
    virtual void reserved_33();
    virtual void reserved_34();
    virtual void reserved_35();
    virtual void reserved_36();
    virtual void reserved_37();
    virtual void reserved_38();
    virtual void reserved_39();
    virtual void reserved_40();
    virtual void reserved_41();
    virtual void reserved_42();
    virtual void reserved_43();
    virtual void reserved_44();
    virtual void reserved_45();
    virtual void reserved_46();
    virtual void reserved_47();
    virtual M2C_UNK invoke(...);
};
struct MethodTable78 {
    virtual void reserved_0();
    virtual void reserved_1();
    virtual void reserved_2();
    virtual void reserved_3();
    virtual void reserved_4();
    virtual void reserved_5();
    virtual void reserved_6();
    virtual void reserved_7();
    virtual void reserved_8();
    virtual void reserved_9();
    virtual void reserved_10();
    virtual void reserved_11();
    virtual void reserved_12();
    virtual void reserved_13();
    virtual void reserved_14();
    virtual void reserved_15();
    virtual void reserved_16();
    virtual void reserved_17();
    virtual void reserved_18();
    virtual void reserved_19();
    virtual void reserved_20();
    virtual void reserved_21();
    virtual void reserved_22();
    virtual void reserved_23();
    virtual void reserved_24();
    virtual void reserved_25();
    virtual void reserved_26();
    virtual void reserved_27();
    virtual void reserved_28();
    virtual void reserved_29();
    virtual void reserved_30();
    virtual void reserved_31();
    virtual void reserved_32();
    virtual void reserved_33();
    virtual void reserved_34();
    virtual void reserved_35();
    virtual void reserved_36();
    virtual void reserved_37();
    virtual void reserved_38();
    virtual void reserved_39();
    virtual void reserved_40();
    virtual void reserved_41();
    virtual void reserved_42();
    virtual void reserved_43();
    virtual void reserved_44();
    virtual void reserved_45();
    virtual void reserved_46();
    virtual void reserved_47();
    virtual void reserved_48();
    virtual void reserved_49();
    virtual void reserved_50();
    virtual void reserved_51();
    virtual void reserved_52();
    virtual void reserved_53();
    virtual void reserved_54();
    virtual void reserved_55();
    virtual void reserved_56();
    virtual void reserved_57();
    virtual void reserved_58();
    virtual void reserved_59();
    virtual void reserved_60();
    virtual void reserved_61();
    virtual void reserved_62();
    virtual void reserved_63();
    virtual void reserved_64();
    virtual void reserved_65();
    virtual void reserved_66();
    virtual void reserved_67();
    virtual void reserved_68();
    virtual void reserved_69();
    virtual void reserved_70();
    virtual void reserved_71();
    virtual void reserved_72();
    virtual void reserved_73();
    virtual void reserved_74();
    virtual void reserved_75();
    virtual void reserved_76();
    virtual void reserved_77();
    virtual M2C_UNK invoke(...);
};
extern "C" void ov020_021e11f0_usa_embedded_dispatch(void *arg0) {
    M2C_UNK outgoing_c;
    M2C_UNK outgoing_8;
    s32 outgoing_4;
    s32 outgoing_0;
    s16 var_r1;
    s32 temp_r0;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r0_5;
    s32 temp_r0_6;
    s32 temp_r1;
    s32 temp_r1_2;
    s32 temp_r1_3;
    s32 temp_r2;
    s32 temp_r2_2;
    s32 temp_r3;
    s32 temp_r4;
    s32 temp_r4_2;
    s32 temp_r4_4;
    s32 temp_r5;
    s32 temp_r5_3;
    s32 var_r1_2;
    s32 var_r3;
    s32 var_r7;
    s32 var_r8;
    u8 temp_ip;
    u8 temp_r4_3;
    u8 temp_r5_2;
    void *temp_r0_2;

    if (M2C_FIELD(arg0, u8 *, 0x411D8) != 0) {
        ((MethodTable78 *)(arg0))->invoke();
        return;
    }
    M2C_FIELD(arg0, s32 *, 0x411E8) = (s32) M2C_FIELD(arg0, s32 *, 0x411E4);
    M2C_FIELD(arg0, s32 *, 0x411E4) = (s32) (M2C_FIELD(arg0, s32 *, 0x411E4) + _s32_div_f(target_020c0b70 << 0xC, 0x78));
    if ((target_021a2c38 == 1) && (HasCurrentRoundEntryValue(&target_020c97d8) != 0)) {
        temp_r0 = M2C_FIELD(arg0, s32 *, 0x411E8);
        if (temp_r0 < 0xF000) {
            M2C_FIELD(arg0, s32 *, 0x411E4) = 0xF000;
        } else if (temp_r0 < 0x3C000) {
            M2C_FIELD(arg0, s32 *, 0x411E4) = 0x3C000;
        } else if (temp_r0 < 0x69000) {
            M2C_FIELD(arg0, s32 *, 0x411E4) = 0x69000;
        } else {
            M2C_FIELD(arg0, s32 *, 0x411E4) = 0x78000;
            PlaySoundEffectAlt(((u8 *)arg0) + 0x411C8, 0);
        }
    }
    temp_r4 = M2C_FIELD(arg0, s32 *, 0x411E4);
    ((MethodTable48 *)(arg0))->invoke(temp_r4);
    if (GetSceneRoundValue() != 0) {
        var_r8 = 0;
        do {
            temp_r1 = (((s32) (temp_r4 + ((u32) (temp_r4 >> 0xB) >> 0x14)) >> 0xC) - 0x1E) - (var_r8 * 0xA);
            temp_r2 = var_r8 * 0x174;
            temp_r1_2 = _s32_div_f(temp_r1 * temp_r1, 0xA) + 0x38;
            temp_r0_2 = ((u8 *)arg0) + 0xBE04 + temp_r2;
            temp_ip = M2C_FIELD(temp_r0_2, u8 *, 0x40);
            if (temp_r1_2 <= 0x6E) {
                var_r3 = 1;
            } else {
                var_r3 = 0;
            }
            var_r8 += 1;
            M2C_FIELD(temp_r0_2, s8 *, 0x40) = (s8) ((temp_ip & ~1) | (var_r3 & 1));
            M2C_FIELD((((u8 *)arg0) + temp_r2), s16 *, 0xBE1A) = (s16) temp_r1_2;
        } while (var_r8 < 8);
    }
    temp_r1_3 = M2C_FIELD(arg0, s32 *, 0x411E8);
    if ((temp_r1_3 < 0xF000) && ((s32) M2C_FIELD(arg0, s32 *, 0x411E4) >= 0xF000)) {
        ((MethodTable49 *)(arg0))->invoke();
        ((MethodTable16 *)(((u8 *)(arg0) + 0x2704)))->invoke(((u8 *)arg0) + 0xC9A4);
        ((MethodTable16 *)(((u8 *)(arg0) + 0x2704)))->invoke(((u8 *)arg0) + 0xCA80);
        switch (target_021a2c38) {
        default:
            break;
        case 0:
        case 1:
        case 3:
        case 6:
        case 7:
        case 11:
            target_021a2c54 = M2C_FIELD(&target_021cad24, M2C_UNK **, 0xB2C);
            break;
        case 2:
        case 10:
            target_021a2c54 = &target_021a5d24;
            break;
        case 8:
            target_021a2c54 = &target_021a5d24;
            break;
        case 9:
            target_021a2c54 = &target_021a5d24;
            break;
        case 4:
            target_021a2c54 = &target_021a5d24;
            break;
        }
        if ((target_021a2c38 == 2) && (target_021a2c78 == 1)) {
            ReloadSlotSound(&target_020ca010, (SECOND_REG(target_020b3f68_pair(M2C_FIELD(arg0, s32 *, 0x4120C), 0xD)) & 1) + 1);
        }
        outgoing_0 = 0x1000;
        outgoing_4 = 0x12;
        OS_CreateThread(((u8 *)arg0) + 0x4122C, (s32 *) LoadRoundSceneData, (s32) arg0, ((u8 *)arg0) + 0x422EC, outgoing_0, outgoing_4);
        WakeThreadLocked(((u8 *)arg0) + 0x4122C);
    } else if (((temp_r1_3 >= 0x3C000) || ((s32) M2C_FIELD(arg0, s32 *, 0x411E4) < 0x3C000)) && (temp_r1_3 < 0x69000) && ((s32) M2C_FIELD(arg0, s32 *, 0x411E4) >= 0x69000)) {
        if (OS_IsThreadTerminated(((u8 *)arg0) + 0x4122C) == 0) {
            WakeThreadLocked(((u8 *)arg0) + 0x4122C);
            WakeThreadIfNotDone(((u8 *)arg0) + 0x4122C);
        }
        AttachChildToVector_02010eb0(((u8 *)arg0) + 0x2704, ((u8 *)arg0) + 0xC9A4);
        AttachChildToVector_02010eb0(((u8 *)arg0) + 0x2704, ((u8 *)arg0) + 0xCA80);
        ProcessField116C(((u8 *)arg0) + 0x3F824);
        LoadSceneGraphicsData(((u8 *)arg0) + 0x3F824, 0x18);
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x411E4) >= 0x78000) {
        var_r7 = 0;
        do {
            SetControlVisibility((void *) ((var_r7 * 0x174) + (s32) (((u8 *)arg0) + 0xBE04)), 0);
            var_r7 += 1;
        } while (var_r7 < 8);
        M2C_FIELD(arg0, s8 *, 0xD665) = 0;
        if (M2C_FIELD(target_021a2c54, u8 *, 0xE605) == 1) {
            var_r1 = 2;
        } else {
            var_r1 = 1;
        }
        SetSpriteAnimationIndex(((u8 *)arg0) + 0x28A4, var_r1);
        M2C_FIELD(arg0, s32 *, 0x28D8) = _s32_div_f(target_020c0b70 << 0xC, 0x78);
        if (M2C_FIELD(arg0, u8 *, 0xD664) == 0) {
            var_r1_2 = 1;
        } else {
            var_r1_2 = 0;
        }
        SetControlVisibility(((u8 *)arg0) + 0x27DC, var_r1_2);
        temp_r3 = M2C_FIELD(&target_021e77e0, s32 *, 0x4C) - 0x70;
        M2C_FIELD(arg0, s32 *, 0x2760) = (s32) M2C_FIELD(&target_021e77e0, s32 *, 0x48);
        outgoing_8 = M2C_FIELD(&target_021e77e0, s32 *, 0x48);
        outgoing_c = temp_r3;
        M2C_FIELD(arg0, s32 *, 0x2764) = temp_r3;
        SetControlVisibility(((u8 *)arg0) + 0xC9A4, 1, outgoing_8, outgoing_c);
        SetControlVisibility(((u8 *)arg0) + 0xCA80, 1);
        M2C_FIELD(&target_020c94f4, s32 *, 0x60) = 6;
        M2C_FIELD(&target_020c94f4, s32 *, 0x188) = 6;
        M2C_FIELD(&target_020c94f4, s32 *, 0x64) = 2;
        M2C_FIELD(&target_020c94f4, s32 *, 0x18C) = 2;
        M2C_FIELD(&target_020c94f4, s32 *, 0x6C) = 0;
        M2C_FIELD(&target_020c94f4, s32 *, 0x194) = 0;
        M2C_FIELD(&target_020c94f4, s32 *, 0x70) = 3;
        M2C_FIELD(&target_020c94f4, s32 *, 0x198) = 3;
        temp_r4_2 = M2C_FIELD(&target_020c94f4, s32 *, 0x10) | 1;
        M2C_FIELD(&target_020c94f4, s32 *, 0x10) = temp_r4_2;
        temp_r5 = M2C_FIELD(&target_020c94f4, s32 *, 0x138) | 1;
        M2C_FIELD(&target_020c94f4, s32 *, 0x138) = temp_r5;
        M2C_FIELD(&target_020c94f4, s32 *, 0x10) = (s32) (temp_r4_2 | 1);
        M2C_FIELD(&target_020c94f4, s32 *, 0x138) = (s32) (temp_r5 | 1);
        CopyTilesWithDefault(((u8 *)arg0) + 0x2508, 0x14, 0);
        CopyTilesWithDefault(((u8 *)arg0) + 0x2530, 0x24, 0);
        LoadTileResourceAt(&target_021a0ad0, 0, ((u8 *)arg0) + 0x25F0);
        LoadTileResourceAt(&target_021a0b20, 0, ((u8 *)arg0) + 0x2604);
        SetSceneLayerParams(&target_021a0b0c, 1, 0);
        SetSceneLayerParams(&target_021a0b5c, 1, 0);
        FillTilemapRange(&target_021a0b0c, 0U);
        FillTilemapRange(&target_021a0b5c, 0U);
        CallChildVirtual24(((u8 *)arg0) + 0xD640);
        temp_r4_3 = M2C_FIELD(target_021a2c54, u8 *, 0xA8);
        temp_r5_2 = M2C_FIELD(target_021a2c54, u8 *, 0xA9);
        temp_r0_3 = GetSpriteShapeSizeIndex(0x14);
        outgoing_0 = 0x12;
        SetupSpriteWithResource((void *) ((0xC * temp_r0_3) + (s32) &target_021a0a6c), 0x180, ((u8 *)arg0) + 0x25C0, temp_r5_2 << 5, outgoing_0);
        temp_r0_4 = GetSpriteShapeSizeIndex(0x14);
        outgoing_0 = 0xE;
        temp_r5_3 = temp_r4_3 * 0x10;
        SetupSpriteWithResource((void *) ((0xC * temp_r0_4) + (s32) &target_021a0a6c), 0x192, ((u8 *)arg0) + 0x25C0, (temp_r5_3 + 9) * 2, outgoing_0);
        temp_r0_5 = GetSpriteShapeSizeIndex(0x24);
        outgoing_0 = 0x20;
        SetupSpriteWithResource((void *) ((0xC * temp_r0_5) + (s32) &target_021a0a6c), 0x180, ((u8 *)arg0) + 0x25CC, temp_r4_3 << 5, outgoing_0);
        temp_r0_6 = GetSpriteShapeSizeIndex(0x28);
        outgoing_0 = 8;
        SetupSpriteWithResource((void *) ((0xC * temp_r0_6) + (s32) &target_021a0a6c), 0x1E2, ((u8 *)arg0) + 0x25D8, (temp_r5_3 + 1) * 2, outgoing_0);
        M2C_FIELD(arg0, s8 *, 0x409A8) = 1;
        if ((target_021a2c38 == 2) && (target_021a2c78 == 1)) {
            temp_r4_4 = SECOND_REG(target_020b3f68_pair(M2C_FIELD(arg0, s32 *, 0x4120C) - 1, 0xD)) * 4;
            ApplySpriteIfEnabled(((u8 *)arg0) + 0x411C8, temp_r4_4 + 0x182);
            ApplySpriteIfEnabled(((u8 *)arg0) + 0x411D0, temp_r4_4 + 0x20E);
            SetSceneTrackPitch(arg0);
            if (M2C_FIELD(arg0, u8 *, 0xD664) == 0) {
                M2C_FIELD(arg0, s8 *, 0x409A8) = 0;
            }
        }
        ((MethodTable50 *)(arg0))->invoke();
        if ((M2C_FIELD(arg0, s32 *, 0x411B8) == 1) && (GetMenuEntryStatus(&target_021a2d24, 0, M2C_FIELD(arg0, s32 *, 0x411BC)) == 3)) {
            SetMenuEntryStatus(&target_021a2d24, 0, M2C_FIELD(arg0, s32 *, 0x411BC), 1);
            M2C_FIELD(&target_021cad24, s8 *, 0xB08) = 1;
            temp_r2_2 = M2C_FIELD(arg0, s32 *, 0x411BC);
            if (temp_r2_2 < 0x5A) {
                SetDailyRecordEntry(&target_021a2d24, 0, temp_r2_2, (s16) M2C_FIELD(&target_021a2d24, u16 *, 0x26));
            }
        }
    }
}