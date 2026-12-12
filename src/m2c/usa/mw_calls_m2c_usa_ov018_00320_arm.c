/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallShowSoundSelectionPrompt_021f8ac0 ov018_021f8fd8_usa_m2c
#define CallShowGeneratorOptionPrompt ov018_021f92b0_usa_m2c
#define ComposeSongWithCurrentSettings ov018_021f865c_usa_m2c
#define SetSongGeneratorParams ov018_021f7fc0_usa_m2c
#define LoadSceneResource ov018_021f8a9c_usa_m2c
#define CopyTilemap target_02008fe0
#define SetUpSongGeneratorControls target_021f7fec
#define ComposeGeneratedSong target_021f8678
#define ShowSoundSelectionPrompt_021f8ac0 target_021f8ac0
#define ShowSongGeneratorOptionPrompt1 target_021f8d38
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


 CopyTilemap();
 SetUpSongGeneratorControls();
 ComposeGeneratedSong();
 ShowSoundSelectionPrompt_021f8ac0();
 ShowSongGeneratorOptionPrompt1();
extern M2C_UNK target_021a0ae4;

void CallShowSoundSelectionPrompt_021f8ac0(void) {
    ShowSoundSelectionPrompt_021f8ac0();
}

void CallShowGeneratorOptionPrompt(void) {
    ShowSongGeneratorOptionPrompt1();
}

void ComposeSongWithCurrentSettings(void *arg0, s32 arg1, s32 arg2) {
    ComposeGeneratedSong(arg0, arg1, arg2, M2C_FIELD(arg0, u8 *, 0x350E), (s32) M2C_FIELD(arg0, u8 *, 0x350C));
}

void SetSongGeneratorParams(void *arg0, s32 arg1, s32 arg2, s16 arg3, u16 arg4) {
    M2C_FIELD(arg0, s32 *, 0xD8) = arg1;
    M2C_FIELD(arg0, s32 *, 0xDC) = arg2;
    M2C_FIELD(arg0, s16 *, 0xE0) = arg3;
    M2C_FIELD(arg0, s16 *, 0xE4) = (s16) (arg4 + 0xFFFFFEC2);
    SetUpSongGeneratorControls();
}

void LoadSceneResource(s32 arg0) {
    CopyTilemap(&target_021a0ae4, 2, 1, arg0 + 0xEC);
}

