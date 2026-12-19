/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define strcmp target_020ab570
#define gsifree target_0205122c
#define ProcessIncomingReplies target_02073340
#define QueueNextQueries target_02073564
#define sb_server_StringHash_02073ec0 target_02073ec0
#define OperatorDelete_020b1754 target_020b1754
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 gsifree();
 target_02072db8();
 ProcessIncomingReplies();
 target_020734d4();
 QueueNextQueries();
 sb_server_StringHash_02073ec0();
 OperatorDelete_020b1754();
extern M2C_UNK target_020c6b8c;
s32 strcmp();

void main_02073634_usa_m2c(s32 *arg0, s32 *arg1) {
    OperatorDelete_020b1754(*arg0, *arg1);
}

s32 main_020729d0_usa_m2c(s32 arg0) {
    if ((strcmp(arg0, M2C_FIELD(&target_020c6b8c, s32 *, 0x7C)) == 0) || (strcmp(arg0, M2C_FIELD(&target_020c6b8c, s32 *, 0x80)) == 0)) {
        return 1;
    }
    return 0;
}

void main_02073648_usa_m2c(s32 *arg0) {
    gsifree(*arg0);
}

void main_02073624_usa_m2c(s32 *arg0) {
    sb_server_StringHash_02073ec0(*arg0);
}

void main_020735a4_usa_m2c(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        return;
    }
    ProcessIncomingReplies(arg0, 0);
    target_020734d4(arg0);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x1C) > 0) {
        QueueNextQueries(arg0);
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) != 0) {
        return;
    }
    M2C_FIELD(arg0, M2C_UNK (**)(void *, M2C_UNK, M2C_UNK, s32), 0x44)(arg0, 2, 0, M2C_FIELD(arg0, s32 *, 0x48));
}

void main_02073094_usa_m2c(s32 arg0) {
    target_02072db8(arg0 + 0x14);
    target_02072db8(arg0 + 8);
}

