/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ApplyMusicTrackParams ov012_021e9cc0_usa_linear_blocks
#define GetMusicTrackParam0 target_02031560
#define GetMusicTrackParam1 target_02031570
#define GetMusicTrackParam2 target_02031580
#define NNS_SndArcPlayerStartSeqArcEx target_0208e9f8
#define NNS_SndPlayerSetVolume target_0208c368
#define SndPlayerSetTrackPan target_0208c3d0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;

extern s32 GetMusicTrackParam0(s32, s32);
extern s32 GetMusicTrackParam1(s32, s32);
extern s32 GetMusicTrackParam2(s32, s32);
extern s32 NNS_SndArcPlayerStartSeqArcEx(void *, s32, s32, s32, s32, s32);
extern u8 target_021cb850[];
extern u8 target_021ea1c8[];
extern u8 target_021ea1d0[];
extern void NNS_SndPlayerSetVolume(void *, s32);
extern void SndPlayerSetTrackPan(void *, s32, s8);

void ApplyMusicTrackParams(s32 arg0, s32 arg1, s32 arg2) {
    u32 value0 = *(u32 *)(((u32)target_021cb850));
    s32 result1 = GetMusicTrackParam2(value0, 4);
    NNS_SndArcPlayerStartSeqArcEx((void *)((arg0 + 0x288c)), arg1, 0xffffffffu, 0xffffffffu, 6, ((result1 * 0xeu) + arg2));
    u32 value3 = *(u32 *)(((u32)target_021cb850));
    s32 result4 = GetMusicTrackParam0(value3, 4);
    u8 value5 = *(u8 *)((((u32)target_021ea1d0) + result4));
    NNS_SndPlayerSetVolume((void *)((arg0 + 0x288c)), value5);
    u32 value6 = *(u32 *)(((u32)target_021cb850));
    s32 result7 = GetMusicTrackParam1(value6, 4);
    s8 value8 = *(s8 *)((((u32)target_021ea1c8) + result7));
    SndPlayerSetTrackPan((void *)((arg0 + 0x288c)), 0xffffu, (s8)(value8));
}

