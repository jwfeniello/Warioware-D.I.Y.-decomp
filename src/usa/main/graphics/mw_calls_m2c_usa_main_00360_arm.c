/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AddSubOamEntry main_0200b4a4_usa_m2c
#define AddSubAffineEntry main_0200b4d8_usa_m2c
#define AddMainAffineEntry main_0200b4c0_usa_m2c
#define NNS_G2dEntryOamManagerAffine target_02088d2c
#define gSubOamManager target_021a0b8c
#define gOamSystem target_021a0b70
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef s32 M2C_UNK;

 target_02088c5c();
 NNS_G2dEntryOamManagerAffine();
extern M2C_UNK gOamSystem;
extern M2C_UNK gSubOamManager;

void AddSubOamEntry(M2C_UNK arg0) {
    target_02088c5c(&gSubOamManager, arg0, 1);
}

void AddSubAffineEntry(M2C_UNK arg0) {
    NNS_G2dEntryOamManagerAffine(&gSubOamManager, arg0);
}

void AddMainAffineEntry(M2C_UNK arg0) {
    NNS_G2dEntryOamManagerAffine(&gOamSystem, arg0);
}

