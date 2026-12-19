/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_MOV_WH_Initialize ov030_02240930_usa_DWCi_MOV_WH_Initialize
#define DWCi_MOV_WH_StateInInitialize target_022409c8
/* NAMES END */
typedef unsigned char u8;
extern "C" u8 target_022557c4[];extern "C" int DWCi_MOV_WH_StateInInitialize();
extern "C" int DWCi_MOV_WH_Initialize(){
*(int *)(*(u8 *volatile *)(target_022557c4+4)+0x12a4)=0;
*(int *)(*(u8 *volatile *)(target_022557c4+4)+0x12a0)=0;
*(int *)(*(u8 *volatile *)(target_022557c4+4)+0x48)=0;
*(short *)(*(u8 *volatile *)(target_022557c4+4)+0x50)=0;
*(short *)(*(u8 *volatile *)(target_022557c4+4)+0x52)=1;
*(int *)(*(u8 *volatile *)(target_022557c4+4)+0x54)=0;
*(int *)(*(u8 *volatile *)(target_022557c4+4)+0x0)=0;
*(short *)(*(u8 *volatile *)(target_022557c4+4)+0x4)=0;
*(int *)(*(u8 *volatile *)(target_022557c4+4)+0x4c)=0;
int ok=DWCi_MOV_WH_StateInInitialize();if(ok)ok=1;return ok;
}
