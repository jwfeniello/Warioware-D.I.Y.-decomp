/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleScoreTouchRelease ov018_021e81d0_usa_menu_arguments
#define gMusicEditTrack target_021a2c48
#define SetWidgetPositionY target_0200f610
#define CopySelectedNotes target_021e9c48
#define _s32_div_f target_020b3f68
#define StopSoundHandle_02005be0 target_02005be0
#define SetControlVisibility target_0200ea20
#define PlaySoundEditorOpenCloseSound target_021e9834
#define CopySceneTrackRowToSave target_021e98dc
#define IsSoundSlotEnabled target_021ec084
#define PlaySoundEffect target_02005ba4
#define SetSpriteAnimationIndex target_0200aa2c
#define StartPanelScrollTracks target_021e01e4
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
/* The music editor (fields used here). */
struct Data_func_ov018_021e81d0_arg0 {
    u8 padding_0[16344];
    u8 widget3fd8Flags;        /* 0x3FD8 */
    u8 padding_3fd9[367];
    u8 widget4148Flags;        /* 0x4148 */
    u8 padding_4149[367];
    u8 widget42b8Flags;        /* 0x42B8 */
    u8 padding_42b9[2260];
    u8 flags4b8d;              /* 0x4B8D bit 6: input blocked */
    u8 padding_4b8e[158646];
    u32 selectState;           /* 0x2B744 */
    u8 padding_2b748[4];
    u32 firstVisibleStep;      /* 0x2B74C */
    u8 padding_2b750[4];
    u32 editStep;              /* 0x2B754 step being drawn, -1 if none */
    u32 editSprite;            /* 0x2B758 its note sprite */
    u8 padding_2b75c[20];
    u8 undoSaved;              /* 0x2B770 */
    u8 touchHandled;           /* 0x2B771 */
    u8 padding_2b772[2];
    u32 selectionCopied;       /* 0x2B774 set after CopySelectedNotes */
    u8 padding_2b778[1928];
    u32 selectLeft;            /* 0x2BF00 selection rectangle, grid pixels */
    u32 selectTop;
    u32 selectRight;
    u32 selectBottom;
    u32 selectOffsetX;         /* 0x2BF10 drag offset */
    u32 selectOffsetY;
    u32 selectTrack;           /* 0x2BF18 */
    u32 selectFirstStep;       /* 0x2BF1C */
    u32 selectEndStep;         /* 0x2BF20 */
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

/* Handles the end of a touch on the note grid. A note or drum that was being
 * drawn is finished (for the rhythm track every step's drum rows are packed
 * again); then, if a new selection was made (state 1), the edited pattern is
 * saved (CopySceneTrackRowToSave), the selected notes are copied and the
 * selection's track and step range are stored; after that or after a drag
 * (state 3) the selection's drag offset is applied to its rectangle and the
 * state becomes 2. */
void HandleScoreTouchRelease(struct Data_func_ov018_021e81d0_arg0 *editor) {
    s32 sound;
    s32 step;
    u32 sprite;
    u32 state;

    if (IsSoundSlotEnabled() != 0) {
        return;
    }
    if (((u32) (editor->flags4b8d << 0x19) >> 0x1F) != 0) {
        return;
    }
    editor->touchHandled = 0;
    sprite = editor->editSprite;
    if (sprite != 0) {
        SetControlVisibility((struct Data_SetControlVisibility_arg0 *) sprite, 1);
    }
    if (editor->editStep != -1U) {
        PlaySoundEditorOpenCloseSound((struct Data_func_ov018_021e9834_arg0 *) editor);
        if (gMusicEditTrack == 4) {
            step = 0;
            do {
                RemoveDuplicateDrumNotes((s32) editor, step);
                step += 1;
            } while (step < 0x20);
            RefreshScoreNoteSprites((struct Data_func_ov018_021ea7ec_arg0 *) editor);
        }
        target_021eac94(editor);
        editor->editStep = -1U;
    }
    if (editor->undoSaved != 0) {
        PlaySoundEditorOpenCloseSound((struct Data_func_ov018_021e9834_arg0 *) editor);
        editor->undoSaved = 0;
    }
    UpdateSoundPanelSelectionFlag((struct Data_func_ov018_021eb4fc_arg0 *) editor);
    editor->editSprite = 0;
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *) (&editor->padding_0[0x19C] + 0x21C00), 0);
    StopSoundHandle_02005be0((struct Data_StopSoundHandle_02005be0_arg0 *) (&editor->padding_0[0x84] + 0x23400), 0);
    state = editor->selectState;
    switch (state) {
    case 1:
        CopySceneTrackRowToSave(editor);
        CopySelectedNotes((struct Data_func_ov018_021e9c48_arg0 *) editor);
        editor->selectionCopied = 1;
        StartPanelScrollTracks((struct Data_func_ov018_021e01e4_arg0 *) editor);
        if (gMusicEditTrack == 4) {
            SetSpriteAnimationIndex((struct Data_SetSpriteAnimationIndex_arg0 *) (&editor->padding_0[0x1F4] + 0x5000), (s16) ((gMusicEditTrack * 3) + 0x116));
        }
        if ((editor->selectOffsetX == 0) && (editor->selectOffsetY == 0)) {
            SetWidgetPositionY(&editor->padding_0[0x3AC] + 0x3C00, 0x20);
            SetWidgetPositionY(&editor->padding_0[0x11C] + 0x4000, 0x20);
            SetWidgetPositionY(&editor->padding_0[0x28C] + 0x4000, 0x20);
            editor->widget3fd8Flags = (editor->widget3fd8Flags & ~1) | 1;
            editor->widget42b8Flags = (editor->widget42b8Flags & ~1) | 1;
            editor->widget4148Flags &= ~1;
        }
        editor->selectTrack = (u32) gMusicEditTrack;
        editor->selectFirstStep = editor->firstVisibleStep + _s32_div_f((s32) editor->selectLeft, 0xC);
        editor->selectEndStep = editor->firstVisibleStep + _s32_div_f((s32) editor->selectRight, 0xC);
        /* fall through */
    case 3:
        editor->selectState = 2;
        editor->selectLeft += editor->selectOffsetX;
        editor->selectRight += editor->selectOffsetX;
        editor->selectTop += editor->selectOffsetY;
        editor->selectBottom += editor->selectOffsetY;
        editor->selectOffsetX = 0;
        editor->selectOffsetY = 0;
        StopSoundHandle_02005be0((struct Data_StopSoundHandle_02005be0_arg0 *) (&editor->padding_0[0x84] + 0x23400), 0);
        /* selectState was just set to 2, so this plays sound 0x30 */
        if (editor->selectState == 3) {
            sound = 0x33;
        } else {
            sound = 0x30;
        }
        PlaySoundEffect(&editor->padding_0[0x7C] + 0x23400, sound);
        return;
    }
}
