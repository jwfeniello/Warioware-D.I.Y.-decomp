/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleReply main_0209b748_usa_HandleReply
#define InvokePendingCallback target_0209b680
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern "C" u8 target_021d66cc[];
extern "C" void InvokePendingCallback(int);

// Decodes a reply word (command in bits 8-14, value in bits 0-7) and
// completes the pending request.
extern "C" void HandleReply(int unused, u32 data, int error) {
    u16 cmd = (u16)((data & 0x7f00) >> 8);
    u16 result = data & 0xff;
    if (error != 0) {
        switch (cmd) {
        case 0x61:
        case 0x62:
            result = 1;
            break;
        default:
            result = 2;
            break;
        }
        InvokePendingCallback(result);
        return;
    }
    {
        switch (cmd) {
        case 0x61: {
            u16 *out = *(u16 **)(target_021d66cc + 0x28);
            if (out != 0)
                *out = result;
            result = 0;
            break;
        }
        case 0x60:
            result = 0;
            break;
        case 0x62:
            break;
        case 0x63:
            *(u32 *)(target_021d66cc + 0xc) = 1;
            break;
        }
    }
    InvokePendingCallback(result);
}
