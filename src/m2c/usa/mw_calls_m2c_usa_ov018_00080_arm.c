/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenPromptWithModeFlag_021e77bc ov018_021e77bc_usa_m2c
#define MarkField10Dirty_021e9708 ov018_021e9708_usa_m2c
#define ChangeSceneAndSetFlag ov018_021e9718_usa_m2c
#define SetSceneDirtyFlag target_020022b0
#define RequestSceneMode target_02002298
#define AnimatePromptTextFromTable target_02037cf8
#define gMusicEditTrack target_021a2c48
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 RequestSceneMode();
 SetSceneDirtyFlag();
 AnimatePromptTextFromTable();
extern s32 gMusicEditTrack; /* 0-3 melodic, 4 rhythm */
extern s8 target_021a2b75;

/* Animates the prompt text for `widget`, with entry 1 of the table for the
 * rhythm track and entry 0 for a melodic track. */
void OpenPromptWithModeFlag_021e77bc(void *editor, void *widget) {
    M2C_UNK entry;

    if (gMusicEditTrack == 4) {
        entry = 1;
    } else {
        entry = 0;
    }
    AnimatePromptTextFromTable(editor, widget, entry, 0);
}

/* Calls SetSceneDirtyFlag on the scene pointer at editor + 0x10. */
void MarkField10Dirty_021e9708(void *editor) {
    SetSceneDirtyFlag(M2C_FIELD(editor, s32 *, 0x10));
}

/* Requests scene mode 0x11 and sets target_021a2b75. */
void ChangeSceneAndSetFlag(void *editor) {
    RequestSceneMode(M2C_FIELD(editor, s32 *, 0x10), 0x11);
    target_021a2b75 = 1;
}
