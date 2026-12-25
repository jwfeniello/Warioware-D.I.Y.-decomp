#include "wwdiy/dwc_util.h"

void DWCi_SETTINGlConvAddress(const u8 *digits, u8 *address);
int DWC_BACKUPlCheckAddress(const u8 *address);

/* Is the address entered a valid one? None of the four numbers may be above
 * 255 (a blank one counts as 0), and the set bits of a net mask must all
 * come first; the other addresses are checked by DWC_BACKUPlCheckAddress. */
int sceneseteditaddress_isCorrect(void)
{
    u8 *number;
    int i;
    u8 highest[4] = "255";
    int field;
    u8 address[4];
    int j;
    int ended;

    for (i = 0; i < 4; i++) {
        number = &gDwcUtilAddressEntry->digits[i * 3];
        if (number[0] != ' ') {
            for (j = 0; j < 3; j++) {
                if (number[j] > highest[j])
                    return 0;
                if (number[j] < highest[j])
                    break;
            }
        }
    }
    DWCi_SETTINGlConvAddress(gDwcUtilAddressEntry->digits, address);
    DWCi_GetParam2_(&field, 0);
    if (field == 1) {                               /* the net mask */
        ended = 0;
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 8; j++) {
                if (ended) {
                    if (address[i] & (1 << (7 - j)))
                        return 0;
                } else if (!(address[i] & (1 << (7 - j)))) {
                    ended = 1;
                }
            }
        }
        return 1;
    }
    return DWC_BACKUPlCheckAddress(address) ? 1 : 0;
}
