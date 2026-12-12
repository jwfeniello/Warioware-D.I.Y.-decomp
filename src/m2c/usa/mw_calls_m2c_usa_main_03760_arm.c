/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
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
#define ClearExmemcntBit11 target_02092bd4
#define ClearExmemcntBit7 target_02092b50
#define SetExmemcntBit7 target_02092b68
#define SetExmemcntBit11 target_02092bec
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))


 target_0209252c();
 target_020929a8();
 target_020929f4();
 target_02092a04();
 target_02092a78();
 target_02092a88();
 target_02092af4();
void ClearExmemcntBit7();
void SetExmemcntBit7();
void ClearExmemcntBit11();
void SetExmemcntBit11();

void TryLockCartridge(s16 arg0) {
    target_02092af4(arg0, (void *)0x027FFFE0, ClearExmemcntBit11);
}

void RegisterHandlerNoFlag_02092af4(s16 arg0, void *arg1, void (*arg2)()) {
    target_02092a88(arg0, arg1, arg2, 0);
}

void LockCardBusWithCallback(s32 arg0) {
    target_02092a04(arg0, (void *)0x027FFFE8, SetExmemcntBit7, 1);
}

void SelectMode3(void) {
    target_0209252c(3);
}

void RegisterHandlerNoFlag(s16 arg0, void *arg1, void (*arg2)()) {
    target_020929a8(arg0, arg1, arg2, 0);
}

void LockCartridge(s16 arg0) {
    target_020929f4(arg0, (void *)0x027FFFE0, ClearExmemcntBit11);
}

void SelectMode5(void) {
    target_0209252c(5);
}

void SelectMode7(void) {
    target_0209252c(7);
}

void SelectMode4(void) {
    target_0209252c(4);
}

void SelectMode1(void) {
    target_0209252c(1);
}

void TryLockCardBus(s16 arg0) {
    target_02092a88(arg0, (void *)0x027FFFE8, ClearExmemcntBit7, 1);
}

void SelectMode2(void) {
    target_0209252c(2);
}

void SelectMode6(void) {
    target_0209252c(6);
}

void RegisterHandlerNoFlag_02092a78(s32 arg0, void *arg1, void (*arg2)()) {
    target_02092a04(arg0, arg1, arg2, 0);
}

void SelectMode0(void) {
    target_0209252c(0);
}

void UnlockCartridge(s32 arg0) {
    target_02092a78(arg0, (void *)0x027FFFE0, SetExmemcntBit11);
}

