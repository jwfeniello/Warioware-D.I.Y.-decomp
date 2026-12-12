/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectRecordTabAndMoveCursor ov014_021e09d8_usa_m2c_sweep_sp2p4_byte_s
#define SetControlVisibility target_0200ea20
#define MoveSpriteToObjectPos target_0200f144
#define RefreshSelectedTab target_021e18a8
#define SelectRecordTabItem target_021e1c78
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
 SetControlVisibility();
 MoveSpriteToObjectPos();
 RefreshSelectedTab();
 SelectRecordTabItem();
extern s32 target_021a2c28;

void SelectRecordTabAndMoveCursor(void *arg0) {
    s32 temp_ip;
    s32 temp_r1;
    s32 var_lr;
    u16 temp_r3;
    void *temp_r2;

    temp_r1 = ((void *)arg0) + 0x3E04;
    var_lr = 0;
    do {
        temp_ip = (var_lr * 0x170) + temp_r1;
        temp_r2 = temp_ip + 0x100;
        temp_r3 = M2C_FIELD(temp_ip, u16 *, 0x164);
        var_lr += 1;
        M2C_FIELD(temp_r2, s16 *, 0x64) = (s16) (temp_r3 & ~0xF000);
        M2C_FIELD(temp_ip, u8 *, 0x20) = (u8) (M2C_FIELD(temp_ip, u8 *, 0x20) & ~0x80);
    } while (var_lr < 4);
    target_021a2c28 = M2C_FIELD(arg0, s32 *, 0x12964);
    M2C_FIELD(arg0, s32 *, 0x12964) = -1;
    M2C_FIELD(arg0, u8 *, 0x58) = (u8) (M2C_FIELD(arg0, u8 *, 0x58) & ~0x80);
    MoveSpriteToObjectPos(((void *)arg0) + 0x4984, (target_021a2c28 * 0x170) + temp_r1, 8, 4);
    M2C_FIELD(arg0, u8 *, 0x264C) = (u8) (M2C_FIELD(arg0, u8 *, 0x264C) & ~0x80);
    SetControlVisibility(((void *)arg0) + 0x344C, 1);
    SetControlVisibility(((void *)arg0) + 0x3974, 0);
    RefreshSelectedTab(arg0);
    SelectRecordTabItem(arg0, target_021a2c28);
}

