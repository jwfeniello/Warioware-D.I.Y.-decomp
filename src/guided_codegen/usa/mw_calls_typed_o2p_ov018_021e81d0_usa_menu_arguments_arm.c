/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleScoreTouchRelease ov018_021e81d0_usa_menu_arguments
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
#define GetTouchYRelative_021e6d90 target_021e6d90
#define FindAvailableSoundNoteRow target_021ec028
#define GetTouchHistoryEntry target_02005950
#define ApplySpriteOnce target_02005bbc
#define StartWidgetMotionDefault target_0200d75c
#define UpdateAnimationTimer target_0200d814
#define ShowControlWithParams target_02012198
#define AnimatePromptTextFromTable target_02037cf8
#define NNS_SndPlayerStopSeqByPlayerNo target_0208c240
#define MemCopyAsm target_020956d8
#define ClampInt_021de4e0 target_021de4e0
#define CopySoundTrackIcon target_021dee6c
#define UploadDrumPreviewTiles target_021def24
#define SwapBytes target_021e81bc
#define CopyTrackSettingsFromEditor target_021e973c
#define CopyTrackRowToScene2B9A9 target_021e977c
#define CopyTrackSettingsFromEditorAlt target_021e97b8
#define CopyTrackRowToScene2BABD target_021e97f8
#define PositionScrollWidget_021e9894 target_021e9894
#define BackupSongNoteData target_021e9918
#define ClearSelectedNoteRange target_021e9b68
#define PasteSelectedNotes target_021e9dac
#define RevertPendingScoreEdit target_021e9fbc
#define ShowTrackSelectionControls target_021ea1b8
#define DrawScoreGridTiles target_021ea40c
#define SetMusicSettingSpriteFrame107 target_021eae58
#define SetMusicSettingSpriteFrame10C target_021eaeac
#define SetMusicCursorPosition target_021eaf00
#define UpdateNoteSelectionHighlight_021eaf3c target_021eaf3c
#define UpdatePlayheadSprites target_021eb160
#define SetBarSpriteAndPosition target_021eb22c
#define PositionSoundPanelWidget target_021eb3a4
#define PlayMelodicTrackNote target_021eb994
#define PlayDrumTrackNote target_021ebb68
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

