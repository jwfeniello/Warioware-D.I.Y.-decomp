/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadMenuBackgroundResources main_02040bd0_usa_m2c
#define LoadTwoResources target_0200136c
#define LoadCharacterGraphicsFile target_020088e0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 LoadTwoResources();
 LoadCharacterGraphicsFile();
extern M2C_UNK target_020b803c;
extern M2C_UNK target_020c20f0;

void LoadMenuBackgroundResources(void *arg0) {
    LoadTwoResources(&target_020c20f0);
    LoadCharacterGraphicsFile(M2C_FIELD(arg0, s32 *, 0xD8), M2C_FIELD(&target_020b803c, s32 *, 0x10), 0, 0);
}

