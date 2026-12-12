/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateEditorListScroll ov019_021eb30c_usa_recovered_types
#define SetEntryAnimationIfChanged target_02011994
#define ClampInt_021e93b8 target_021e93b8
#define _s32_div_f target_020b3f68
#define ApplySpriteOnce target_02005bbc
#define StopSoundHandle_02005be0 target_02005be0
#define LoadEditorPanelTiles_Surface25A0 target_021f697c
#define LoadEditorPanelTiles_Surface25C8 target_021f69e8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

struct Data_ApplySpriteOnce_arg0 {
    u8 padding_0[4];
    u8 field_4;
};
struct Data_StopSoundHandle_02005be0_arg0 {
    u8 padding_0[4];
    u8 field_4;
};
struct Data_SetEntryAnimationIfChanged_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u8 padding_8[358];
    s16 field_16e;
};
struct Data_func_ov019_021eb30c_arg0 {
    u8 padding_0[88];
    u8 field_58;
    u8 padding_59[71633];
    u16 field_1182a;
    u8 padding_1182c[1140];
    u8 field_11ca0;
    u8 padding_11ca1[6320];
    u8 field_13551;
    u8 padding_13552[2207];
    u8 field_13df1;
    u8 padding_13df2[5760];
    u16 field_15472;
    u8 padding_15474[91108];
    u32 field_2b858;
    u32 field_2b85c;
    u32 field_2b860;
    u32 field_2b864;
    u32 field_2b868;
    u8 padding_2b86c[4];
    u32 field_2b870;
    u32 field_2b874;
};
struct Data_func_ov019_021eb30c_arg1 {
    u8 padding_0[32];
    u8 field_20;
};
struct Data_func_ov019_021f697c_arg0 {
    u8 padding_0[9636];
    u32 field_25a4;
    u32 field_25a8;
};
struct Data_func_ov019_021f69e8_arg0 {
    u8 padding_0[9676];
    u32 field_25cc;
    u32 field_25d0;
};

extern M2C_UNK target_020c975c;
s32 _s32_div_f(s32, s32);
void ApplySpriteOnce(struct Data_ApplySpriteOnce_arg0 *, s32);
void StopSoundHandle_02005be0(struct Data_StopSoundHandle_02005be0_arg0 *, s32);
void SetEntryAnimationIfChanged(struct Data_SetEntryAnimationIfChanged_arg0 *, s32, s32);
void ClampInt_021e93b8(s32 *, s32, s32);
void LoadEditorPanelTiles_Surface25A0(struct Data_func_ov019_021f697c_arg0 *, s32, s32, s32, s32);
void LoadEditorPanelTiles_Surface25C8(struct Data_func_ov019_021f69e8_arg0 *, s32, s32, s32, s32);

