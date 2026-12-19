/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define keyboard10_exchangeBack ov030_0222ce50_usa_m2c
#define keyboard_exchangeBack ov030_0222b3a8_usa_m2c
#define keyboard_changeColor target_0222b92c
#define keyboard10_changeColor target_0222d298
/* NAMES END */

typedef unsigned char u8;
typedef signed char s8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 keyboard_changeColor();
 keyboard10_changeColor();
extern void *target_022556bc;
extern void *target_022556c0;

void keyboard10_exchangeBack(s8 arg0) {
    if (arg0 == M2C_FIELD(target_022556c0, s8 *, 0x62)) {
        return;
    }
    keyboard10_changeColor(arg0, 1);
    keyboard10_changeColor(M2C_FIELD(target_022556c0, s8 *, 0x62), 0);
    M2C_FIELD(target_022556c0, s8 *, 0x62) = arg0;
}

void keyboard_exchangeBack(s8 arg0) {
    if (arg0 == M2C_FIELD(target_022556bc, s8 *, 0x11F)) {
        return;
    }
    keyboard_changeColor(arg0, 1);
    keyboard_changeColor(M2C_FIELD(target_022556bc, s8 *, 0x11F), 0);
    M2C_FIELD(target_022556bc, s8 *, 0x11F) = arg0;
}

