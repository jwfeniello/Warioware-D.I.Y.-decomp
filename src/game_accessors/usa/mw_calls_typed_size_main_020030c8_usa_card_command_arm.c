/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SendCardReadCommand main_020030c8_usa_card_command
#define SendCardCommandWaitIdle target_02002c48
/* NAMES END */
typedef unsigned int u32;
extern u32 SendCardCommandWaitIdle(u32 command, u32 parameter);

u32 SendCardReadCommand(u32 address, u32 parameter) {
    return SendCardCommandWaitIdle(0xb2000000u | (((address >> 17) << 9) & 0xfffe00u), parameter);
}
