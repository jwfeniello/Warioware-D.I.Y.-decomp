/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ApplyTrackInstrumentToChannel ov018_021ebce4_usa_affine
#define NNS_SndPlayerSetVolume target_0208c368
#define gMusicEditPatternIndex target_021a2bac
#define gMusicEditSong target_021a2c50
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

M2C_UNK NNS_SndPlayerSetVolume();
extern M2C_UNK target_021fb128;
extern s32 gMusicEditPatternIndex;
extern s32 gMusicEditSong;

void ApplyTrackInstrumentToChannel(s32 arg0, s32 arg1) {
    if (arg1 != 4) {
        NNS_SndPlayerSetVolume(arg0 + 0x2348C + (arg1 * 8), ((u8 *)&target_021fb128)[M2C_FIELD(((u8 *)((gMusicEditSong + (gMusicEditPatternIndex * 0x114))) + (s32)(arg1)), u8 *, 0x107)]);
        return;
    }
    NNS_SndPlayerSetVolume(arg0 + 0x234AC, ((u8 *)&target_021fb128)[M2C_FIELD(((gMusicEditPatternIndex * 0x114) + gMusicEditSong), u8 *, 0x10B)]);
}

