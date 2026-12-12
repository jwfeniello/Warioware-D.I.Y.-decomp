/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define EraseScoreNoteAtTouch ov018_021e8490_usa_Function
#define ClampInt_021de4e0 target_021de4e0
#define gMusicEditSong target_021a2c50
#define _s32_div_f target_020b3f68
#define gMusicEditTrack target_021a2c48
#define gMusicEditPatternIndex target_021a2bac
#define PlaySoundEffect target_02005ba4
#define CopyTrackSettingsFromEditor target_021e973c
#define IsSoundSlotEnabled target_021ec084
#define GetTouchHistoryEntry target_02005950
#define GetTouchYRelative_021e6d90 target_021e6d90
#define ApplySpriteOnce target_02005bbc
#define RemoveDuplicateDrumNotes target_021eb550
#define RefreshScoreNoteSprites target_021ea7ec
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

#define F8(p, o) (*(u8 *)((u8 *)(p) + (o)))
#define FS16(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define F32(p, o) (*(s32 *)((u8 *)(p) + (o)))

struct Bits { u8 a : 6; u8 b : 1; };
extern "C" s32 IsSoundSlotEnabled(void *);
extern "C" u16 *GetTouchHistoryEntry(void *, s32);
extern "C" s32 GetTouchYRelative_021e6d90(void *, s32);
extern "C" void ApplySpriteOnce(void *, s32);
extern "C" void PlaySoundEffect(void *, s32);
extern "C" s32 _s32_div_f(s32, s32);
extern "C" void ClampInt_021de4e0(s32 *, s32, s32);
extern "C" void CopyTrackSettingsFromEditor(void *);
extern "C" void RemoveDuplicateDrumNotes(void *, s32);
extern "C" void RefreshScoreNoteSprites(void *);
extern "C" void target_021eac94(void *);
extern "C" void target_021e8754(void *, void *);
extern "C" u8 target_020c97d8[];
extern "C" s32 gMusicEditTrack;
struct RowT { u8 pad[7]; s8 g1[4][32]; s8 g2[4][32]; u8 rest[0x114-0x107]; };
extern "C" RowT *gMusicEditSong;
extern "C" s32 gMusicEditPatternIndex;
#pragma always_inline on
inline s8 *RowGroup2(RowT *rows, s32 i) { return rows[gMusicEditPatternIndex].g2[i]; }

extern "C" void EraseScoreNoteAtTouch(u8 *a, u8 *b)
{
    s32 t[4];
#define v0 t[0]
#define v4 t[1]
#define v8 t[2]
#define vc t[3]
    s32 id, diff, r;
    s32 hit, key, i;

    if (IsSoundSlotEnabled(a) != 0)
        return;
    if (((Bits *)(a + 0x4b8d))->b)
        return;
    id = F8(b, 0x1e);
    diff = FS16(b, 0x10);
    diff = (s16)(*GetTouchHistoryEntry(target_020c97d8, id) - diff);
    r = GetTouchYRelative_021e6d90(b, id);
    if (FS16(a, 0x26c2) == 1) {
        ApplySpriteOnce(a + 0x23484, 0x56);
        v8 = _s32_div_f(diff + 0x60, 0xc);
        ClampInt_021de4e0(&v8, 0, 0xf);
        vc = F32(a, 0x2b74c) + v8;
        ClampInt_021de4e0(&vc, 0, 0x1f);
        hit = 0;
        if (gMusicEditTrack != 4) {
            v4 = _s32_div_f(0x4a - r, 6);
            ClampInt_021de4e0(&v4, 0, 0x18);
            key = v4;
            ClampInt_021de4e0(&vc, 0, 0x1f);
            if (key == gMusicEditSong[gMusicEditPatternIndex].g1[gMusicEditTrack][vc]) {
                PlaySoundEffect(a + 0x2347c, 0x57);
                if (a[0x2b770] == 0) {
                    CopyTrackSettingsFromEditor(a);
                    a[0x2b770] = 1;
                }
                gMusicEditSong[gMusicEditPatternIndex].g1[gMusicEditTrack][vc] = -1;
            }
        } else {
            v0 = _s32_div_f(0x4e - r, 0xb);
            ClampInt_021de4e0(&v0, 0, 0xd);
            s32 k2 = v0;
            for (int i = 0; i < 4; i++) {
                if (k2 != -1 && k2 == RowGroup2(gMusicEditSong, i)[vc]) {
                    if (a[0x2b770] == 0) {
                        CopyTrackSettingsFromEditor(a);
                        a[0x2b770] = 1;
                    }
                    RowGroup2(gMusicEditSong, i)[vc] = -1;
                    hit = 1;
                }
            }
            if (hit) {
                PlaySoundEffect(a + 0x2347c, 0x57);
                RemoveDuplicateDrumNotes(a, vc);
            }
        }
        RefreshScoreNoteSprites(a);
        target_021eac94(a);
    }
    target_021e8754(a, b);
}
