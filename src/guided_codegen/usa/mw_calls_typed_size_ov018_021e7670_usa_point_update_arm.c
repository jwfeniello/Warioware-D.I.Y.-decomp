/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StopPlaybackAndShowControl ov018_021e7670_usa_point_update
#define NNS_SndPlayerStopSeqByPlayerNo target_0208c240
#define PlaySoundEffect target_02005ba4
#define StopSoundHandle_02005be0 target_02005be0
#define ShowControlWithParams target_02012198
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))

extern M2C_UNK target_02207820;
void PlaySoundEffect(void *, s32);
void StopSoundHandle_02005be0(void *, s32);
void ShowControlWithParams(void *, s32, s32, s32, u8);
void NNS_SndPlayerStopSeqByPlayerNo(s32, s32);

void StopPlaybackAndShowControl(void *arg0) {
    M2C_UNK outgoing_8;
    M2C_UNK outgoing_4;
    u8 outgoing_0;
    s32 temp_r1;
    s32 var_r5;

    StopSoundHandle_02005be0(arg0 + 0x23484, 0);
    PlaySoundEffect(arg0 + 0x2347C, 0xAE);
    outgoing_0 = 1;
    ShowControlWithParams(arg0 + 0x22B34, 2, 0x10, 1, outgoing_0);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_02207820, s32 *, 0x438);
        point.y = VOL_FIELD(&target_02207820, s32 *, 0x43C) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0x22BE8)) = point;
    }
    var_r5 = 0;
    do {
        NNS_SndPlayerStopSeqByPlayerNo(var_r5 + 0xB, 0x10);
        var_r5 += 1;
    } while (var_r5 < 4);
    NNS_SndPlayerStopSeqByPlayerNo(0xF, 0x10);
}
