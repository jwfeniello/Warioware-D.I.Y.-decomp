/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartOwnerBroadcast ov030_0223f03c_usa_StartOwnerBroadcast
#define OS_GetOwnerInfo target_02094ca8
#define MemCopyAsm target_020956d8
#define MB_Init target_020a4744
#define HaltForever target_02094ec0
#define StartIrqBroadcastBuffer target_020a4998
#define SetWirelessCallbackLocked target_020a0b04
#define DWCi_MOV_MBP_ChangeState target_0223fa70
#define dwc_mov_mbp_ParentStateCallback target_0223f74c
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;

// Firmware owner profile, as filled by the SDK.
struct OwnerInfo {
    u8 language;
    u8 favoriteColor;
    u8 birthMonth;
    u8 birthDay;
    u16 nickname[11];
    u16 nicknameLength;
    u16 comment[26];
    u16 commentLength;
};

// Profile record handed to the wireless layer.
struct BroadcastProfile {
    u8 color;
    u8 nameLength;
    u16 name[10];
};

struct Settings {
    u16 values[7];
};

extern "C" {
extern u8 *target_022557c0;
void OS_GetOwnerInfo(OwnerInfo *);
void MemCopyAsm(const void *, void *, unsigned);
int MB_Init(void *, BroadcastProfile *, int, int, int);
void HaltForever(void);
void StartIrqBroadcastBuffer(int, int);
void SetWirelessCallbackLocked(void *);
void DWCi_MOV_MBP_ChangeState(int);
void dwc_mov_mbp_ParentStateCallback(void);
}

extern "C" void StartOwnerBroadcast(int a, int b) {
    Settings settings;
    BroadcastProfile profile;
    OwnerInfo owner;
    OS_GetOwnerInfo(&owner);
    profile.color = (profile.color & ~0xf) | (owner.favoriteColor & 0xf);
    profile.nameLength = owner.nicknameLength;
    MemCopyAsm(owner.nickname, profile.name, owner.nicknameLength * 2);
    profile.color &= ~0xf0;
    u8 *state = target_022557c0;
    for (int i = 0; i < 7; ++i)
        settings.values[i] = 0;
    *(Settings *)state = settings;
    *(u8 **)(state + 0x1b140) = state + 0x10040;
    if (MB_Init(*(u8 **)(target_022557c0 + 0x1b140), &profile, a, b, 2))
        HaltForever();
    StartIrqBroadcastBuffer(0x100, 1);
    SetWirelessCallbackLocked((void *)dwc_mov_mbp_ParentStateCallback);
    DWCi_MOV_MBP_ChangeState(1);
}