struct Data_GetTouchHistoryEntry_arg0 {
    u32 field_0;
    u8 padding_4[2064];
    u32 field_814;
    u8 padding_818[4];
    u32 field_81c;
    u32 field_820;
};
struct Data_ApplySpriteOnce_arg0 {
    u8 padding_0[4];
    u8 field_4;
};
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
struct Data_UpdateAnimationTimer_arg0 {
    u8 padding_0[36];
    u32 field_24;
};
struct Data_SetControlVisibility_arg0 {
    u8 padding_0[32];
    u8 field_20;
    u8 field_21;
};
struct Data_ShowControlWithParams_arg0 {
    u8 padding_0[12];
    u32 field_c;
    u8 padding_10[188];
    u32 field_cc;
    u32 field_d0;
    u32 field_d4;
    u8 field_d8;
};
struct Data_AnimatePromptTextFromTable_arg1_field4 {
    u8 padding_0[16];
    u32 field_10;
};
struct Data_AnimatePromptTextFromTable_arg1 {
    u8 padding_0[4];
    struct Data_AnimatePromptTextFromTable_arg1_field4 * field_4;
};
struct Data_func_ov018_021dee6c_arg0 {
    u8 padding_0[33384];
    u32 field_8268;
    u32 field_826c;
    u32 field_8270;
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
struct Data_func_ov018_021e6d90_arg0 {
    u8 padding_0[18];
    s16 field_12;
};
struct Data_func_ov018_021e77e4_arg0 {
    u8 padding_0[142312];
    u32 field_22be8;
    u32 field_22bec;
};
struct Data_func_ov018_021e7b4c_arg0 {
    u8 padding_0[9922];
    s16 field_26c2;
    u8 padding_26c4[9417];
    u8 field_4b8d;
    u8 padding_4b8e[158646];
    u32 field_2b744;
    u8 padding_2b748[4];
    u32 field_2b74c;
    u8 padding_2b750[4];
    u32 field_2b754;
    u32 field_2b758;
    u8 padding_2b75c[8];
    u32 field_2b764;
    u8 padding_2b768[1];
    u8 field_2b769;
    u8 padding_2b76a[6];
    u8 field_2b770;
    u8 padding_2b771[3];
    u32 field_2b774;
    u8 padding_2b778[1920];
    u32 field_2bef8;
    u32 field_2befc;
    s32 field_2bf00;
    s32 field_2bf04;
    s32 field_2bf08;
    s32 field_2bf0c;
    u32 field_2bf10;
    u32 field_2bf14;
    u32 field_2bf18;
};
struct Data_func_ov018_021e7b4c_arg1 {
    u8 padding_0[16];
    s16 field_10;
    u8 padding_12[12];
    u8 field_1e;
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
struct Data_func_ov018_021e8490_arg0 {
    u8 padding_0[9922];
    s16 field_26c2;
    u8 padding_26c4[9417];
    u8 field_4b8d;
    u8 padding_4b8e[158654];
    u32 field_2b74c;
    u8 padding_2b750[32];
    u8 field_2b770;
};
struct Data_func_ov018_021e8490_arg1 {
    u8 padding_0[16];
    s16 field_10;
    u8 padding_12[12];
    u8 field_1e;
};
struct Data_func_ov018_021e8754_arg0_field2b758 {
    u8 padding_0[22];
    u16 field_16;
    u8 padding_18[32];
    s16 field_38;
    s16 field_3a;
};
struct Data_func_ov018_021e8754_arg0 {
    u8 padding_0[9922];
    s16 field_26c2;
    u8 padding_26c4[9417];
    u8 field_4b8d;
    u8 padding_4b8e[158646];
    u32 field_2b744;
    u8 padding_2b748[4];
    u32 field_2b74c;
    u8 padding_2b750[4];
    u32 field_2b754;
    struct Data_func_ov018_021e8754_arg0_field2b758 * field_2b758;
    u8 padding_2b75c[8];
    u32 field_2b764;
    u8 padding_2b768[1936];
    s32 field_2bef8;
    u32 field_2befc;
    u32 field_2bf00;
    u32 field_2bf04;
    u32 field_2bf08;
    u8 padding_2bf0c[4];
    s32 field_2bf10;
    s32 field_2bf14;
};
struct Data_func_ov018_021e8754_arg1 {
    u8 padding_0[16];
    s16 field_10;
    u8 padding_12[12];
    u8 field_1e;
};
struct Data_func_ov018_021e8f2c_arg0 {
    u8 padding_0[178012];
    u32 field_2b75c;
};
struct Data_func_ov018_021e8f2c_arg1 {
    u8 padding_0[16];
    s16 field_10;
    u8 padding_12[12];
    u8 field_1e;
};
struct Data_func_ov018_021e9080_arg0 {
    u8 padding_0[148];
    u32 field_94;
    u32 field_98;
    u8 padding_9c[177840];
    s32 field_2b74c;
    u8 padding_2b750[4];
    s32 field_2b754;
    u32 field_2b758;
    u8 padding_2b75c[1984];
    u32 field_2bf1c;
    u32 field_2bf20;
};
struct Data_func_ov018_021e919c_arg0 {
    u8 padding_0[148];
    u32 field_94;
    u32 field_98;
    u8 padding_9c[177840];
    u32 field_2b74c;
    u8 padding_2b750[4];
    s32 field_2b754;
    u32 field_2b758;
    u8 padding_2b75c[1984];
    u32 field_2bf1c;
    u32 field_2bf20;
};
struct Data_func_ov018_021e95b0_arg0 {
    u8 padding_0[178017];
    u8 field_2b761;
};
struct Data_func_ov018_021e95b0_arg1 {
    u8 padding_0[164];
    u32 field_a4;
    u32 field_a8;
};
struct Data_func_ov018_021e9834_arg0 {
    u8 padding_0[178016];
    u8 field_2b760;
    u8 field_2b761;
};
struct Data_func_ov018_021e9894_arg0 {
    u8 padding_0[15976];
    u8 field_3e68;
};
struct Data_func_ov018_021e99a8_arg0 {
    u8 padding_0[177988];
    u32 field_2b744;
    u8 padding_2b748[4];
    u32 field_2b74c;
    u8 padding_2b750[1968];
    u32 field_2bf00;
    u8 padding_2bf04[4];
    u32 field_2bf08;
    u8 padding_2bf0c[4];
    u32 field_2bf10;
};
struct Data_func_ov018_021e9b68_arg0 {
    u8 padding_0[11642];
    s16 field_2d7a;
    u8 padding_2d7c[168348];
    s32 field_2bf18;
    u32 field_2bf1c;
    u32 field_2bf20;
};
struct Data_func_ov018_021e9c48_arg0 {
    u8 padding_0[177996];
    u32 field_2b74c;
    u8 padding_2b750[1968];
    u32 field_2bf00;
    u8 padding_2bf04[4];
    u32 field_2bf08;
};
struct Data_func_ov018_021e9dac_arg0 {
    u8 padding_0[177988];
    u32 field_2b744;
    u8 padding_2b748[4];
    u32 field_2b74c;
    u8 padding_2b750[1968];
    u32 field_2bf00;
    u32 field_2bf04;
    u32 field_2bf08;
    u8 padding_2bf0c[4];
    u32 field_2bf10;
    u32 field_2bf14;
};
struct Data_func_ov018_021e9fbc_arg0 {
    u8 padding_0[178018];
    u8 field_2b762;
};
struct Data_func_ov018_021ea1b8_arg0 {
    u8 padding_0[16344];
    u8 field_3fd8;
    u8 padding_3fd9[367];
    u8 field_4148;
    u8 padding_4149[367];
    u8 field_42b8;
    u8 padding_42b9[160937];
    u8 field_2b762;
    u8 padding_2b763[1973];
    u32 field_2bf18;
};
struct Data_func_ov018_021ea40c_arg0 {
    u8 padding_0[9922];
    s16 field_26c2;
    u8 padding_26c4[168072];
    u32 field_2b74c;
    u8 padding_2b750[4];
    u32 field_2b754;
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
struct Data_func_ov018_021eaa44_arg0 {
    u8 padding_0[45000];
    s16 field_afc8;
};
struct Data_func_ov018_021eaf00_arg0 {
    u8 padding_0[43528];
    u16 field_aa08;
    u16 field_aa0a;
    u8 padding_aa0c[134464];
    u32 field_2b74c;
};
struct Data_func_ov018_021eaf3c_arg0 {
    u8 padding_0[43896];
    u16 field_ab78;
    u16 field_ab7a;
    u8 padding_ab7c[134096];
    u32 field_2b74c;
    u8 padding_2b750[1968];
    u32 field_2bf00;
    u8 padding_2bf04[4];
    u32 field_2bf08;
    u8 padding_2bf0c[4];
    u32 field_2bf10;
    u8 padding_2bf14[4];
    u32 field_2bf18;
};
struct Data_func_ov018_021eb160_arg0 {
    u8 padding_0[24176];
    u16 field_5e70;
    u8 padding_5e72[1686];
    u16 field_6508;
    u8 padding_650a[17294];
    u16 field_a898;
    u8 padding_a89a[134834];
    u32 field_2b74c;
    u8 padding_2b750[1808];
    s32 field_2be60;
};
struct Data_func_ov018_021eb22c_arg0_field2b758 {
    u8 padding_0[20];
    s16 field_14;
    s16 field_16;
};
struct Data_func_ov018_021eb22c_arg0 {
    u8 padding_0[45000];
    s16 field_afc8;
    s16 field_afca;
    u8 padding_afcc[133004];
    struct Data_func_ov018_021eb22c_arg0_field2b758 * field_2b758;
};
struct Data_func_ov018_021eb3a4_arg0 {
    u8 padding_0[15672];
    u32 field_3d38;
    u32 field_3d3c;
    u8 padding_3d40[162316];
    u32 field_2b74c;
};
struct Data_func_ov018_021eb4fc_arg0 {
    u8 padding_0[177988];
    u32 field_2b744;
    u8 padding_2b748[12];
    u32 field_2b754;
    u8 padding_2b758[17];
    u8 field_2b769;
};
struct Data_func_ov018_021eb994_arg0 {
    u8 padding_0[9922];
    s16 field_26c2;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_021fb13c;
extern M2C_UNK target_02207820;
extern s32 target_021a2bac;
extern s32 target_021a2c48;
extern s32 target_021a2c50;
extern struct Data_GetTouchHistoryEntry_arg0 target_020c97d8;
s16 GetTouchYRelative_021e6d90(struct Data_func_ov018_021e6d90_arg0 *, u8);
s32 _s32_div_f(s32, s32);
s32 target_021eaa44(struct Data_func_ov018_021eaa44_arg0 *);
s32 FindAvailableSoundNoteRow(s32, s32);
s32 IsSoundSlotEnabled(void);
u16 * GetTouchHistoryEntry(struct Data_GetTouchHistoryEntry_arg0 *, s32);
u32 target_021e8754(struct Data_func_ov018_021e8754_arg0 *, struct Data_func_ov018_021e8754_arg1 *);
void PlaySoundEffect(void *, s32);
void ApplySpriteOnce(struct Data_ApplySpriteOnce_arg0 *, s32);
void StopSoundHandle_02005be0(struct Data_StopSoundHandle_02005be0_arg0 *, s32);
void SetSpriteAnimationIndex(struct Data_SetSpriteAnimationIndex_arg0 *, s16);
void StartWidgetMotionDefault(s16, u8, s32, s32, s32, s32);
void UpdateAnimationTimer(struct Data_UpdateAnimationTimer_arg0 *);
void SetControlVisibility(struct Data_SetControlVisibility_arg0 *, s32);
void SetWidgetPositionY(void *, s32);
void ShowControlWithParams(struct Data_ShowControlWithParams_arg0 *, s32, s32, s32, u8);
void AnimatePromptTextFromTable(void *, struct Data_AnimatePromptTextFromTable_arg1 *, s32, s32);
void NNS_SndPlayerStopSeqByPlayerNo(s32, s32);
void MemCopyAsm(u16 *, u32, u32);
void ClampInt_021de4e0(s32 *, s32, s32);
void CopySoundTrackIcon(struct Data_func_ov018_021dee6c_arg0 *, void *);
void UploadDrumPreviewTiles(void *);
void StartPanelScrollTracks(struct Data_func_ov018_021e01e4_arg0 *);
void SwapBytes(s8 *, s8 *);
void CopyTrackSettingsFromEditor(void *);
void CopyTrackRowToScene2B9A9(void *);
void CopyTrackSettingsFromEditorAlt(void *);
void CopyTrackRowToScene2BABD(void *);
void PlaySoundEditorOpenCloseSound(struct Data_func_ov018_021e9834_arg0 *);
void PositionScrollWidget_021e9894(struct Data_func_ov018_021e9894_arg0 *);
void CopySceneTrackRowToSave(void *);
void BackupSongNoteData(void *);
void ClearSelectedNoteRange(struct Data_func_ov018_021e9b68_arg0 *);
void CopySelectedNotes(struct Data_func_ov018_021e9c48_arg0 *);
void PasteSelectedNotes(struct Data_func_ov018_021e9dac_arg0 *);
void RevertPendingScoreEdit(struct Data_func_ov018_021e9fbc_arg0 *);
void ShowTrackSelectionControls(struct Data_func_ov018_021ea1b8_arg0 *);
void DrawScoreGridTiles(struct Data_func_ov018_021ea40c_arg0 *);
void RefreshScoreNoteSprites(struct Data_func_ov018_021ea7ec_arg0 *);
void target_021eac94(void *);
void SetMusicSettingSpriteFrame107(void *, s32);
void SetMusicSettingSpriteFrame10C(void *, s32);
void SetMusicCursorPosition(struct Data_func_ov018_021eaf00_arg0 *);
void UpdateNoteSelectionHighlight_021eaf3c(struct Data_func_ov018_021eaf3c_arg0 *);
void UpdatePlayheadSprites(struct Data_func_ov018_021eb160_arg0 *);
void SetBarSpriteAndPosition(struct Data_func_ov018_021eb22c_arg0 *, s32);
void PositionSoundPanelWidget(struct Data_func_ov018_021eb3a4_arg0 *);
void UpdateSoundPanelSelectionFlag(struct Data_func_ov018_021eb4fc_arg0 *);
void RemoveDuplicateDrumNotes(s32, s32);
void PlayMelodicTrackNote(struct Data_func_ov018_021eb994_arg0 *, s32, s32, s32, u8, u8);
void PlayDrumTrackNote(void *, s32, s8, s32, u8);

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
        if (target_021a2c48 == 4) {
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
        if (target_021a2c48 == 4) {
            SetSpriteAnimationIndex((struct Data_SetSpriteAnimationIndex_arg0 *) (&arg0->padding_0[0x1F4] + 0x5000), (s16) ((target_021a2c48 * 3) + 0x116));
        }
        if ((arg0->field_2bf10 == 0) && (arg0->field_2bf14 == 0)) {
            SetWidgetPositionY(&arg0->padding_0[0x3AC] + 0x3C00, 0x20);
            SetWidgetPositionY(&arg0->padding_0[0x11C] + 0x4000, 0x20);
            SetWidgetPositionY(&arg0->padding_0[0x28C] + 0x4000, 0x20);
            arg0->field_3fd8 = (arg0->field_3fd8 & ~1) | 1;
            arg0->field_42b8 = (arg0->field_42b8 & ~1) | 1;
            arg0->field_4148 &= ~1;
        }
        arg0->field_2bf18 = (u32) target_021a2c48;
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
