/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateObjectAnimationPreviewCycle ov019_021eaed4_usa_field_method_members_raw
#define GetSpriteTileNumber target_0200aa84
#define FillBufferRange target_01ff8398
#define CopyTilesWithDefault target_01ff87cc
#define InterpolateQuadratic target_0200c4e8
#define HasObjectAnimationFrames target_0203099c
#define FindObjectSlotIndex target_02030f50
#define CountObjectAnimations target_02031408
#define GetObjectAnimationByte16 target_02031458
#define CompareObjectAnimationBytes target_02033198
#define FillTileRect target_01ff842c
#define MoveSpriteToObjectPos target_0200f144
#define ClampInt_021e93b8 target_021e93b8
/* NAMES END */
#pragma always_inline on
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;

extern "C" s32 GetSpriteTileNumber(void *);
extern "C" s32 InterpolateQuadratic(s32, s32, s32, s32, s32);
extern "C" s32 HasObjectAnimationFrames(s32, u32, s32);
extern "C" s32 FindObjectSlotIndex(s32, u32);
extern "C" s32 CountObjectAnimations(s32, u32);
extern "C" s32 GetObjectAnimationByte16(s32, u32, s32);
extern "C" s32 CompareObjectAnimationBytes(void *);
extern "C" s32 target_021cb850;
extern "C" void FillBufferRange(void *, s32);
extern "C" void FillTileRect(void *, s32, s32, s32, s32, s32);
extern "C" void CopyTilesWithDefault(void *, s32, s32);
extern "C" void MoveSpriteToObjectPos(void *, void *, s32, s32);
extern "C" void ClampInt_021e93b8(s32 *, s32, s32);

struct Object_0200ea20 {
    void method_0200ea20(s32);
};
struct Flags {
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 bit3 : 1;
    u8 rest : 4;
};
struct Entry {
    u8 pad0[0x2c];
    Flags flags;
    u8 pad2d[0x170 - 0x2d];
};
struct Frame {
    u16 duration;
    u8 pad[10];
};
struct Anim {
    s32 time;          /* e82c */
    u8 pad4[4];
    Flags flags;       /* e834 */
    u8 pad9[0x20 - 9];
    Frame *frames;     /* e84c */
    s32 count;         /* e850 */
    u16 LastDuration() { return frames[count - 1].duration; }
};
struct Self {
    u8 pad0[0x2898];
    u8 sprite[0xd908 - 0x2898];  /* 2898 */
    s16 busy;                    /* d908 */
    u8 padd90a[0xd9a8 - 0xd90a];
    Entry entries[(0xe698 - 0xd9a8) / 0x170];  /* d9a8 */
    u8 pade5e8[0xe698 - 0xd9a8 - sizeof(Entry) * ((0xe698 - 0xd9a8) / 0x170)];
    u8 fader[0xe808 - 0xe698];   /* e698 */
    Object_0200ea20 member;      /* e808 */
    u8 pade809[0xe828 - 0xe809];
    Flags mode;                  /* e828 */
    u8 pade829[3];
    Anim anim;                   /* e82c */
    u8 pade854[0xe8d0 - 0xe854];
    u8 timer[0xeae8 - 0xe8d0];   /* e8d0 */
    u8 waiter[0xebc8 - 0xeae8];  /* eae8 */
    u32 id;                      /* ebc8 */
    s32 index;                   /* ebcc */
    u32 ebd0;
    u8 started;                  /* ebd4 */
    u8 padebd5[0xebe0 - 0xebd5];
    u32 ebe0;
};

extern "C" void UpdateObjectAnimationPreviewCycle(Self *self)
{
    if (self->busy != 0)
        return;
    u32 id = self->id;
    s32 *g = &target_021cb850;
    if (CountObjectAnimations(*g, id) == 1) {
        if (GetObjectAnimationByte16(*g, id, FindObjectSlotIndex(*g, id)) == 1)
            return;
    }
    if (self->mode.bit3) {
        s32 t = self->anim.time / 4096;
        ClampInt_021e93b8(&t, 0, 0x14);
        s32 color = InterpolateQuadratic(t, 0, 0x10, 0, 0x20);
        FillBufferRange(self->sprite, 0);
        FillTileRect(self->sprite, 0, 0, 0x20, color, 1);
        CopyTilesWithDefault(self->sprite, 0x28, GetSpriteTileNumber(self->timer) << 7);
        Anim *anim = &self->anim;
        if (self->anim.time >= anim->frames[anim->count - 1].duration << 12) {
            do {
                self->index = (self->index + 1) % 4;
                self->ebd0 = 0;
                self->ebe0 = 0;
                self->started = 0;
            } while (HasObjectAnimationFrames(*g, id, self->index) == 0);
            MoveSpriteToObjectPos(self->fader, &self->entries[self->index + 5], 10, 4);
            self->anim.flags.bit0 = 1;
        }
        if (self->anim.time <= 0) {
            self->member.method_0200ea20(0);
            self->ebe0 = 0;
            self->started = 1;
        }
    } else {
        if (self->started == 0) {
            self->ebe0 = 0;
            self->started = 1;
        }
        if (CompareObjectAnimationBytes(self->waiter) != 0) {
            self->member.method_0200ea20(1);
            self->anim.flags.bit0 = 0;
            FillBufferRange(self->sprite, 0);
            CopyTilesWithDefault(self->sprite, 0x28, GetSpriteTileNumber(self->timer) << 7);
            self->entries[1].flags.bit0 = 0;
            self->entries[2].flags.bit0 = 0;
        }
    }
}
