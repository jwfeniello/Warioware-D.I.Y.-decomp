/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSceneDisplayWindow ov016_021e3fdc_usa_shared_context
#define AnimateSceneDisplayWidget target_021e2a0c
#define ConfigureSceneDisplayWindow target_021e4064
#define gScreens target_020c94f4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset)                                  \
  (*(pointer_type)((u8 *)(base) + (offset)))

AnimateSceneDisplayWidget();
ConfigureSceneDisplayWindow();
extern M2C_UNK gScreens;

void UpdateSceneDisplayWindow(void *arg0) {
  M2C_UNK *context = &gScreens;

  if (M2C_FIELD(arg0, s32 *, 0xC6E8) == 0x1000) {
    AnimateSceneDisplayWidget(arg0, arg0 + 0x5B40, 1);
  } else {
    M2C_FIELD(&(*context), s32 *, 0x138) =
        (s32)((M2C_FIELD(&(*context), s32 *, 0x138) | 1) & ~8);
  }
  ConfigureSceneDisplayWindow(arg0, M2C_FIELD(arg0, s32 *, 0xC6C4));
}
