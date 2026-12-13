/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ProcessTransferEntry ov005_021f0d7c_usa_m2c_consensus_sweep_sp2p4_natural
#define ParseTransferRecordNumber target_021dea28
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef signed char s8;

extern void *target_021a2b90;
void ParseTransferRecordNumber(s8 *);

void ProcessTransferEntry(s32 arg0, s32 arg1) {
    ParseTransferRecordNumber((arg1 * 0xB0) + (s32) (target_021a2b90 + 0x1A64) + 2);
}

