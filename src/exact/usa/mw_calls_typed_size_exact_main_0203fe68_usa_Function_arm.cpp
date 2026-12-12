/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateUnlockRowSprites main_0203fe68_usa_Function
#define SetEntryAnimation target_02011960
#define gSaveManager target_021a2d24
#define SetSpriteAnimationIndex target_0200aa2c
#define IsItemRowObtained target_02029620
/* NAMES END */
typedef unsigned char u8;
typedef int s32;

struct Entry {
    u8 head[0xc8];
    u8 tail[0x170 - 0xc8];
};

struct Self {
    u8 pad0[0x89b4];
    Entry entries[5];
    u8 pad90e4[0x9984 - 0x90e4];
    s32 flag;
    s32 mode;
};

extern "C" {
extern u8 gSaveManager[];
void SetEntryAnimation(Entry *p, s32 a, s32 b);
void SetSpriteAnimationIndex(u8 *p, s32 v);
s32 IsItemRowObtained(u8 *g, s32 a, s32 i);
}

extern "C" void UpdateUnlockRowSprites(Self *self)
{
    s32 mode = self->mode;
    if (mode == 2) {
        mode = 0;
    }
    for (s32 i = 0; i < 5; i++) {
        Entry *b = &self->entries[i];
        SetEntryAnimation(b, mode, 0);
        if (self->flag == 0 && mode == 1) {
            SetEntryAnimation(b, self->mode, 0);
            if (gSaveManager[0x2a82 + i] == 0) {
                SetSpriteAnimationIndex(b->tail, 0xa4);
            } else if (IsItemRowObtained(gSaveManager, 0, i) == 0) {
                SetEntryAnimation(b, 2, 0);
            }
        }
    }
}
