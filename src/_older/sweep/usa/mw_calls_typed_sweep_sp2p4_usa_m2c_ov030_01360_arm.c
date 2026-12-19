/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_MOV_MBP_MemInit ov030_0223effc_usa_m2c_sweep_sp2p4_byte
#define gMovMbp target_022557c0
#define DWCi_MOV_WH_MemInit target_0223fc94
/* NAMES END */

typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 DWCi_MOV_WH_MemInit();
extern u16 *gMovMbp;

void DWCi_MOV_MBP_MemInit(u16 *arg0) {
    gMovMbp = arg0;
    DWCi_MOV_WH_MemInit(((void *)arg0) + 0x1B160);
    M2C_FIELD(gMovMbp, s32 *, 0x1B140) = 0;
    M2C_FIELD(gMovMbp, s32 *, 0x1B144) = 0;
}

