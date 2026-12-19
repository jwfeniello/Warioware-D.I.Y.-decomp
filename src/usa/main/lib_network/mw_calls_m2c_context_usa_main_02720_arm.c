/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gti2SendAppReliable target_0206e100
#define gti2SendAppUnreliable target_0206e4a0
/* NAMES END */

typedef int s32;

 gti2SendAppReliable();
 gti2SendAppUnreliable();

void main_0206e840_usa_context(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (arg3 != 0) {
        gti2SendAppReliable((void *) arg0, arg1, arg2);
        return;
    }
    gti2SendAppUnreliable((void *) arg0, (s32 *) arg1, arg2);
}

