/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReceiveProduct ov005_021e7bc4_usa_m2c_size_composed
#define ReceiveFromPartner target_021ff694
#define gCenterSteps target_02204fa0
#define CheckReceiveStopped target_021fffd8
#define CheckProductKind target_0220139c
#define GetReceiveBuffer target_02202904
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
M2C_UNK ReceiveFromPartner();
extern M2C_UNK gCenterSteps;
s32 CheckReceiveStopped();
s32 CheckProductKind();
void * GetReceiveBuffer();

void ReceiveProduct(void *arg0) {
    struct {
        s32 sp0;
    } frame;

    if ((CheckReceiveStopped() == 0) && (M2C_FIELD(M2C_FIELD(arg0, void **, 0x28E7C), s32 *, 0x5C) == 3)) {
        if (CheckProductKind(arg0) != 0) {
            frame.sp0 = 0;
            ReceiveFromPartner(arg0, 0, GetReceiveBuffer(arg0, M2C_FIELD(arg0, s32 *, 0x25B8), &frame.sp0), frame.sp0);
            M2C_FIELD(arg0, s32 *, 0x2614) = frame.sp0;
            M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&gCenterSteps, const Copy2 *, 0xee8);
        }
    }
}

