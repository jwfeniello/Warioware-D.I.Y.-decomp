/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AddSubOamEntry main_0200b4a4_usa_m2c
#define FreeToHeapA0B8C main_0200b4d8_usa_m2c
#define FreeToHeapA0B70_0200b4c0 main_0200b4c0_usa_m2c
#define NNS_G2dEntryOamManagerAffine target_02088d2c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef s32 M2C_UNK;

 target_02088c5c();
 NNS_G2dEntryOamManagerAffine();
extern M2C_UNK target_021a0b70;
extern M2C_UNK target_021a0b8c;

void AddSubOamEntry(M2C_UNK arg0) {
    target_02088c5c(&target_021a0b8c, arg0, 1);
}

void FreeToHeapA0B8C(M2C_UNK arg0) {
    NNS_G2dEntryOamManagerAffine(&target_021a0b8c, arg0);
}

void FreeToHeapA0B70_0200b4c0(M2C_UNK arg0) {
    NNS_G2dEntryOamManagerAffine(&target_021a0b70, arg0);
}

