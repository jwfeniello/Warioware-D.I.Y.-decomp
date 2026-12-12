/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SaveRecordAndUpdateControls main_020400f8_usa_layout
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define ClearAndInitRecord_0203029c target_0203029c
#define CallClearAndInitTrackData target_02031fa4
#define ClearBuffer3800_02032160 target_02032160
#define SaveData target_020401b0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern s32 target_021a5d24;
void SetSpriteAnimationIndex(void *, s16);
void SetControlVisibility(void *, s32);
void ClearAndInitRecord_0203029c(s32);
void CallClearAndInitTrackData(M2C_UNK *);
void ClearBuffer3800_02032160(void *);
void SaveData(void *);

void SaveRecordAndUpdateControls(void *arg0) {
    struct ObjectFields {
        u8 reserved_0[232];
        u8 field_e8;
        u8 reserved_e9[38331];
        u8 field_96a4;
        u8 reserved_96a5[735];
        s32 field_9984;
        u8 reserved_9988[16];
        s32 field_9998;
    };

    s32 temp_r0;
    s32 temp_r3;
    s32 var_r4;

    SaveData(arg0);
    var_r4 = 0;
    do {
        temp_r3 = var_r4 * 0x174;
        if ((((struct ObjectFields *)arg0)->field_9998 * 0x12) == M2C_FIELD((arg0 + temp_r3), u8 *, 0x1A4)) {
            SetSpriteAnimationIndex(((u8 *)&((struct ObjectFields *)arg0)->field_e8) + temp_r3 + 0xC8, -1);
        }
        var_r4 += 1;
    } while (var_r4 < 0x5B);
    SetControlVisibility(((u8 *)&((struct ObjectFields *)arg0)->field_96a4), 0);
    temp_r0 = ((struct ObjectFields *)arg0)->field_9984;
    switch (temp_r0) {
    case 0:
        ClearAndInitRecord_0203029c((s32) &target_021a5d24);
        return;
    case 1:
        CallClearAndInitTrackData(&target_021a5d24);
        return;
    case 2:
        ClearBuffer3800_02032160(&target_021a5d24);
        return;
    }
}

