/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StringDestruct main_020b18b4_usa_m2c_records_sweep_sp2p4_volatile
#define OperatorDelete_02002878 target_02002878
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
void OperatorDelete_02002878(void *);

s32 StringDestruct(u32 *arg0) {
    if (((u32) (VOL_FIELD(arg0, u32 *, 0) << 0x1F) >> 0x1F) != 0) {
        OperatorDelete_02002878(VOL_FIELD(arg0, void **, 8));
    }
    return (s32) arg0;
}