void UpdateEditorListScroll(struct Data_func_ov019_021eb30c_arg0 *arg0, struct Data_func_ov019_021eb30c_arg1 *arg1) {
    s32 outgoing_0;
    s32 sp4;
    s32 temp_r4;
    s32 var_r2;
    s32 var_r3;
    s32 var_r5;
    u32 temp_r0_2;
    u32 temp_r1;
    u32 temp_r1_2;
    u32 temp_r1_4;
    u32 temp_r2;
    u8 *temp_r0;
    void *temp_r1_3;

    if ((((u32) (arg0->field_11ca0 << 0x18) >> 0x1F) == 0) && (((u32) (arg0->field_58 << 0x18) >> 0x1F) == 0) && (((u32) (arg1->field_20 << 0x1C) >> 0x1F) != 0)) {
        temp_r4 = arg0->field_2b860 - (arg0->field_2b864 + arg0->field_2b868);
        if (temp_r4 > 0) {
            if ((((u32) (arg0->field_13df1 << 0x19) >> 0x1F) == 0) && (((u32) (arg0->field_13551 << 0x19) >> 0x1F) == 0)) {
                if (M2C_FIELD(&target_020c975c, u8 *, 0x78) != 0) {
                    var_r2 = M2C_FIELD(&target_020c975c, s32 *, 0);
                } else {
                    var_r2 = 0;
                }
                if (M2C_FIELD(&target_020c975c, u8 *, 0x78) != 0) {
                    var_r3 = M2C_FIELD(&target_020c975c, s32 *, 8);
                } else {
                    var_r3 = 0;
                }
                if ((var_r3 & 0x40) || (var_r3 & 0x400)) {
                    arg0->field_2b85c -= 1;
                }
                if ((var_r3 & 0x80) || (var_r3 & 2)) {
                    arg0->field_2b85c += 1;
                }
                temp_r0 = &arg0->padding_59[0x4D7];
                if (var_r2 & 0x4C2) {
                    SetEntryAnimationIfChanged((struct Data_SetEntryAnimationIfChanged_arg0 *) (&arg0->padding_59[0x4D7] + 0x13000), 0, 1);
                    SetEntryAnimationIfChanged((struct Data_SetEntryAnimationIfChanged_arg0 *) (&arg0->padding_59[0xD77] + 0x13000), 0, 1);
                } else {
                    SetEntryAnimationIfChanged((struct Data_SetEntryAnimationIfChanged_arg0 *) (&arg0->padding_59[0x4D7] + 0x13000), 0, 0);
                    SetEntryAnimationIfChanged((struct Data_SetEntryAnimationIfChanged_arg0 *) (&arg0->padding_59[0xD77] + 0x13000), 0, 0);
                }
            }
            ClampInt_021e93b8((s32 *) (&arg0->padding_59[3] + 0x2B800), 0, arg0->field_2b860 - (arg0->field_2b864 + arg0->field_2b868));
            if (arg0->field_2b858 == arg0->field_2b85c) {
                temp_r1 = arg0->field_2b874 - 1;
                arg0->field_2b874 = temp_r1;
                if (temp_r1 == 0) {
                    SetEntryAnimationIfChanged(((void *)arg0) + 0x14500, 0, 0);
                }
                StopSoundHandle_02005be0((struct Data_StopSoundHandle_02005be0_arg0 *) (&arg0->padding_59[0x987] + 0x2000), 0);
            }
            temp_r2 = arg0->field_2b85c;
            temp_r1_2 = arg0->field_2b858;
            if (temp_r1_2 != temp_r2) {
                sp4 = temp_r2 - temp_r1_2;
                ClampInt_021e93b8(&sp4, -1, 1);
                var_r5 = 0;
                arg0->field_2b858 += sp4;
                do {
                    s32 value = (s16) _s32_div_f(arg0->field_2b858 * arg0->field_2b870, temp_r4);
temp_r1_3 = (var_r5 * 0x170) + (s32) ((void *)arg0) + 0x12800;
M2C_FIELD(temp_r1_3, s16 *, 0x56) = value;
var_r5 += 1;
                } while (var_r5 <= 0xF);
                ClampInt_021e93b8((s32 *) (&arg0->padding_59[3] + 0x2B800), 0, arg0->field_2b860 - (arg0->field_2b864 + arg0->field_2b868));
                arg0->field_15472 = (0 - arg0->field_2b858) * 8;
                M2C_FIELD(arg0, s16 *, 0x215DA) = (s16) ((0 - arg0->field_2b858) * 8);
                arg0->field_1182a = (0 - arg0->field_2b858) * 8;
                M2C_FIELD(arg0, s16 *, 0x11A72) = (s16) ((0 - arg0->field_2b858) * 8);
                temp_r0_2 = arg0->field_2b864;
                if (temp_r0_2 != 0) {
                    outgoing_0 = temp_r0_2;
                    LoadEditorPanelTiles_Surface25C8((struct Data_func_ov019_021f69e8_arg0 *) arg0, 0x27, 1, (s32) arg0->field_2b858, outgoing_0);
                }
                temp_r1_4 = arg0->field_2b868;
                if (temp_r1_4 != 0) {
                    outgoing_0 = temp_r1_4;
                    LoadEditorPanelTiles_Surface25A0((struct Data_func_ov019_021f697c_arg0 *) arg0, 0x17, 1, arg0->field_2b858 + arg0->field_2b864, outgoing_0);
                }
                SetEntryAnimationIfChanged(((void *)arg0) + 0x14500, 0, 1);
                arg0->field_2b874 = 0x10;
                ApplySpriteOnce((struct Data_ApplySpriteOnce_arg0 *) (&arg0->padding_59[0x987] + 0x2000), 0xD3);
            }
        }
    }
}
