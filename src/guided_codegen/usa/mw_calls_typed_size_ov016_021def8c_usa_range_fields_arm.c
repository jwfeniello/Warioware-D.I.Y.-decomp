/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SceneViewToggleHandler ov016_021def8c_usa_range_fields
#define ShowControlWithParams target_02012198
#define SetWidgetSpriteAnimation target_021e2834
#define InitSceneSelectionScreen target_021e2f24
#define gNoCallback target_020bfc00
#define gEditLock target_021a2c24
#define LoadSceneRecordSelections target_021e0464
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef signed char s8;
typedef s32 M2C_UNK;

M2C_UNK ShowControlWithParams();
M2C_UNK SetWidgetSpriteAnimation();
M2C_UNK InitSceneSelectionScreen();
extern M2C_UNK gNoCallback;
extern s32 gEditLock;
extern s32 target_021a2ca0;
void target_021df020();
void LoadSceneRecordSelections();

void SceneViewToggleHandler(s8 *arg0) {
    s32 var_z;

    LoadSceneRecordSelections();
    if ((gEditLock == 2) && (target_021a2ca0 == 0)) {
        SetWidgetSpriteAnimation(arg0, 0);
        return;
    }
    target_021df020(arg0);
    InitSceneSelectionScreen(arg0, 0U);
    ShowControlWithParams(arg0 + 0xC2D4, 1, 0x10, 1, 1);
struct Pair {s32 x,y;};*(struct Pair *)(arg0+0xC388)=*(const struct Pair *)&gNoCallback;
}
