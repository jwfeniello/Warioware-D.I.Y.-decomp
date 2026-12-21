#include "wwdiy/dwc_move.h"

/* Saves the edited connection in its slot and in the flash memory; the
 * addresses that are obtained automatically are saved as 0.0.0.0. */
extern "C" void DWCi_SETTINGlSet()
{
    SettingWork *work = gDwcUtilSettings;
    /* The saved slots and the edited one, with the flags after it, are all
     * 0x100 bytes; retail addresses everything from the edited setting. */
    struct Edited {
        ApSetting setting;
        u8 netmask[4];
        u8 index, autoAddress, autoDns;
    } *edit = (Edited *)&work->edit;
    ApSetting *slot = &work->saved[edit->index].setting;
    *(ApSettingBytes *)slot = *(ApSettingBytes *)&edit->setting;
    if (edit->autoAddress) {
        MI_CpuFill8(slot->ip, 0, 4);
        MI_CpuFill8(slot->gateway, 0, 4);
        slot->netmaskLength = 0;
    } else {
        MI_CpuCopy8(edit->setting.ip, slot->ip, 4);
        MI_CpuCopy8(edit->setting.gateway, slot->gateway, 4);
        slot->netmaskLength = DWCi_BACKUPlConvMaskCidr(edit->netmask);
    }
    if (edit->autoDns)
        MI_CpuFill8(slot->dnsPrimary, 0, 8);
    else
        MI_CpuCopy8(edit->setting.dnsPrimary, slot->dnsPrimary, 8);
    setting_write(edit->index);
}
