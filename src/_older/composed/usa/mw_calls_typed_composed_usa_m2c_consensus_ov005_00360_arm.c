/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PackCrateItem ov005_021ef0e0_usa_m2c_consensus_composed
#define gCenterCrateKind target_021a2b80
#define gCenterSteps2 target_02205fa0
#define GetSendBody target_022029dc
#define GetSendBuffer target_0220298c
#define SetCreationHeaderChecksum target_0202d8dc
#define SetCreationBodyChecksum target_0202d914
#define PackCreation target_0220348c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK gCenterSteps2;
extern s32 gCenterCrateKind;
s32 GetSendBody();
void * GetSendBuffer();
void SetCreationHeaderChecksum();
void SetCreationBodyChecksum();
void PackCreation();

void PackCrateItem(void *arg0) {
    struct {
        s32 sp0;
    } frame;

    void *temp_r0;

    temp_r0 = GetSendBuffer(arg0, (void **) gCenterCrateKind, NULL);
    SetCreationHeaderChecksum(temp_r0);
    SetCreationBodyChecksum(temp_r0);
    frame.sp0 = 0;
    PackCreation(arg0, GetSendBody(arg0, (void **) gCenterCrateKind, &frame.sp0), frame.sp0);
    M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&gCenterSteps2, const Copy2 *, 0x360);
}

