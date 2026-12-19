/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SOCL_CreateSocket target_02078780
/* NAMES END */

typedef int s32;
typedef s32 M2C_UNK;

 SOCL_CreateSocket();
extern M2C_UNK target_020c790c;
extern M2C_UNK target_020c7924;

void main_0207a5f4_usa_context(s32 arg0, s32 arg1) {
    if (arg1 == 1) {
        SOCL_CreateSocket((s32) &target_020c7924);
        return;
    }
    SOCL_CreateSocket((s32) &target_020c790c);
}

