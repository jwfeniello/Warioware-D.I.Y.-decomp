/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IncrementTransferCounter ov005_021f8634_usa_IncrementTransferCounter
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern unsigned target_021a59f8;
extern u8 target_021a2b5f, target_021a4d24[], target_021cad24[];
}

extern "C" void IncrementTransferCounter() {
  ++target_021a59f8;
  if (target_021a59f8 > 9999)
    target_021a59f8 = 9999;
  target_021a2b5f = 1;
  if (!target_021a4d24[0xc9c]) {
    target_021a4d24[0xc9c] = 1;
    target_021cad24[0xb08] = 1;
  }
}