/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetObjectFrameTile main_020310dc_usa_context
#define GetObjectArtRate main_020310a4_usa_context
#define GetObjectArtFrameCount main_02031458_usa_context
#define GetSavedArtRate target_0202e5f0
#define GetSavedArtFrameBlock target_0202e614
#define GetSavedArtFrameCount target_0202e664
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

extern s32 GetSavedArtRate();
extern s32 GetSavedArtFrameBlock();
extern s32 GetSavedArtFrameCount();

s32 GetObjectFrameTile(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    if ((arg1 >= 0) && (arg1 < 0xF)) {
        return (s32) GetSavedArtFrameBlock((arg1 * 0x88) + (arg0 + 0xB104), arg2, arg3);
    }
    return -1;
}

s32 GetObjectArtRate(s32 arg0, s32 arg1, s32 arg2) {
    if ((arg1 >= 0) && (arg1 < 0xF)) {
        return (s32) GetSavedArtRate((arg1 * 0x88) + (arg0 + 0xB104), arg2, arg2);
    }
    return 2;
}

s32 GetObjectArtFrameCount(s32 arg0, s32 arg1, s32 arg2) {
    if ((arg1 >= 0) && (arg1 < 0xF)) {
        return (s32) GetSavedArtFrameCount((arg1 * 0x88) + (arg0 + 0xB104), arg2, arg2);
    }
    return 0;
}

