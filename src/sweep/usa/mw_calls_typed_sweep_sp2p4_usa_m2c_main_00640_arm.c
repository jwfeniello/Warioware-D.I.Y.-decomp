/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetSampledValueByte main_02018490_usa_m2c_sweep_sp2p4_byte
#define UpdateSampledValue target_02017f24
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 UpdateSampledValue();

u8 GetSampledValueByte(void *arg0) {
    if (((u32) (M2C_FIELD(arg0, u8 *, 0x1034) << 0x1F) >> 0x1F) != 0) {
        UpdateSampledValue(((void *)arg0) + 0xFD4);
    }
    return M2C_FIELD(arg0, u8 *, 0xFD4);
}

