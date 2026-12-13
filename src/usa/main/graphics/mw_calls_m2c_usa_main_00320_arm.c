/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetSubAffineCapacity main_0200b474_usa_m2c
#define GetMainAffineCapacity main_0200b460_usa_m2c
#define AddMainOamEntry main_0200b488_usa_m2c
#define GetMainOamCapacity main_0200b438_usa_m2c
#define GetSubOamCapacity main_0200b44c_usa_m2c
#define gOamSystem target_021a0b70
#define GetRangeCountAt4 target_0208911c
#define GetRangeCountAtA target_02089160
#define gSubOamManager target_021a0b8c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef s32 M2C_UNK;

 target_02088c5c();
 GetRangeCountAt4();
 GetRangeCountAtA();
extern M2C_UNK gOamSystem;
extern M2C_UNK gSubOamManager;

void GetSubAffineCapacity(void) {
    GetRangeCountAtA(&gSubOamManager);
}

void GetMainAffineCapacity(void) {
    GetRangeCountAtA(&gOamSystem);
}

void AddMainOamEntry(M2C_UNK arg0) {
    target_02088c5c(&gOamSystem, arg0, 1);
}

void GetMainOamCapacity(void) {
    GetRangeCountAt4(&gOamSystem);
}

void GetSubOamCapacity(void) {
    GetRangeCountAt4(&gSubOamManager);
}

