/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CardReadStatusByte main_02003068_usa_card_response
#define WaitByLoop target_0200066d
#define SendCardCommandWaitReady target_02002c04
/* NAMES END */
extern void WaitByLoop(unsigned int value);
extern int SendCardCommandWaitReady(unsigned int command, unsigned int argument);

int CardReadStatusByte(unsigned int argument) {
    const volatile unsigned int *response = (const volatile unsigned int *)0x04100010u;
    WaitByLoop(0x154);
    if (SendCardCommandWaitReady(0xd6000000u, argument)) return *response & 0xffu;
    return -1;
}
