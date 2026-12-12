/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadSystemResourceFiles main_0200781c_usa_m2c_sweep_sp2p4_byte
#define NNS_G2dFontInitAuto target_02089fc4
#define LoadFile target_02001304
#define LoadTwoResources target_0200136c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 LoadTwoResources();
 NNS_G2dFontInitAuto();
extern M2C_UNK target_020bff58;
extern M2C_UNK target_020bff60;
extern M2C_UNK target_020bff70;
extern M2C_UNK target_020bff80;
s32 LoadFile();

void LoadSystemResourceFiles(void *arg0) {
    LoadTwoResources(&target_020bff58);
    M2C_FIELD(arg0, s32 *, 0) = LoadFile(&target_020bff60, 0);
    M2C_FIELD(arg0, s32 *, 4) = LoadFile(&target_020bff70, 0);
    M2C_FIELD(arg0, s32 *, 0x10) = LoadFile(&target_020bff80, 0);
    NNS_G2dFontInitAuto(((void *)arg0) + 0x18, M2C_FIELD(arg0, s32 *, 0));
    NNS_G2dFontInitAuto(((void *)arg0) + 0x20, M2C_FIELD(arg0, s32 *, 4));
    NNS_G2dFontInitAuto(((void *)arg0) + 0x38, M2C_FIELD(arg0, s32 *, 0x10));
}

