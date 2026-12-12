/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectFramePickerFrame ov017_021ec620_usa_m2c_records_sweep_sp2p4_natural_s
#define PlaySoundEffect target_02005ba4
#define MoveSpriteToObjectPos target_0200f144
#define SetEntryAnimation target_02011960
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

struct Data_SetEntryAnimation_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u8 padding_8[358];
    s16 field_16e;
};
struct Data_func_ov017_021ec620_arg1 {
    u8 padding_0[188];
    u8 field_bc;
};
struct Data_func_ov017_021ec620_arg0 {
    u8 padding_0[118208];
    u32 field_1cdc0;
};
extern s32 target_021a2c88;
extern s32 target_021a2c8c;
void PlaySoundEffect(void *, s32);
void MoveSpriteToObjectPos(void *, void *, u16, s32);
void SetEntryAnimation(struct Data_SetEntryAnimation_arg0 *, s32, s32);

void SelectFramePickerFrame(struct Data_func_ov017_021ec620_arg0 *arg0, struct Data_func_ov017_021ec620_arg1 *arg1) {
    s32 var_r2;
    u8 temp_ip;

    temp_ip = arg1->field_bc;
    if (arg0->field_1cdc0 == temp_ip) {
        return;
    }
    if (((u32) (M2C_FIELD(((temp_ip * 0x170) + (s32) arg0), u8 *, 0x1A6E0) << 0x1C) >> 0x1F) == 0) {
        return;
    }
    arg0->field_1cdc0 = (u32) temp_ip;
    MoveSpriteToObjectPos(&arg0->padding_0[0x8F0] + 0x17000, arg1, 8U, 4);
    if ((target_021a2c8c == M2C_FIELD(arg0, s32 *, 0x1CDBC)) && (target_021a2c88 == arg0->field_1cdc0)) {
        var_r2 = 2;
    } else {
        var_r2 = 0;
    }
    SetEntryAnimation((struct Data_SetEntryAnimation_arg0 *) (&arg0->padding_0[0xA60] + 0x17000), 0, var_r2);
    PlaySoundEffect(&arg0->padding_0[0x364] + 0x2800, 0xE);
}

