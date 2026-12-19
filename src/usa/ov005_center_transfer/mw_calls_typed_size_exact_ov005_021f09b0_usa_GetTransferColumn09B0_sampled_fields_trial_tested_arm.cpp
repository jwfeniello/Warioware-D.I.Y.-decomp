/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetTransferColumnEntryPtr ov005_021f09b0_usa_GetTransferColumn09B0_v0
/* NAMES END */
typedef unsigned char u8;

struct ColumnLayout {
    u8 prefix[272];
    u8 column[1];
};

struct TransferState {
    u8 pad0[5576];
    volatile int count;
    u8 pad1[7768 - 5580];
    u8 data[1];
};

extern "C" TransferState *target_021a2b90;

extern "C" u8 *GetTransferColumnEntryPtr(void *, int i) {
    TransferState *s = target_021a2b90;
    ColumnLayout *z = 0;
    int width = (int)z->column;
    int off = width * s->count;
    width = i * 4;
    int nv = width;
    off += nv;
    u8 *result = s->data + off;
    if ((unsigned)result & 3)
        result += (4 - (unsigned)result) & 3;
    return result;
}
