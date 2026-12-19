/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OrbulonStage_UpdateRoundStart ov024_021ec170_usa_m2c_flowtables_sweep_sp2p4_loop24_s
#define OrbulonStage_UpdateWonOutro ov024_021ecd7c_usa_m2c_flowtables_sweep_sp2p4_loop24_s
#define OrbulonStage_UpdateBoss ov024_021ed8fc_usa_m2c_flowtables_sweep_sp2p4_loop24_s
#define SetSpriteAnimationIfChanged target_0200aa6c
#define GetOrbulonRocketAnimation target_021ef6ec
#define ScrollOrbulonSky target_021ef5f8
#define LinearInterpolate target_0200c4b8
#define SetOrbulonSubBg1 target_021ef180
#define SetOrbulonMainBg2 target_021ef200
#define SetOrbulonSubBg2 target_021ef2e0
#define SetOrbulonMainBg1 target_021ef100
#define SetOrbulonBoosterAnimations target_021ef7e8
#define InterpolateQuadratic target_0200c4e8
#define SetControlVisibility target_0200ea20
#define SetOrbulonBoosterY target_021ef77c
#define gOrbulonSmokeSinks target_021ef958
#define gOrbulonRoundScenery target_021efb10
#define OrbulonStage_UpdateRoundStart_data_021efb14 target_021efb14
#define OrbulonStage_UpdateRoundStart_data_021efb18 target_021efb18
#define OrbulonStage_UpdateRoundStart_data_021efb1c target_021efb1c
#define OrbulonStage_UpdateRoundStart_data_021efb20 target_021efb20
#define gOrbulonBossScenery target_021f0204
#define OrbulonStage_UpdateBoss_data_021f0208 target_021f0208
#define OrbulonStage_UpdateBoss_data_021f020c target_021f020c
#define OrbulonStage_UpdateBoss_data_021f0210 target_021f0210
#define OrbulonStage_UpdateBoss_data_021f0214 target_021f0214
#define InterpolateQuadraticOut target_0200c558
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

M2C_UNK SetSpriteAnimationIfChanged();
M2C_UNK SetControlVisibility();
M2C_UNK SetOrbulonSubBg1();
M2C_UNK SetOrbulonMainBg2();
M2C_UNK SetOrbulonSubBg2();
M2C_UNK ScrollOrbulonSky();
M2C_UNK SetOrbulonBoosterY();
M2C_UNK SetOrbulonBoosterAnimations();
extern M2C_UNK gOrbulonSmokeSinks;
extern M2C_UNK target_021ef95c;
extern M2C_UNK target_021ef960;
extern M2C_UNK target_021ef964;
extern M2C_UNK target_021ef968;
extern M2C_UNK gOrbulonRoundScenery;
extern M2C_UNK OrbulonStage_UpdateRoundStart_data_021efb14;
extern M2C_UNK OrbulonStage_UpdateRoundStart_data_021efb18;
extern M2C_UNK OrbulonStage_UpdateRoundStart_data_021efb1c;
extern M2C_UNK OrbulonStage_UpdateRoundStart_data_021efb20;
extern M2C_UNK gOrbulonBossScenery;
extern M2C_UNK OrbulonStage_UpdateBoss_data_021f0208;
extern M2C_UNK OrbulonStage_UpdateBoss_data_021f020c;
extern M2C_UNK OrbulonStage_UpdateBoss_data_021f0210;
extern M2C_UNK OrbulonStage_UpdateBoss_data_021f0214;
s16 GetOrbulonRocketAnimation();
s32 LinearInterpolate();
s32 InterpolateQuadratic();
s32 InterpolateQuadraticOut();
void SetOrbulonMainBg1();

void OrbulonStage_UpdateRoundStart(void *arg0, s32 arg1) {
    s32 temp_r4;
    s32 temp_r4_2;
    s32 temp_r5;
    s32 var_r3;

    temp_r4 = arg1 >> 0xC;
    if (temp_r4 < 0x3D) {
        M2C_FIELD(arg0, s32 *, 0x44748) = LinearInterpolate(temp_r4, 0, 0x3C, M2C_FIELD(arg0, s32 *, 0x4474C), M2C_FIELD(arg0, s32 *, 0x44750));
    }
    if (temp_r4 >= 0x5B) {
        SetSpriteAnimationIfChanged(arg0 + 0x43280, GetOrbulonRocketAnimation(arg0, M2C_FIELD(arg0, s32 *, 0x411F4), 6));
    } else if (temp_r4 >= 0x3D) {
        SetSpriteAnimationIfChanged(arg0 + 0x43280, GetOrbulonRocketAnimation(arg0, M2C_FIELD(arg0, s32 *, 0x411F4), 4));
    }
    var_r3 = 0;
    while (var_r3 < 0xE) {
        temp_r5 = var_r3 * 0x14;
        if (temp_r4 <= (s32) *(u32 *)((u8 *)&gOrbulonRoundScenery + (temp_r5))) {
            SetOrbulonMainBg1(arg0, *(u32 *)((u8 *)&OrbulonStage_UpdateRoundStart_data_021efb14 + (temp_r5)));
            temp_r4_2 = *(u32 *)((u8 *)&OrbulonStage_UpdateRoundStart_data_021efb18 + (temp_r5));
            SetOrbulonMainBg2(arg0, temp_r4_2);
            SetOrbulonSubBg1(arg0, *(u32 *)((u8 *)&OrbulonStage_UpdateRoundStart_data_021efb1c + (temp_r5)));
            SetOrbulonSubBg2(arg0, *(u32 *)((u8 *)&OrbulonStage_UpdateRoundStart_data_021efb20 + (temp_r5)));
            if (temp_r4_2 != 0) {
                ScrollOrbulonSky(arg0, 0);
                return;
            }
            ScrollOrbulonSky(arg0, 1);
            return;
        }
        var_r3 += 1;
    }
    return;
}

