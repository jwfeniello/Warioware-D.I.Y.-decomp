/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SaveSongUndoSnapshot ov018_021f4584_usa_m2c_records_members_sweep_sp2p4_byte
#define SaveSongUndoSnapshotNoAnim ov018_021f4620_usa_m2c_records_members_sweep_sp2p4_natural
#define SaveSongUndoSnapshotFromSource ov018_021f46b4_usa_m2c_records_members_sweep_sp2p4_byte
#define SetSpriteAnimationIndex target_0200aa2c
#define MemCopyAsm target_020956d8
#define gMusicSong target_021a2c1c
#define UpdateAnimationTimer target_0200d814
/* NAMES END */
typedef unsigned int u32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;

struct Data_SetSpriteAnimationIndex_arg0 {
    u8 padding_0[28];
    u32 field_1c;
    u8 padding_20[12];
    u32 field_2c;
    u8 padding_30[72];
    s16 field_78;
};
struct Data_UpdateAnimationTimer_arg0 {
    u8 padding_0[36];
    u32 field_24;
};
struct Data_func_02031e90_arg0 {
    u8 padding_0[1];
    u8 field_1;
    u8 field_2;
};
struct Data_func_ov018_021f4584_arg0 {
    u8 padding_0[133608];
    u8 field_209e8;
    u8 field_209e9;
};
struct Data_func_ov018_021f4620_arg0 {
    u8 padding_0[133608];
    u8 field_209e8;
    u8 field_209e9;
};
struct Data_func_ov018_021f46b4_arg0 {
    u8 padding_0[133608];
    u8 field_209e8;
    u8 field_209e9;
    u8 padding_209ea[6753];
    u8 field_2244b;
};
extern struct Data_func_02031e90_arg0 *gMusicSong;
void SetSpriteAnimationIndex(struct Data_SetSpriteAnimationIndex_arg0 *, s16);
void UpdateAnimationTimer(struct Data_UpdateAnimationTimer_arg0 *);
void MemCopyAsm(u16 *, u32, u32);

void SaveSongUndoSnapshot(struct Data_func_ov018_021f4584_arg0 *arg0) {
    MemCopyAsm((u16 *) gMusicSong, (u32) (&arg0->padding_0[0x1E8] + 0x1C800), 0x19E7U);
    UpdateAnimationTimer(((void *)arg0) + 0xCB00);
    if ((arg0->field_209e8 == 0) && (arg0->field_209e9 == 0)) {
        SetSpriteAnimationIndex((struct Data_SetSpriteAnimationIndex_arg0 *) (&arg0->padding_0[0x3A4] + 0xC800), 0x192);
    } else if (arg0->field_209e9 != 0) {
        SetSpriteAnimationIndex((struct Data_SetSpriteAnimationIndex_arg0 *) (&arg0->padding_0[0x3A4] + 0xC800), 0x193);
    }
    arg0->field_209e8 = 1;
    arg0->field_209e9 = 0;
}

void SaveSongUndoSnapshotNoAnim(struct Data_func_ov018_021f4620_arg0 *arg0) {
    MemCopyAsm((u16 *) gMusicSong, (u32) (&arg0->padding_0[0x1E8] + 0x1C800), 0x19E7U);
    if ((arg0->field_209e8 == 0) && (arg0->field_209e9 == 0)) {
        SetSpriteAnimationIndex((struct Data_SetSpriteAnimationIndex_arg0 *) (&arg0->padding_0[0x3A4] + 0xC800), 0x192);
    } else if (arg0->field_209e9 != 0) {
        SetSpriteAnimationIndex((struct Data_SetSpriteAnimationIndex_arg0 *) (&arg0->padding_0[0x3A4] + 0xC800), 0x193);
    }
    arg0->field_209e8 = 1;
    arg0->field_209e9 = 0;
}

void SaveSongUndoSnapshotFromSource(struct Data_func_ov018_021f46b4_arg0 *arg0) {
    if (arg0->field_2244b != 0) {
        MemCopyAsm((u16 *) (&arg0->padding_0[0x264] + 0x20800), (u32) (&arg0->padding_0[0x1E8] + 0x1C800), 0x19E7U);
    } else {
        MemCopyAsm((u16 *) gMusicSong, (u32) (&arg0->padding_0[0x1E8] + 0x1C800), 0x19E7U);
    }
    UpdateAnimationTimer(((void *)arg0) + 0xCB00);
    if ((arg0->field_209e8 == 0) && (arg0->field_209e9 == 0)) {
        SetSpriteAnimationIndex((struct Data_SetSpriteAnimationIndex_arg0 *) (&arg0->padding_0[0x3A4] + 0xC800), 0x192);
    } else if (arg0->field_209e9 != 0) {
        SetSpriteAnimationIndex((struct Data_SetSpriteAnimationIndex_arg0 *) (&arg0->padding_0[0x3A4] + 0xC800), 0x193);
    }
    arg0->field_209e8 = 1;
    arg0->field_209e9 = 0;
}

