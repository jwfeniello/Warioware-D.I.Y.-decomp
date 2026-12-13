/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadMenuScreenResource main_02040c04_usa_m2c_sweep_sp2p4_byte
#define LoadTwoResources target_0200136c
#define AllocDynamicBuffer target_02007994
#define FreeDynamicBuffer target_020079c0
#define LoadSceneResourceDefault target_02007a58
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 LoadTwoResources();
 AllocDynamicBuffer();
 FreeDynamicBuffer();
 LoadSceneResourceDefault();
extern M2C_UNK target_020b803c;
extern M2C_UNK target_020c20f0;

void LoadMenuScreenResource(void *arg0) {
    LoadTwoResources(&target_020c20f0);
    FreeDynamicBuffer(((void *)arg0) + 0xDC);
    AllocDynamicBuffer(((void *)arg0) + 0xDC, 0xB0);
    LoadSceneResourceDefault(((void *)arg0) + 0xDC, M2C_FIELD(&target_020b803c, s32 *, 4), 0);
}

