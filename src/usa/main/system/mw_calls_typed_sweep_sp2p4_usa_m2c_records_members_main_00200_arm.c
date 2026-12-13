/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CheckFileExistsWhenIdle main_0200604c_usa_m2c_records_members_sweep_sp2p4_natural
#define gBackupDevice target_0219f920
#define RetryCardOperation target_020076b4
#define AllocNextFreeSlot target_0208dce0
#define IsIdle target_0208dea0
#define NNS_SndHeapLoadState target_0208dd2c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;

struct Data_CheckFileExistsWhenIdle_arg0 {
    u8 padding_0[872496];
    u32 field_d5030;
    u8 padding_d5034[158];
    u8 field_d50d2;
};
struct Data_RetryCardOperation_arg0 {
    u8 padding_0[4300];
    u32 field_10cc;
};
struct Data_AllocNextFreeSlot_arg0 {
    u32 field_0;
    u8 padding_4[8];
    u16 field_c;
};
struct Data_NNS_SndHeapLoadState_arg0 {
    u32 field_0;
    u8 padding_4[8];
    u16 field_c;
};
extern struct Data_RetryCardOperation_arg0 gBackupDevice;
s32 RetryCardOperation(struct Data_RetryCardOperation_arg0 *);
s32 AllocNextFreeSlot(struct Data_AllocNextFreeSlot_arg0 *);
s32 IsIdle(s32, s32);
void NNS_SndHeapLoadState(struct Data_NNS_SndHeapLoadState_arg0 *, s32);

s32 CheckFileExistsWhenIdle(struct Data_CheckFileExistsWhenIdle_arg0 *arg0, s32 arg1) {
    s32 var_r4;

    if (arg0->field_d50d2 != 0) {
        return 0;
    }
    RetryCardOperation(&gBackupDevice);
    NNS_SndHeapLoadState((struct Data_NNS_SndHeapLoadState_arg0 *) arg0->field_d5030, 1);
    if (IsIdle(arg1, (s32) arg0->field_d5030) != 0) {
        var_r4 = 1;
    } else {
        var_r4 = 0;
    }
    AllocNextFreeSlot((struct Data_AllocNextFreeSlot_arg0 *) arg0->field_d5030);
    return var_r4;
}

