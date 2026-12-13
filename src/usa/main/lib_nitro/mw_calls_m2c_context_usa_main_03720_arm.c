/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadSubOamData main_020919dc_usa_context
#define CopyToOam main_02091988_usa_context
#define MI_DmaCopy32 target_02094f6c
#define Copy32 target_02095540
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

 MI_DmaCopy32();
 Copy32();
extern s32 target_020c7cac;

void LoadSubOamData(s32 arg0, s32 arg1, u32 arg2) {
    if ((target_020c7cac != -1) && (arg2 > 0x30U)) {
        MI_DmaCopy32(target_020c7cac, arg0, arg1 + 0x07000400, arg2);
        return;
    }
    Copy32((s32 *) arg0, arg1 + 0x07000400, (s32) arg2);
}

void CopyToOam(s32 arg0, s32 arg1, u32 arg2) {
    if ((target_020c7cac != -1) && (arg2 > 0x30U)) {
        MI_DmaCopy32(target_020c7cac, arg0, arg1 + 0x07000000, arg2);
        return;
    }
    Copy32((s32 *) arg0, arg1 + 0x07000000, (s32) arg2);
}

