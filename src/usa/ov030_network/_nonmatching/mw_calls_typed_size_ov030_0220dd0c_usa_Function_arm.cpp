/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MakeUserList ov030_0220dd0c_usa_Function
/* NAMES END */
#include "wwdiy/dwc_core.h"

/* Makes a target of an SSID, unless it is empty. */
#define ADD_TARGET(name, kind)                      \
    do {                                            \
        u8 n = 0;                                   \
        u8 c;                                       \
        while ((c = (name)[n]) != 0) {              \
            target->ssid[n] = c;                    \
            n++;                                    \
            if (n >= 0x20)                          \
                break;                              \
        }                                           \
        if (n != 0) {                               \
            target->length = n;                     \
            target->type = (kind);                  \
            count++;                                \
            target++;                               \
        }                                           \
    } while (0)

/* Lists the SSIDs of the DS's settings (of one, if the mode names it); one
 * made by AOSS has two. Returns how many there are. */
extern "C" u8 MakeUserList(AcSearchWork *search)
{
    u8 count = 0;
    AcTarget *target = search->targets;
    s32 i;

    for (i = 0; i < 3; i++) {
        AcUserSetting *setting = &search->settings[i];
        u32 mode = ((u8 *)search)[0xd0c] & 0xf;        /* .mode */

        if (mode != AC_MODE_ALL && mode != (u32)(i + 1))
            continue;
        if (setting->kind == 0xff)
            continue;
        ADD_TARGET(setting->ssid, i);
        if (setting->kind == 1)
            ADD_TARGET(setting->aossSsid, i + 3);
    }
    return count;
}
