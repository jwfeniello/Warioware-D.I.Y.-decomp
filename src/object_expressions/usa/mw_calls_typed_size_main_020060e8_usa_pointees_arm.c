/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadSoundBuffer main_020060e8_usa_pointees
#define LoadFile target_02001304
#define AllocWithFlags target_02002730
#define SetSoundParamsLocked target_0208f148
#define MemFill32 target_02095568
#define StopSoundAndFreeBuffer target_020061c8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

M2C_UNK * LoadFile();
M2C_UNK * AllocWithFlags();
M2C_UNK SetSoundParamsLocked();
M2C_UNK MemFill32();
extern M2C_UNK target_020b7508;
extern M2C_UNK target_020bff18;
extern M2C_UNK target_020bff34;
void StopSoundAndFreeBuffer();

s32 LoadSoundBuffer(void *arg0, s32 arg1) {
    M2C_UNK *temp_r0;
    M2C_UNK *temp_r0_2;
    M2C_UNK *temp_r0_3;

    StopSoundAndFreeBuffer();
    if ((arg1 < 0) || (arg1 >= 6)) {
        return 0;
    }
    SetSoundParamsLocked(*(u32 *)((u8 *)&target_020b7508 + ((arg1 * 4))), arg0 + 0xD50E8);
    M2C_FIELD(arg0, s32 *, 0xD50E8) = 0;
    switch (arg1) {
    default:
        break;
    case 0:
    case 5:
        temp_r0 = AllocWithFlags(0x8000);
        M2C_FIELD(arg0, M2C_UNK **, 0xD502C) = temp_r0;
        M2C_FIELD(arg0, M2C_UNK **, 0xD50F0) = temp_r0;
        M2C_FIELD(arg0, void **, 0xD50F4) = (void *) (((u8 *)(M2C_FIELD(arg0, M2C_UNK **, 0xD502C)) + 0x4000));
        MemFill32(0, M2C_FIELD(arg0, M2C_UNK **, 0xD502C), 0x8000U);
        break;
    case 3:
        temp_r0_2 = LoadFile(&target_020bff18);
        M2C_FIELD(arg0, M2C_UNK **, 0xD502C) = temp_r0_2;
        M2C_FIELD(arg0, M2C_UNK **, 0xD50F0) = temp_r0_2;
        break;
    case 4:
        temp_r0_3 = LoadFile(&target_020bff34);
        M2C_FIELD(arg0, M2C_UNK **, 0xD502C) = temp_r0_3;
        M2C_FIELD(arg0, M2C_UNK **, 0xD50F0) = temp_r0_3;
        break;
    }
    return 1;
}

