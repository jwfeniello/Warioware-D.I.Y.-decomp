/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define sceneseteditaddress_isCorrect ov030_02234b8c_usa_ValidateIpAddressMask
#define gAddressOctetLimit target_0224eb2c
#define DWC_BACKUPlCheckAddress target_022147d0
#define DWCi_SETTINGlConvAddress target_0223d040
#define gDwcUtilAddressEntry target_02255744
#define DWCi_GetParam2_ target_0222de88
/* NAMES END */
#include "wwdiy/dwc_util.h"

extern "C" {
extern u8 gAddressOctetLimit[];                        /* "255" */
void DWCi_SETTINGlConvAddress(u8 *digits, u8 *address, void *, int);
int DWC_BACKUPlCheckAddress(u8 *address);

/* Is the address entered a valid one? None of the four numbers may be above
 * 255 (a blank one counts as 0), and the set bits of a net mask must all
 * come first; the other addresses are checked by DWC_BACKUPlCheckAddress.
 * Every early return gives 0. */
int sceneseteditaddress_isCorrect(void) {
    u8 limit[4];
    int field;
    u8 address[4];
    limit[0] = gAddressOctetLimit[0];
    limit[1] = gAddressOctetLimit[1];
    limit[2] = gAddressOctetLimit[2];
    limit[3] = gAddressOctetLimit[3];
    u8 *entry = (u8 *)gDwcUtilAddressEntry;
    u8 *digits = entry + 8;
    int group = 0;
    int first = 0;
    int digit = limit[3];
    do {
        u8 *number = digits + first;
        if (digits[first] != ' ') {
            int j = 0;
            u8 *highest = limit;
            do {
                digit = number[j];
                if (digit > *highest)
                    return 0;
                if (digit < *highest)
                    break;
                j++;
                highest++;
            } while (j < 3);
        }
        group++;
        first += 3;
    } while (group < 4);
    DWCi_SETTINGlConvAddress(entry + 8, address, entry, digit);
    DWCi_GetParam2_(&field, 0);
    if (field == 1) {                               /* the net mask */
        int ended = 0;
        int n = 0;
        u8 *byte = address;
        do {
            u8 bits = *byte;
            int k = 0;
            do {
                if (ended) {
                    if (bits & (1 << (7 - k)))
                        return 0;
                } else if (!(bits & (1 << (7 - k)))) {
                    ended = 1;
                }
                k++;
            } while (k < 8);
            n++;
            byte++;
        } while (n < 4);
        return 1;
    }
    return DWC_BACKUPlCheckAddress(address) != 0;
}

}
