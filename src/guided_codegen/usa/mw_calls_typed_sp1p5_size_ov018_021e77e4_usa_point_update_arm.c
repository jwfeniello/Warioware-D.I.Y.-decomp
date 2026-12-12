/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowSoundEditorControl_021e77e4 ov018_021e77e4_usa_point_update
#define NNS_SndPlayerStopSeqByPlayerNo target_0208c240
#define ShowControlWithParams target_02012198
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))

extern M2C_UNK target_02207820;
extern s32 ShowControlWithParams();
extern s32 NNS_SndPlayerStopSeqByPlayerNo();

void ShowSoundEditorControl_021e77e4(void *arg0) {
    M2C_UNK outgoing_8;
    M2C_UNK outgoing_4;
    s8 outgoing_0;
    s32 temp_r1;
    s32 var_r5;

    outgoing_0 = 1;
    ShowControlWithParams((s32) (arg0 + 0x22B34), 2, 0x10, 1, outgoing_0);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_02207820, s32 *, 0x208);
        point.y = VOL_FIELD(&target_02207820, s32 *, 0x20C) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0x22BE8)) = point;
    }
    var_r5 = 0;
    do {
        NNS_SndPlayerStopSeqByPlayerNo(var_r5 + 0xB, 0x10);
        var_r5 += 1;
    } while (var_r5 < 4);
    NNS_SndPlayerStopSeqByPlayerNo(0xF, 0x10);
}
