class CallbackOwner;
typedef void (CallbackOwner::*Callback)();

struct CallbackSlots {
    unsigned char reserved[0x5c];
    Callback last;
    unsigned char reserved64[0x10];
    Callback first;
    Callback second;
};

extern "C" void ov007_021e2058_usa_null_callbacks(void *, CallbackSlots *slots) {
    slots->first = 0;
    slots->second = 0;
    slots->last = 0;
}
