/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gsimalloc main_020511fc_usa_ghidra_stack
#define gLastSocketError target_021cca7c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

typedef int bool;
extern u8 gLastSocketError[];

void gsimalloc(int arg0)

{
  (*(*(s32 (**)())(gLastSocketError+0x8)))(arg0);
  return;
}

