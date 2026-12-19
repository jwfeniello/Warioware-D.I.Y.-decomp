/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IncrementTransferCounter ov005_021f8634_usa_IncrementTransferCounter
#define gSaveRecord2000 target_021a4d24
#define gSaveManagerHigh target_021cad24
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern unsigned target_021a59f8;
extern u8 target_021a2b5f, gSaveRecord2000[], gSaveManagerHigh[];
}

extern "C" void IncrementTransferCounter() {
  ++target_021a59f8;
  if (target_021a59f8 > 9999)
    target_021a59f8 = 9999;
  target_021a2b5f = 1;
  if (!gSaveRecord2000[0xc9c]) {
    gSaveRecord2000[0xc9c] = 1;
    gSaveManagerHigh[0xb08] = 1;
  }
}