/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleScoreTouchRelease ov018_021e81d0_usa_menu_arguments
#define gMusicEditTrack target_021a2c48
#define SetWidgetPositionY target_0200f610
#define _s32_div_f target_020b3f68
#define StopSoundHandle_02005be0 target_02005be0
#define SetControlVisibility target_0200ea20
#define PlaySoundEditorOpenCloseSound target_021e9834
#define IsSoundSlotEnabled target_021ec084
#define PlaySoundEffect target_02005ba4
#define SetSpriteAnimationIndex target_0200aa2c
#define StartPanelScrollTracks target_021e01e4
#define CopySceneTrackRowToSave target_021e98dc
#define CopySelectedNotes target_021e9c48
#define RefreshScoreNoteSprites target_021ea7ec
#define UpdateSoundPanelSelectionFlag target_021eb4fc
#define RemoveDuplicateDrumNotes target_021eb550
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;

struct Data_StopSoundHandle_02005be0_arg0 {
    u8 padding_0[4];
    u8 field_4;
};
struct Data_SetSpriteAnimationIndex_arg0 {
    u8 padding_0[28];
    u32 field_1c;
    u8 padding_20[12];
    u32 field_2c;
    u8 padding_30[72];
    s16 field_78;
};
struct Data_SetControlVisibility_arg0 {
    u8 padding_0[32];
    u8 field_20;
    u8 field_21;
};
struct Data_func_ov018_021e01e4_arg0 {
    u8 padding_0[19352];
    u8 field_4b98;
    u8 padding_4b99[47];
    u32 field_4bc8;
    u32 field_4bcc;
    u8 padding_4bd0[312];
    u8 field_4d08;
    u8 padding_4d09[367];
    u8 field_4e78;
    u8 padding_4e79[157947];
    u32 field_2b774;
};
struct Data_func_ov018_021e81d0_arg0 {
    u8 padding_0[16344];
    u8 field_3fd8;
    u8 padding_3fd9[367];
    u8 field_4148;
    u8 padding_4149[367];
    u8 field_42b8;
    u8 padding_42b9[2260];
    u8 field_4b8d;
    u8 padding_4b8e[158646];
    u32 field_2b744;
    u8 padding_2b748[4];
    u32 field_2b74c;
    u8 padding_2b750[4];
    u32 field_2b754;
    u32 field_2b758;
    u8 padding_2b75c[20];
    u8 field_2b770;
    u8 field_2b771;
    u8 padding_2b772[2];
    u32 field_2b774;
    u8 padding_2b778[1928];
    u32 field_2bf00;
    u32 field_2bf04;
    u32 field_2bf08;
    u32 field_2bf0c;
    u32 field_2bf10;
    u32 field_2bf14;
    u32 field_2bf18;
    u32 field_2bf1c;
    u32 field_2bf20;
};
struct Data_func_ov018_021e9834_arg0 {
    u8 padding_0[178016];
    u8 field_2b760;
    u8 field_2b761;
};
struct Data_func_ov018_021e9c48_arg0 {
    u8 padding_0[177996];
    u32 field_2b74c;
    u8 padding_2b750[1968];
    u32 field_2bf00;
    u8 padding_2bf04[4];
    u32 field_2bf08;
};
struct Data_func_ov018_021ea7ec_arg0 {
    u8 padding_0[45000];
    s16 field_afc8;
    u16 field_afca;
    u8 padding_afcc[50476];
    u16 field_174f8;
    u16 field_174fa;
    u8 padding_174fc[82512];
    s32 field_2b74c;
};
struct Data_func_ov018_021eb4fc_arg0 {
    u8 padding_0[177988];
    u32 field_2b744;
    u8 padding_2b748[12];
    u32 field_2b754;
    u8 padding_2b758[17];
    u8 field_2b769;
};

extern s32 gMusicEditTrack;
s32 _s32_div_f(s32, s32);
s32 IsSoundSlotEnabled(void);
void PlaySoundEffect(void *, s32);
void StopSoundHandle_02005be0(struct Data_StopSoundHandle_02005be0_arg0 *, s32);
void SetSpriteAnimationIndex(struct Data_SetSpriteAnimationIndex_arg0 *, s16);
void SetControlVisibility(struct Data_SetControlVisibility_arg0 *, s32);
void SetWidgetPositionY(void *, s32);
void StartPanelScrollTracks(struct Data_func_ov018_021e01e4_arg0 *);
void PlaySoundEditorOpenCloseSound(struct Data_func_ov018_021e9834_arg0 *);
void CopySceneTrackRowToSave(void *);
void CopySelectedNotes(struct Data_func_ov018_021e9c48_arg0 *);
void RefreshScoreNoteSprites(struct Data_func_ov018_021ea7ec_arg0 *);
void target_021eac94(void *);
void UpdateSoundPanelSelectionFlag(struct Data_func_ov018_021eb4fc_arg0 *);
void RemoveDuplicateDrumNotes(s32, s32);

