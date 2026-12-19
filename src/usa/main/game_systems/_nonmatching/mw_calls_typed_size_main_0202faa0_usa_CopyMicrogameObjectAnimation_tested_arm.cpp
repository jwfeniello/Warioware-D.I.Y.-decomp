/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyMicrogameObjectAnimation main_0202faa0_usa_CopyMicrogameObjectAnimation
#define GetObjectSize target_02030fec
#define CopyNameWithAlternateSuffix target_02031a70
#define MemCopy32 target_020955c4
#define GetObjectArtFrameCount target_02031458
#define CreateObjectAnimation target_0202ed94
#define IsObjectAnimationNameTaken target_020318e8
#define AppendAnimationFrame target_0202eed8
#define GetSavedArtRate target_0202e5f0
#define SetSavedArtRate target_0202e5d4
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
extern "C" {
int GetObjectArtFrameCount(u8 *, int, int), CreateObjectAnimation(u8 *, int, int),
    IsObjectAnimationNameTaken(u8 *, u8 *, int, int), AppendAnimationFrame(u8 *, int, int);
u8 GetObjectSize(u8 *, int), GetSavedArtRate(u8 *, int);
void SetSavedArtRate(u8 *, int, u8), CopyNameWithAlternateSuffix(u8 *, u8 *, u8 *, int),
    MemCopy32(u8 *, u8 *, unsigned);
}

extern "C" int CopyMicrogameObjectAnimation(u8 *dest, u8 *source, int from, int to, int fromAnim,
                                            int toAnim) {
    if (!source)
        return 0;
    if (from < 0 || from >= 15)
        return 0;
    if (to < 0 || to >= 15)
        return 0;
    if (fromAnim < 0 || fromAnim >= 4)
        return 0;
    if (toAnim < 0 || toAnim >= 4)
        return 0;
    if (!GetObjectArtFrameCount(source, from, fromAnim))
        return 0;
    if (!CreateObjectAnimation(dest, to, toAnim))
        return 0;
    int so = from * 0x88, d = to * 0x88, da = toAnim * 0x1c, sa = fromAnim * 0x1c;
    CopyNameWithAlternateSuffix(dest, source + 0xb11f + so + sa, dest + 0xb11f + d + da, 0);
    {
        int pass = 0;
        if (pass < 4) {
            do {
                if (IsObjectAnimationNameTaken(dest, source + 0xb11f + d + da, to, toAnim))
                    CopyNameWithAlternateSuffix(dest, source + 0xb11f + d + da,
                                                dest + 0xb11f + d + da, 1);
                ++pass;
            } while (pass < 4);
        }
    }
    int sourceSize = GetObjectSize(source, from), destSize = GetObjectSize(dest, to);
    SetSavedArtRate(dest + 0xb104 + d, toAnim, GetSavedArtRate(source + 0xb104 + so, fromAnim));
    if (sourceSize != destSize)
        return 0;
    int side = source[0xb104 + so] + 1;
    MemCopy32(source + 0x3104 + source[so + sa + 0xb11b] * 128,
              dest + 0x3104 + dest[d + da + 0xb11b] * 128, (u16)(side * side) * 128);
    for (int i = 1; i < source[so + sa + 0xb11a]; ++i) {
        if (!AppendAnimationFrame(dest, to, toAnim))
            return 0;
        int side = source[so + 0xb104] + 1;
        MemCopy32(source + 0x3104 + source[so + sa + i + 0xb11b] * 128,
                  dest + 0x3104 + dest[d + da + i + 0xb11b] * 128, (u16)(side * side) * 128);
    }
    return 1;
}