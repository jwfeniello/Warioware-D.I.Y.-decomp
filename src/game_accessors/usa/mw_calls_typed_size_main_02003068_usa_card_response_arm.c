extern void target_0200066d(unsigned int value);
extern int target_02002c04(unsigned int command, unsigned int argument);

int main_02003068_usa_card_response(unsigned int argument) {
    const volatile unsigned int *response = (const volatile unsigned int *)0x04100010u;
    target_0200066d(0x154);
    if (target_02002c04(0xd6000000u, argument)) return *response & 0xffu;
    return -1;
}
