/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SaveSceneStateAndRelease ov002_021dff84_usa_context
#define ReleaseSceneResources_021e1964 target_021e1964
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 ReleaseSceneResources_021e1964();
extern s32 target_021a2c7c;
extern s32 target_021a2cc4;
extern u32 target_020c0b64;

void SaveSceneStateAndRelease(void *arg0) {
    if (target_020c0b64 == 4) {
        target_021a2c7c = M2C_FIELD(arg0, s32 *, 0x21AB4);
        target_021a2cc4 = M2C_FIELD(arg0, s32 *, 0x21AB8);
    }
    ReleaseSceneResources_021e1964(arg0);
}

