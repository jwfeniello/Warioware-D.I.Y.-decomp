/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StopSongPlayback ov018_021e7898_usa_m2c_stackargs_sweep_sp2p4_natural_o2p
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
#define InitTempoTiming target_020346e8
#define UpdatePlayheadSprites target_021eb160
#define MuteSoundChannels target_021ebda8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

void SetControlVisibility(void *, s32);
void SetEntryAnimation(void *, s32, s32);
void InitTempoTiming(void *, s32);
void UpdatePlayheadSprites(void *);
void MuteSoundChannels(void *);

void StopSongPlayback(void *arg0) {
    s32 var_r8;

    M2C_FIELD(arg0, s32 *, 0x2B740) = 0;
    InitTempoTiming(arg0 + 0x2BE4C, 0);
    SetEntryAnimation(arg0 + 0x64F4, 0, 0);
    M2C_FIELD(arg0, u8 *, 0x6520) = (u8) (M2C_FIELD(arg0, u8 *, 0x6520) | 4);
    SetControlVisibility(arg0 + 0x5E5C, 0);
    SetControlVisibility(arg0 + 0xA884, 0);
    UpdatePlayheadSprites(arg0);
    var_r8 = 0;
    M2C_FIELD(arg0, s32 *, 0x65F0) = 0x1000;
    do {
        SetControlVisibility((void *) (((var_r8 + 0x2C) * 0x170) + (s32) (arg0 + 0x6214)), 0);
        var_r8 += 1;
    } while (var_r8 < 5);
    MuteSoundChannels(arg0);
}

