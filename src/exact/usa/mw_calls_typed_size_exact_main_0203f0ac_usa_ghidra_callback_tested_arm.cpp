typedef unsigned char u8;
class CallbackOwner;
typedef void (CallbackOwner::*Callback)(u8 *);
extern "C" int target_0202c054(...);
extern "C" u8 target_021a2d24[];
extern "C" u8 target_021a5d24[];

extern "C" void main_0203f0ac_usa_ghidra_callback(u8 *self)
{
    if (!target_0202c054(target_021a2d24, target_021a5d24))
        return;
    if (*(Callback *)(self + 0x99d0)) {
        CallbackOwner *owner = *(CallbackOwner **)(self + 0x58);
        if (owner)
            (owner->*(*(Callback *)(self + 0x99d0)))(self);
    }
    *(Callback *)(self + 0x8938) = 0;
}
