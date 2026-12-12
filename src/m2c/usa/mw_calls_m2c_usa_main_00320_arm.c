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

