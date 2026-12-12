/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSceneRecordIconByMode ov016_021e07a8_usa_m2c_sweep_sp2p4_byte
#define InitSelectedSceneRecordWidget ov016_021e0984_usa_m2c_sweep_sp2p4_byte
#define GetScenePromptConfig target_0203a2dc
#define SetWidgetByteA6DIfPrimary target_0202a4c8
#define gSaveManager target_021a2d24
#define gSaveManagerHigh target_021cad24
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 SetWidgetByteA6DIfPrimary();
 GetScenePromptConfig();
extern M2C_UNK gSaveManager;
extern M2C_UNK gSaveManagerHigh;
extern s32 target_021a2c90;

void SetSceneRecordIconByMode(void *arg0) {
    switch (target_021a2c90) {
    case 0:
        GetScenePromptConfig(((void *)arg0) + 0xC144, 5);
        return;
    case 1:
        GetScenePromptConfig(((void *)arg0) + 0xC144, 0xC);
        return;
    case 2:
        GetScenePromptConfig(((void *)arg0) + 0xC144, 0x13);
        return;
    }
}

void InitSelectedSceneRecordWidget(void *arg0) {
    SetWidgetByteA6DIfPrimary(&gSaveManager, 0, M2C_FIELD(&gSaveManagerHigh, s32 *, 0xB48), 3);
    switch (target_021a2c90) {
    case 0:
        GetScenePromptConfig(((void *)arg0) + 0xC144, 7);
        return;
    case 1:
        GetScenePromptConfig(((void *)arg0) + 0xC144, 0xE);
        return;
    case 2:
        GetScenePromptConfig(((void *)arg0) + 0xC144, 0x15);
        return;
    }
}

