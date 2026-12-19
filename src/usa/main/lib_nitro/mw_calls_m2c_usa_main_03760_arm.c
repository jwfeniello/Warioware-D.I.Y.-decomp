/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TryLockCartridge main_02092bb8_usa_m2c
#define RegisterHandlerNoFlag_02092af4 main_02092af4_usa_m2c
#define LockCardBusWithCallback main_02092b04_usa_m2c
#define SelectMode3 main_020925e4_usa_m2c
#define RegisterHandlerNoFlag main_020929f4_usa_m2c
#define LockCartridge main_02092b80_usa_m2c
#define SelectMode5 main_02092604_usa_m2c
#define SelectMode7 main_02092624_usa_m2c
#define SelectMode4 main_020925f4_usa_m2c
#define SelectMode1 main_020925c4_usa_m2c
#define TryLockCardBus main_02092b30_usa_m2c
#define SelectMode2 main_020925d4_usa_m2c
#define SelectMode6 main_02092614_usa_m2c
#define RegisterHandlerNoFlag_02092a78 main_02092a78_usa_m2c
#define SelectMode0 main_020925b4_usa_m2c
#define UnlockCartridge main_02092b9c_usa_m2c
#define OSi_IrqCallback target_0209252c
#define OSi_DoUnlockByWord target_02092a04
#define OSi_DoTryLockByWord target_02092a88
#define ClearExmemcntBit11 target_02092bd4
#define OSi_DoLockByWord target_020929a8
#define ClearExmemcntBit7 target_02092b50
#define SetExmemcntBit7 target_02092b68
#define SetExmemcntBit11 target_02092bec
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;

 OSi_IrqCallback();
 OSi_DoLockByWord();
 target_020929f4();
 OSi_DoUnlockByWord();
 target_02092a78();
 OSi_DoTryLockByWord();
 target_02092af4();
void ClearExmemcntBit7();
void SetExmemcntBit7();
void ClearExmemcntBit11();
void SetExmemcntBit11();

void TryLockCartridge(s16 arg0) {
    target_02092af4(arg0, (void *)0x027FFFE0, ClearExmemcntBit11);
}

void RegisterHandlerNoFlag_02092af4(s16 arg0, void *arg1, void (*arg2)()) {
    OSi_DoTryLockByWord(arg0, arg1, arg2, 0);
}

void LockCardBusWithCallback(s32 arg0) {
    OSi_DoUnlockByWord(arg0, (void *)0x027FFFE8, SetExmemcntBit7, 1);
}

void SelectMode3(void) {
    OSi_IrqCallback(3);
}

void RegisterHandlerNoFlag(s16 arg0, void *arg1, void (*arg2)()) {
    OSi_DoLockByWord(arg0, arg1, arg2, 0);
}

void LockCartridge(s16 arg0) {
    target_020929f4(arg0, (void *)0x027FFFE0, ClearExmemcntBit11);
}

void SelectMode5(void) {
    OSi_IrqCallback(5);
}

void SelectMode7(void) {
    OSi_IrqCallback(7);
}

void SelectMode4(void) {
    OSi_IrqCallback(4);
}

void SelectMode1(void) {
    OSi_IrqCallback(1);
}

void TryLockCardBus(s16 arg0) {
    OSi_DoTryLockByWord(arg0, (void *)0x027FFFE8, ClearExmemcntBit7, 1);
}

void SelectMode2(void) {
    OSi_IrqCallback(2);
}

void SelectMode6(void) {
    OSi_IrqCallback(6);
}

void RegisterHandlerNoFlag_02092a78(s32 arg0, void *arg1, void (*arg2)()) {
    OSi_DoUnlockByWord(arg0, arg1, arg2, 0);
}

void SelectMode0(void) {
    OSi_IrqCallback(0);
}

void UnlockCartridge(s32 arg0) {
    target_02092a78(arg0, (void *)0x027FFFE0, SetExmemcntBit11);
}

