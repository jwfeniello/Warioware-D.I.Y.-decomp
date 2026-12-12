/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define EnterEditorState40AndLoadGraphics ov019_021efc28_usa_m2c_sweep_sp2p4_byte
#define LoadBackgroundDefault target_02007f08
#define LoadTwoResources target_0200136c
#define AdvanceSequenceCounter target_02001c50
#define ApplySpriteIfEnabled target_02005b84
#define CheckFileExistsWhenIdle target_0200604c
#define CloseControlIfOpen target_0200e4a4
#define OpenEditorObjectSlotPanel target_02202c3c
#define IsSceneEnabled target_02039dbc
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
 LoadTwoResources();
 AdvanceSequenceCounter();
 ApplySpriteIfEnabled();
 CheckFileExistsWhenIdle();
 LoadBackgroundDefault();
 CloseControlIfOpen();
 OpenEditorObjectSlotPanel();
extern M2C_UNK target_020ca010;
extern M2C_UNK target_021a0a6c;
extern M2C_UNK target_0220f170;
extern M2C_UNK target_0220f31c;
extern M2C_UNK target_0220f328;
s32 IsSceneEnabled();

void EnterEditorState40AndLoadGraphics(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x2B734) = 0x40;
    AdvanceSequenceCounter(((void *)arg0) + 0x2B730, 0);
    OpenEditorObjectSlotPanel(arg0, 0);
    CheckFileExistsWhenIdle(&target_020ca010, 0x1F);
    if (IsSceneEnabled() != 0) {
        ApplySpriteIfEnabled(((void *)arg0) + 0x29E8, 0x16F);
    }
    LoadTwoResources(&target_0220f170);
    LoadBackgroundDefault(&target_021a0a6c, 0x34, &target_0220f31c, 0);
    LoadBackgroundDefault(&target_021a0a6c, 0x18, &target_0220f328, 0);
    CloseControlIfOpen(((void *)arg0) + 0x3088);
}

