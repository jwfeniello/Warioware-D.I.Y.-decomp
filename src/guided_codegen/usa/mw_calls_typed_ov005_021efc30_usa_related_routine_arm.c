/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ParseTransferDatesInRange ov005_021efc30_usa_related_routine
#define ParseTransferDate target_021de888
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

extern u8 *target_021a2b90; extern int ParseTransferDate(int,int,int,void *);

void ParseTransferDatesInRange(int arg0,int arg1,int arg2){ u8 *state=target_021a2b90; int n=*(int *)(target_021a2b90+0x15c8); if(n<=0) return; ParseTransferDate(0,arg1,arg2,(void *)((s32)(target_021a2b90+0x15d0)+10)); }
