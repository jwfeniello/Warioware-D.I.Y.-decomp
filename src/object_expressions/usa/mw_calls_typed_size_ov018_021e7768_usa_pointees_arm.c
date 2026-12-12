/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetMusicSettingAndApply ov018_021e7768_usa_pointees
#define gMusicEditTrack target_021a2c48
#define gMusicEditPatternIndex target_021a2bac
#define gMusicEditSong target_021a2c50
#define SetWidgetTextFromTable target_02037c78_a4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern s32 gMusicEditPatternIndex;
extern s32 gMusicEditTrack;
extern s32 gMusicEditSong;
void  SetWidgetTextFromTable(void *, void *, s32, s32);

void SetMusicSettingAndApply(void *arg0, s32 arg1) {
    u32 var_r2;

    var_r2 = M2C_FIELD(arg0, u8 *, 0x2B728);
    M2C_FIELD(((u8 *)(((gMusicEditPatternIndex * 0x114) + gMusicEditSong)) + (s32)(gMusicEditTrack)), u8 *, 0x111) = var_r2;
    if (gMusicEditTrack == 4) {
        var_r2 += 0x30;
    }
    SetWidgetTextFromTable(arg0, (void *) arg1, (s32) var_r2, gMusicEditTrack);
}

