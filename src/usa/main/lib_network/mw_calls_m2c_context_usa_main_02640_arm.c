/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gti2CheckKeepAlive main_0206c43c_usa_context
#define gti2CheckPendingAck main_0206c400_usa_context
#define gti2CreateSocket target_0206e8f8
#define gti2SendKeepAlive target_0206e43c
#define gti2SendAck target_0206e598
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 gti2CreateSocket();
extern s32 gti2SendKeepAlive();
extern s32 gti2SendAck();

s32 gti2CheckKeepAlive(void *arg0, s32 arg1) {
    if (((u32) (arg1 - M2C_FIELD(arg0, s32 *, 0x88)) > 0x7530U) && (gti2SendKeepAlive(arg0) == 0)) {
        return 0;
    }
    return 1;
}

s32 gti2CheckPendingAck(void *arg0, s32 arg1) {
    if (M2C_FIELD(arg0, s32 *, 0x90) == 0) {
        return 1;
    }
    if (((u32) (arg1 - M2C_FIELD(arg0, s32 *, 0x94)) > 0x64U) && (gti2SendAck(arg0) == 0)) {
        return 0;
    }
    return 1;
}

void main_0206c608_usa_context(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    gti2CreateSocket((void **) arg0, (s8 *) arg1, arg2, arg3, arg4, 0);
}

