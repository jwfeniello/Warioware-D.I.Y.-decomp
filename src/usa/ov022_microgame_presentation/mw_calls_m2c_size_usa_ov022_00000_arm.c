/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitTileBuffersAndTilemaps ov022_021eb314_usa_m2c
#define ShowSlotControlsByCount ov022_021e9dbc_usa_m2c
#define SetModeAndHideControls ov022_021ea678_usa_m2c
#define HideControlsAndSetSprite ov022_021ea5a0_usa_m2c
#define SetControlVisibility target_0200ea20
#define StartControlMotion target_021eb36c
#define ReleaseImageBuffer target_01ff8364
#define PlaySoundIfEnabled target_02005b84
#define ReleaseTileBuffer target_02008dec
#define gPlayMaxLives target_021a2c44
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

 ReleaseImageBuffer();
 PlaySoundIfEnabled();
 ReleaseTileBuffer();
 SetControlVisibility();
 StartControlMotion();
extern s32 gPlayMaxLives;

void InitTileBuffersAndTilemaps(s32 arg0) {
    s32 var_r6;
    s32 var_r7;

    var_r7 = 0;
    do {
        ReleaseImageBuffer((var_r7 * 0x28) + (arg0 + 0x4230C));
        var_r7 += 1;
    } while (var_r7 < 0xB);
    var_r6 = 0;
    do {
        ReleaseTileBuffer((var_r6 * 0x14) + (arg0 + 0x424EC));
        var_r6 += 1;
    } while (var_r6 < 0xB);
}

void ShowSlotControlsByCount(s32 arg0) {
    s32 var_r1;
    s32 var_r4;

    var_r4 = 0;
    do {
        if (var_r4 < (s32) gPlayMaxLives) {
            var_r1 = 1;
        } else {
            var_r1 = 0;
        }
        SetControlVisibility((void *) ((var_r4 * 0x170) + (arg0 + 0x43184)), var_r1);
        var_r4 += 1;
    } while (var_r4 < 4);
}

void SetModeAndHideControls(s32 arg0) {
    s32 var_r7;

    StartControlMotion(arg0, 3);
    var_r7 = 0;
    do {
        SetControlVisibility((void *) ((var_r7 * 0x170) + (arg0 + 0x43744)), 0);
        var_r7 += 1;
    } while (var_r7 < 4);
}

void HideControlsAndSetSprite(s32 arg0) {
    s32 var_r7;

    StartControlMotion(arg0, 4);
    var_r7 = 0;
    do {
        SetControlVisibility((void *) ((var_r7 * 0x170) + (arg0 + 0x43744)), 0);
        var_r7 += 1;
    } while (var_r7 < 4);
    PlaySoundIfEnabled(arg0 + 0x411C8, 0x1B9);
}

