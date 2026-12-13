/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResolveScriptVariableOperandU8 main_0204c6d4_usa_typed_values
#define gTutorialScript target_021cc990
#define GetScriptVariableSlot target_02048db8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define NULL 0

extern s32 gTutorialScript;
u8 target_0204c6d4(void **, u8 *, u32 *);
void * GetScriptVariableSlot(M2C_UNK *, u32);

struct TaggedValue { u32 kind; union { s32 word; s16 half; s8 signedByte; u8 unsignedByte; } data; };

u8 ResolveScriptVariableOperandU8(void **context, u8 *destination, const struct TaggedValue *value) {
    s8 index;
    u32 kind;

    if (value == NULL) {
        return *destination;
    }
    kind = value->kind;
    switch (kind) {
    default:
        break;
    case 0:
        *destination = (u8) value->data.word;
        break;
    case 1:
        *destination = (u8) value->data.word;
        break;
    case 2:
        *destination = (u8) value->data.half;
        break;
    case 3:
        *destination = (u8) value->data.signedByte;
        break;
    case 4:
        *destination = (u8) value->data.unsignedByte;
        break;
    case 6:
        index = (s8) value->data.signedByte;
        if (((s32) index >= 0) && ((s32) index < 8)) {
            target_0204c6d4(context, destination, GetScriptVariableSlot(&gTutorialScript, (u8) index));
        }
        break;
    }
    return *destination;
}
