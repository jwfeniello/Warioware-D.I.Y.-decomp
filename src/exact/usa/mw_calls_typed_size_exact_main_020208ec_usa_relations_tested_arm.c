/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateChannelState_020208ec main_020208ec_usa_relations_v0
#define WM_SetGameInfo target_020a0924
#define RequestChannelState target_0201ef74
#define Wireless_HandleChannelReplyFlags target_0201ff44
#define MemCopyAsm target_020956d8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

struct Data_RequestChannelState_arg0 {
    u8 padding_0[9160];
    u32 field_23c8;
    u32 field_23cc;
};
struct Data_UpdateChannelState_020208ec_arg0 {
    u8 padding_0[6754];
    u8 field_1a62;
    u8 padding_1a63[225];
    u8 field_1b44;
    u8 field_1b45;
    u8 field_1b46;
    u8 field_1b47;
};
s32 WM_SetGameInfo(s32, s32 *, u32, s32, u16, u8);
void RequestChannelState(struct Data_RequestChannelState_arg0 *, s32);
void Wireless_HandleChannelReplyFlags(void *);
void MemCopyAsm(void *, u32, u32);

void UpdateChannelState_020208ec(struct Data_UpdateChannelState_020208ec_arg0 *arg0) {
    u8 outgoing_4;
    u16 outgoing_0;
    u8 var_r4;
    u8 temp_r1;

    if ((arg0->field_1b45 != 0) && (arg0->field_1b46 != 0)) {
        arg0->field_1b45 = 0;
        if (arg0->field_1b47 != 0) {
            arg0->field_1b44 = 1;
            arg0->field_1a62 = 1;
        }
    }
    if (arg0->field_1b45 == 0) {
        temp_r1 = arg0->field_1b44;
        if ((temp_r1 == 0) && (arg0->field_1a62 == 0)) {
            return;
        }
        var_r4 = 0;
        if (0 != temp_r1) {
            MemCopyAsm(&arg0->padding_0[0x2D4] + 0x1800, (u32) (&arg0->padding_0[0x264] + 0x1800), 0x70U);
        }
        if (arg0->padding_0[0x1A61] != 0) {
            var_r4 |= 1;
        }
        arg0->field_1b45 = 1;
        arg0->field_1b46 = 0;
        arg0->field_1b47 = 0;
        outgoing_0 = (s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x1A5C), u16 *, 0xC);
        outgoing_4 = var_r4;
        if (WM_SetGameInfo((s32) Wireless_HandleChannelReplyFlags, (s32 *) (&arg0->padding_0[0x264] + 0x1800), 0x70U, M2C_FIELD(arg0, s32 *, 0x20), outgoing_0, outgoing_4) == 2) {
            arg0->field_1b44 = 0;
            arg0->field_1a62 = 0;
            return;
        }
        RequestChannelState((struct Data_RequestChannelState_arg0 *) arg0, 5);
        arg0->field_1b45 = 0;
    }
}

