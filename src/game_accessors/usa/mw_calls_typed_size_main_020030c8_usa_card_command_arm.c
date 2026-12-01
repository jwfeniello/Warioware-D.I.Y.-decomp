typedef unsigned int u32;
extern u32 target_02002c48(u32 command, u32 parameter);

u32 main_020030c8_usa_card_command(u32 address, u32 parameter) {
    return target_02002c48(0xb2000000u | (((address >> 17) << 9) & 0xfffe00u), parameter);
}
