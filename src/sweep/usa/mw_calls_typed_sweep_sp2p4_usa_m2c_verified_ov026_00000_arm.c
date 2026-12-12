/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowSceneActorsIfEnabled ov026_021eaef0_usa_m2c_verified_sweep_sp2p4_byte
#define ApplySpriteIfEnabled target_02005b84
#define SetControlVisibility target_0200ea20
#define IsSceneEnabled target_02039dbc
#define ShowSceneActorsAndBackgrounds target_021ebcac
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern s32 ApplySpriteIfEnabled();
extern s32 SetControlVisibility();
extern s32 IsSceneEnabled();
extern s32 ShowSceneActorsAndBackgrounds();

void ShowSceneActorsIfEnabled(void *arg0) {
    s32 temp_r0;

    if (IsSceneEnabled() != 0) {
        temp_r0 = M2C_FIELD(arg0, s32 *, 0x43E58);
        switch (temp_r0) {
        case 2:
            ApplySpriteIfEnabled((s32) (((void *)arg0) + 0x411C8), 0x1CC);
            break;
        case 0:
            ApplySpriteIfEnabled((s32) (((void *)arg0) + 0x411C8), 0x1D4);
            break;
        case 1:
            ApplySpriteIfEnabled((s32) (((void *)arg0) + 0x411C8), 0x1DC);
            break;
        default:
            ApplySpriteIfEnabled((s32) (((void *)arg0) + 0x411C8), 0x1CC);
            break;
        }
    }
    ShowSceneActorsAndBackgrounds(arg0);
    SetControlVisibility(((void *)arg0) + 0x2704, 1);
    M2C_FIELD(arg0, s8 *, 0x43E5C) = 0;
    M2C_FIELD(arg0, s32 *, 0x43E60) = 0;
}

