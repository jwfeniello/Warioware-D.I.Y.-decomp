/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetObjectFrameEditor ov017_021f8b90_usa_native_null
#define SeekControlAnimationToEnd target_0200e360
#define OpenObjectFrameEditor target_021f8a0c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

class CallbackOwner;
typedef void (CallbackOwner::*Callback)();
extern "C" u32 SeekControlAnimationToEnd(void *);
extern "C" void OpenObjectFrameEditor(void *);

extern "C" void ResetObjectFrameEditor(void *arg0) {
    s32 var_r6;

    M2C_FIELD(arg0, u8 *, 0x58) = (u8) (M2C_FIELD(arg0, u8 *, 0x58) & ~0x80);
    M2C_FIELD(arg0, Callback *, 0xF88C) = 0;
    OpenObjectFrameEditor(arg0);
    SeekControlAnimationToEnd(((u8 *)arg0) + 0xA918);
    SeekControlAnimationToEnd(((u8 *)arg0) + 0x35B0);
    var_r6 = 0;
    do {
        SeekControlAnimationToEnd((void *) ((var_r6 * 0x170) + (s32) (((u8 *)arg0) + 0x2750)));
        var_r6 += 1;
    } while (var_r6 < 0xA);
}