void OrbulonStage_UpdateWonOutro(void *arg0, s32 arg1) {
    s32 temp_r4;
    s32 temp_r5;
    s32 var_r3;

    temp_r4 = arg1 >> 0xC;
    if (temp_r4 >= 0x10) {
        SetSpriteAnimationIfChanged(arg0 + 0x43280, GetOrbulonRocketAnimation(arg0, M2C_FIELD(arg0, s32 *, 0x411F4), 6));
    } else if (temp_r4 >= 9) {
        SetSpriteAnimationIfChanged(arg0 + 0x43280, GetOrbulonRocketAnimation(arg0, M2C_FIELD(arg0, s32 *, 0x411F4), 1));
    }
    if (temp_r4 <= 0xF) {
        M2C_FIELD(arg0, s32 *, 0x44758) = LinearInterpolate(temp_r4, 0, 0xF, 0x280000, 0x1A0000);
    } else if (temp_r4 <= 0x2D) {
        SetOrbulonBoosterAnimations(arg0, 0x11, 9);
    } else {
        M2C_FIELD(arg0, s32 *, 0x44758) = InterpolateQuadratic(temp_r4, 0x2D, 0x69, 0x1A0000, -0x80000);
        SetOrbulonBoosterAnimations(arg0, 9, 9);
    }
    SetOrbulonBoosterY(arg0, (s32) M2C_FIELD(arg0, s32 *, 0x44758) >> 0xC);
    M2C_FIELD(arg0, s32 *, 0x44748) = LinearInterpolate(temp_r4, 1, 0x69, M2C_FIELD(arg0, s32 *, 0x4474C), M2C_FIELD(arg0, s32 *, 0x44750));
    var_r3 = 0;
    while (var_r3 < 4) {
        temp_r5 = var_r3 * 0x14;
        if (temp_r4 <= (s32) *(u32 *)((u8 *)&gOrbulonSmokeSinks + (temp_r5))) {
            SetOrbulonMainBg1(arg0, *(u32 *)((u8 *)&target_021ef95c + (temp_r5)));
            SetOrbulonMainBg2(arg0, *(u32 *)((u8 *)&target_021ef960 + (temp_r5)));
            SetOrbulonSubBg1(arg0, *(u32 *)((u8 *)&target_021ef964 + (temp_r5)));
            SetOrbulonSubBg2(arg0, *(u32 *)((u8 *)&target_021ef968 + (temp_r5)));
            ScrollOrbulonSky(arg0, 1);
            return;
        }
        var_r3 += 1;
    }
    return;
}

void OrbulonStage_UpdateBoss(void *arg0, s32 arg1) {
    s32 temp_r4;
    s32 temp_r5;
    s32 var_r3;

    temp_r4 = arg1 >> 0xC;
    if (temp_r4 >= 0xEA) {
        M2C_FIELD(arg0, s16 *, 0x4447C) = (s16) InterpolateQuadratic(temp_r4, 0xEA, 0xF0, 0x80, -0x80);
    } else if ((temp_r4 < 0x27) && (temp_r4 >= 0x1F)) {
        M2C_FIELD(arg0, s16 *, 0x4447C) = (s16) InterpolateQuadraticOut(temp_r4, 0x1F, 0x26, 0x180, 0x80);
        SetControlVisibility(arg0 + 0x44468, 1);
    }
    if (temp_r4 >= 0xE2) {
        SetSpriteAnimationIfChanged(arg0 + 0x43280, GetOrbulonRocketAnimation(arg0, M2C_FIELD(arg0, s32 *, 0x411F4), 0));
    }
    M2C_FIELD(arg0, s32 *, 0x44748) = LinearInterpolate(temp_r4, 0, 0xF0, M2C_FIELD(arg0, s32 *, 0x4474C), M2C_FIELD(arg0, s32 *, 0x44750));
    var_r3 = 0;
    while (var_r3 < 0x20) {
        temp_r5 = var_r3 * 0x14;
        if (temp_r4 <= (s32) *(u32 *)((u8 *)&gOrbulonBossScenery + (temp_r5))) {
            SetOrbulonMainBg1(arg0, *(u32 *)((u8 *)&OrbulonStage_UpdateBoss_data_021f0208 + (temp_r5)));
            SetOrbulonMainBg2(arg0, *(u32 *)((u8 *)&OrbulonStage_UpdateBoss_data_021f020c + (temp_r5)));
            SetOrbulonSubBg1(arg0, *(u32 *)((u8 *)&OrbulonStage_UpdateBoss_data_021f0210 + (temp_r5)));
            SetOrbulonSubBg2(arg0, *(u32 *)((u8 *)&OrbulonStage_UpdateBoss_data_021f0214 + (temp_r5)));
            ScrollOrbulonSky(arg0, 1);
            return;
        }
        var_r3 += 1;
    }
    return;
}

