/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ApplySpriteOnce main_02005bbc_usa_context
#define ApplySpriteIfEnabled main_02005b84_usa_context
#define PlaySoundById target_0208e930
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 PlaySoundById();
extern M2C_UNK target_0219f010;

void ApplySpriteOnce(void *arg0, s32 arg1) {
    if (M2C_FIELD(arg0, u8 *, 4) != 0) {
        return;
    }
    PlaySoundById((s32) arg0, arg1);
    M2C_FIELD(arg0, u8 *, 4) = 1U;
}

void ApplySpriteIfEnabled(s32 arg0, s32 arg1) {
    if (M2C_FIELD(&target_0219f010, u8 *, 0xD0) == 0) {
        return;
    }
    PlaySoundById(arg0, arg1);
}

