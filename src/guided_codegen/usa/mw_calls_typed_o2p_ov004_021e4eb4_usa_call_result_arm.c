typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long long u64;
#define SECOND_REG(v) ((u32)((u64)(v) >> 32))
struct Slots { u32 field_0; u8 padding[0x16c]; u32 field_170; };
extern u64 target_020b3f68_pair(s32, s32);
extern s32 target_020b3f68(s32, s32);
extern void target_02037bd4(void *, u32 *, u8, s32, s32);
void ov004_021e4eb4_usa_call_result(void *display, struct Slots *slots, u16 value, s32 layout, u8 style) {
    s32 outgoing_0;
    s32 digit;
    s32 tens;
    s32 units;
    s32 offset;

    offset = 0;
    if (style == 0) {
        offset = 0xA;
    }
    switch (layout) {
    case 0:
        digit = SECOND_REG(target_020b3f68_pair((s32) value, 0xA)); digit += offset;
        outgoing_0 = 0;
        target_02037bd4(display, &slots->field_0, 0U, digit, outgoing_0);
        return;
    case 1:
        tens = target_020b3f68((s32)value,10);tens += offset;
        outgoing_0 = 0;
        target_02037bd4(display, &slots->field_0, 0U, tens, outgoing_0);
        units = SECOND_REG(target_020b3f68_pair((s32) value, 0xA)); units += offset;
        outgoing_0 = 0;
        target_02037bd4(display, &slots->field_170, 0U, units, outgoing_0);
        return;
    }
}
