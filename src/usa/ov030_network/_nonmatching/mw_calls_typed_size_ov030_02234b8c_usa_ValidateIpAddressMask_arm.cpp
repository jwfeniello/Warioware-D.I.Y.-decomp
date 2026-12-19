/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ValidateIpAddressMask ov030_02234b8c_usa_ValidateIpAddressMask
#define DWCi_SETTINGlConvAddress target_0223d040
#define DWCi_GetParam2_ target_0222de88
#define DWC_BACKUPlCheckAddress target_022147d0
/* NAMES END */
typedef unsigned char u8;

extern "C" {
extern u8 target_0224eb2c[];
extern u8 *target_02255744;
void DWCi_SETTINGlConvAddress(u8 *, u8 *, u8 *, int);
void DWCi_GetParam2_(int *, int);
int DWC_BACKUPlCheckAddress(u8 *);
}

// Checks the four 3-digit address octets (blank = space) against "255",
// then the derived mask: in mode 1 its set bits must form one leading run.
extern "C" int ValidateIpAddressMask(void) {
    u8 limit[4];
    int mode;
    u8 mask[4];
    limit[0] = target_0224eb2c[0];
    limit[1] = target_0224eb2c[1];
    limit[2] = target_0224eb2c[2];
    limit[3] = target_0224eb2c[3];
    u8 *state = target_02255744;
    u8 *entry = state + 8;
    int i = 0;
    int off = 0;
    int last = limit[3];
    do {
        u8 *p = entry + off;
        if (entry[off] != 0x20) {
            int j = 0;
            u8 *k = limit;
            do {
                last = p[j];
                if (last > *k)
                    return 0;
                if (last < *k)
                    break;
                j++;
                k++;
            } while (j < 3);
        }
        i++;
        off += 3;
    } while (i < 4);
    DWCi_SETTINGlConvAddress(state + 8, mask, state, last);
    DWCi_GetParam2_(&mode, 0);
    if (mode == 1) {
        int ended = 0;
        int n = 0;
        u8 *m = mask;
        do {
            u8 b = *m;
            int k = 0;
            do {
                if (ended) {
                    if (b & (1 << (7 - k)))
                        return 0;
                } else if (!(b & (1 << (7 - k)))) {
                    ended = 1;
                }
                k++;
            } while (k < 8);
            n++;
            m++;
        } while (n < 4);
        return 1;
    }
    return DWC_BACKUPlCheckAddress(mask) != 0;
}
