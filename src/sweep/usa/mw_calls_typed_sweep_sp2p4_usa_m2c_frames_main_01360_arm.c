/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetCurrentDayNumber main_0202d37c_usa_m2c_sweep_sp2p4_frame_10
#define WaitRtcCommand_c518 target_0209c588
#define RTC_ConvertDateToDay target_0209cd70
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef s32 M2C_UNK;

s32 WaitRtcCommand_c518();
s32 RTC_ConvertDateToDay();

u16 GetCurrentDayNumber(void) {
    struct {
        M2C_UNK sp0;
        u8 pad_4[12];
    } frame;

    s32 var_r4;

    var_r4 = 0;
    if (WaitRtcCommand_c518(&frame.sp0) == 0) {
        var_r4 = RTC_ConvertDateToDay(&frame.sp0);
        if (var_r4 > 0xFFFF) {
            var_r4 = 0xFFFF;
        }
    }
    return (u16) var_r4;
}

