/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SkipExceptionRecordHeader main_020b6788_usa_m2c_sweep_sp2p4_byte
#define DecodeUnsignedNumber target_020b4a08
/* NAMES END */
#include "wwdiy/nitro_libs.h"

extern u8 *DecodeUnsignedNumber(u8 *data, u32 *number);

#define RECORD_HAS_FRAME_POINTER 0x40

/* The list of ranges in an exception record, behind the description of the
 * stack frame (see ReadFrameRecord). */
u8 *SkipExceptionRecordHeader(u8 *record) {
    u8 flags = *record;
    u32 number;
    u8 *data = DecodeUnsignedNumber(record + 2, &number);

    if (!(flags & RECORD_HAS_FRAME_POINTER)) {
        return data;
    }
    return DecodeUnsignedNumber(data, &number);
}