void HandleScoreTouchRelease(struct Data_func_ov018_021e81d0_arg0 *arg0) {
    s32 var_r1;
    s32 var_r5;
    u32 temp_r0;
    u32 temp_r0_2;

    if (IsSoundSlotEnabled() != 0) {
        return;
    }
    if (((u32) (arg0->field_4b8d << 0x19) >> 0x1F) != 0) {
        return;
    }
    arg0->field_2b771 = 0;
    temp_r0 = arg0->field_2b758;
    if (temp_r0 != 0) {
        SetControlVisibility((struct Data_SetControlVisibility_arg0 *) temp_r0, 1);
    }
    if (arg0->field_2b754 != -1U) {
        PlaySoundEditorOpenCloseSound((struct Data_func_ov018_021e9834_arg0 *) arg0);
        if (gMusicEditTrack == 4) {
            var_r5 = 0;
            do {
                RemoveDuplicateDrumNotes((s32) arg0, var_r5);
                var_r5 += 1;
            } while (var_r5 < 0x20);
            RefreshScoreNoteSprites((struct Data_func_ov018_021ea7ec_arg0 *) arg0);
        }
        target_021eac94(arg0);
        arg0->field_2b754 = -1U;
    }
    if (arg0->field_2b770 != 0) {
        PlaySoundEditorOpenCloseSound((struct Data_func_ov018_021e9834_arg0 *) arg0);
        arg0->field_2b770 = 0;
    }
    UpdateSoundPanelSelectionFlag((struct Data_func_ov018_021eb4fc_arg0 *) arg0);
    arg0->field_2b758 = 0;
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *) (&arg0->padding_0[0x19C] + 0x21C00), 0);
    StopSoundHandle_02005be0((struct Data_StopSoundHandle_02005be0_arg0 *) (&arg0->padding_0[0x84] + 0x23400), 0);
    temp_r0_2 = arg0->field_2b744;
    switch (temp_r0_2) {
    case 1:
        CopySceneTrackRowToSave(arg0);
        CopySelectedNotes((struct Data_func_ov018_021e9c48_arg0 *) arg0);
        arg0->field_2b774 = 1;
        StartPanelScrollTracks((struct Data_func_ov018_021e01e4_arg0 *) arg0);
        if (gMusicEditTrack == 4) {
            SetSpriteAnimationIndex((struct Data_SetSpriteAnimationIndex_arg0 *) (&arg0->padding_0[0x1F4] + 0x5000), (s16) ((gMusicEditTrack * 3) + 0x116));
        }
        if ((arg0->field_2bf10 == 0) && (arg0->field_2bf14 == 0)) {
            SetWidgetPositionY(&arg0->padding_0[0x3AC] + 0x3C00, 0x20);
            SetWidgetPositionY(&arg0->padding_0[0x11C] + 0x4000, 0x20);
            SetWidgetPositionY(&arg0->padding_0[0x28C] + 0x4000, 0x20);
            arg0->field_3fd8 = (arg0->field_3fd8 & ~1) | 1;
            arg0->field_42b8 = (arg0->field_42b8 & ~1) | 1;
            arg0->field_4148 &= ~1;
        }
        arg0->field_2bf18 = (u32) gMusicEditTrack;
        arg0->field_2bf1c = arg0->field_2b74c + _s32_div_f((s32) arg0->field_2bf00, 0xC);
        arg0->field_2bf20 = arg0->field_2b74c + _s32_div_f((s32) arg0->field_2bf08, 0xC);
        
    case 3:
        arg0->field_2b744 = 2;
        arg0->field_2bf00 += arg0->field_2bf10;
        arg0->field_2bf08 += arg0->field_2bf10;
        arg0->field_2bf04 += arg0->field_2bf14;
        arg0->field_2bf0c += arg0->field_2bf14;
        arg0->field_2bf10 = 0;
        arg0->field_2bf14 = 0;
        StopSoundHandle_02005be0((struct Data_StopSoundHandle_02005be0_arg0 *) (&arg0->padding_0[0x84] + 0x23400), 0);
        if (arg0->field_2b744 == 3) {
            var_r1 = 0x33;
        } else {
            var_r1 = 0x30;
        }
        PlaySoundEffect(&arg0->padding_0[0x7C] + 0x23400, var_r1);
        return;
    }
}
