/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UnlockMutex_021a0b8c main_0200b474_usa_m2c
#define UnlockMutex_021a0b70 main_0200b460_usa_m2c
#define AddMainOamEntry main_0200b488_usa_m2c
#define LockMutex_021a0b70 main_0200b438_usa_m2c
#define LockMutex_021a0b8c main_0200b44c_usa_m2c
#define GetRangeCountAt4 target_0208911c
#define GetRangeCountAtA target_02089160
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef s32 M2C_UNK;

 target_02088c5c();
 GetRangeCountAt4();
 GetRangeCountAtA();
extern M2C_UNK target_021a0b70;
extern M2C_UNK target_021a0b8c;

void UnlockMutex_021a0b8c(void) {
    GetRangeCountAtA(&target_021a0b8c);
}

void UnlockMutex_021a0b70(void) {
    GetRangeCountAtA(&target_021a0b70);
}

void AddMainOamEntry(M2C_UNK arg0) {
    target_02088c5c(&target_021a0b70, arg0, 1);
}

void LockMutex_021a0b70(void) {
    GetRangeCountAt4(&target_021a0b70);
}

void LockMutex_021a0b8c(void) {
    GetRangeCountAt4(&target_021a0b8c);
}

