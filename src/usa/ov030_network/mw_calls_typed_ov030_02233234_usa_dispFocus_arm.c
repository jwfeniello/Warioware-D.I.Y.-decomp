/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define scenesetaplist_dispFocus ov030_02233234_usa_dispFocus
#define scenesetaplist_dispFocus_data_0224ead0 target_0224ead0
#define scenesetaplist_dispFocus_data_0224ead4 target_0224ead4
#define scenesetaplist_dispFocus_data_0224ead2 target_0224ead2
#define DWCi_FOCUSlDisp target_0222a0a8
/* NAMES END */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

extern u8 target_02255738;extern u16 scenesetaplist_dispFocus_data_0224ead0[],scenesetaplist_dispFocus_data_0224ead4[],scenesetaplist_dispFocus_data_0224ead2[];extern void DWCi_FOCUSlDisp(int,int,int,int);

void scenesetaplist_dispFocus(void){u32 i=target_02255738;DWCi_FOCUSlDisp(i<4?2:3,scenesetaplist_dispFocus_data_0224ead0[i*4],scenesetaplist_dispFocus_data_0224ead4[i*4],scenesetaplist_dispFocus_data_0224ead2[i*4]);}
