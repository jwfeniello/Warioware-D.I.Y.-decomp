/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SBServerListCleanup main_02074e7c_usa_m2c
#define ArrayFree target_0204f7b8
#define SBServerListAppendServer target_0207432c
#define SBServerListClear target_020744c4
#define SBServerListDisconnect target_02074e18
#define ParseServerIPPort target_020750d8
#define ServerSizeForFlags target_02074f50
#define FullRulesPresent target_02074f7c
#define AllKeysPresent target_02075000
#define ParseServer target_02075148
#define SBAllocServer target_02073f78
#define memcmp target_020a8d1c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 ArrayFree();
 target_020736bc();
 target_020736fc();
 SBServerListAppendServer();
 target_02074458();
 SBServerListClear();
 SBServerListDisconnect();
 ParseServerIPPort();
extern M2C_UNK target_020c7020;
extern s32 ServerSizeForFlags();
extern s32 FullRulesPresent();
extern s32 AllKeysPresent();
extern s32 ParseServer();
s32 target_02073920();
s32 SBAllocServer();
s32 target_02074050();
s32 memcmp();

void main_0207446c_usa_m2c(void *arg0) {
    s32 sp0;
    s32 var_r5;

    var_r5 = M2C_FIELD(arg0, s32 *, 0x7D8);
    if (var_r5 == 0) {
        return;
    }
    sp0 = var_r5;
    if (var_r5 != 0) {
        do {
            var_r5 = target_02073920(var_r5);
            target_020736fc(&sp0);
            sp0 = var_r5;
        } while (var_r5 != 0);
    }
    M2C_FIELD(arg0, s32 *, 0x7D8) = 0;
}

void main_02074314_usa_m2c(s32 arg0) {
    target_02074458(arg0 + 0x4C);
}

void SBServerListCleanup(void *arg0) {
    SBServerListDisconnect();
    SBServerListClear(arg0);
    target_020736bc(arg0);
    if (M2C_FIELD(arg0, s32 *, 4) != 0) {
        ArrayFree();
    }
    M2C_FIELD(arg0, s32 *, 4) = 0;
}

s32 main_02075420_usa_m2c(void *arg0, u8 *arg1, s32 arg2) {
    s32 sp8;
    u16 sp4;
    s32 temp_r0;
    s32 temp_r4;
    s32 temp_r7;
    u8 temp_r8;

    if (arg2 < 1) {
        return 0;
    }
    temp_r8 = *arg1;
    temp_r0 = ServerSizeForFlags(temp_r8);
    if (arg2 < temp_r0) {
        return 0;
    }
    if ((temp_r8 & 0x40) && (AllKeysPresent(arg0, arg1 + temp_r0, arg2 - temp_r0) == 0)) {
        return 0;
    }
    if ((temp_r8 & 0x80) && (FullRulesPresent(arg1 + temp_r0, arg2 - temp_r0) == 0)) {
        return 0;
    }
    if (memcmp(arg1 + 1, &target_020c7020, 4) == 0) {
        return -1;
    }
    ParseServerIPPort(arg0, arg1, arg2, &sp8, &sp4);
    temp_r7 = SBAllocServer(arg0, sp8, sp4);
    if (target_02074050() != 0) {
        return -2;
    }
    temp_r4 = ParseServer(arg0, temp_r7, arg1, arg2, 1);
    SBServerListAppendServer(arg0, temp_r7);
    return temp_r4;
}

