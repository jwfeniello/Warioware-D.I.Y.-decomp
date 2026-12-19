/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_Http_ReallocBuffer ov030_02211dfc_usa_field_widths
#define MemCopyAsm target_020956d8
#define str_FREE_buf_buffer target_0224f604
#define str_ALLOC_newptr target_0224f618
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

M2C_UNK MemCopyAsm();
extern M2C_UNK str_FREE_buf_buffer;
extern M2C_UNK str_ALLOC_newptr;

s32 DWCi_Http_ReallocBuffer(s8 *arg0, void *arg1, s32 arg2) {
    M2C_UNK (*temp_r7)(M2C_UNK *, s8 *, M2C_UNK);
    s8 *temp_r0;

    temp_r7 = M2C_FIELD(arg0, M2C_UNK (**)(M2C_UNK *, s8 *, M2C_UNK), 0x1014);
    s8 *(*allocate)(M2C_UNK *,s32) = M2C_FIELD(arg0, s8 *(**)(M2C_UNK *, s32), 0x1010);
    if (arg2 <= 0) {
        return 0;
    }
    temp_r0 = allocate(&str_ALLOC_newptr, M2C_FIELD(arg1, u32 *, 0xC) + arg2);
    if (temp_r0 == NULL) {
        return 0;
    }
    MemCopyAsm(M2C_FIELD(arg1, s8 **, 0), temp_r0, M2C_FIELD(arg1, u32 *, 0xC));
    temp_r7(&str_FREE_buf_buffer, M2C_FIELD(arg1, s8 **, 0), 0);
    if (temp_r0 == NULL) {
        return 0;
    }
    M2C_FIELD(arg1, s32 *, 4) = (s32) (M2C_FIELD(arg1, s32 *, 4) + (temp_r0 - M2C_FIELD(arg1, s8 **, 0)));
    M2C_FIELD(arg1, u32 *, 0xC) = (u32) (M2C_FIELD(arg1, u32 *, 0xC) + arg2);
    M2C_FIELD(arg1, s8 **, 0) = temp_r0;
    M2C_FIELD(arg1, s8 **, 8) = &temp_r0[M2C_FIELD(arg1, u32 *, 0xC)];
    return 1;
}
