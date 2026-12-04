typedef unsigned char u8;
typedef unsigned long long MaskRow;
struct MaskFrame {
    MaskRow rows[64];
};
struct ObjectMasks {
    u8 padding0[8];
    int x, y;
    u8 padding10[0x40];
    int objectIndex, bank;
    u8 padding58[8];
    int frame;
    u8 padding64[0x8c];

};

typedef char CheckObjectHeaderSize[sizeof(ObjectMasks) == 0xf0 ? 1 : -1];

extern "C" int target_02030fec(u8* game, int objectIndex);

static inline int pixelCenter(int fixedPosition) {
    return (fixedPosition + 0x10000000) / 4096 - 65536;
}

// Rectangle endpoints are inclusive. Each set bit represents one opaque pixel.
extern "C" int itcm_01ff9a30_usa_TestMicrogameObjectInRectangle(
    const ObjectMasks* object, u8* game, int x1, int y1, int x2, int y2) {
    int sizeClass = target_02030fec(game, object->objectIndex);
    int centerX = pixelCenter(object->x), centerY = pixelCenter(object->y);
    int side = (sizeClass + 1) * 16;
    int left = x1 - (centerX - side / 2);
    int top = y1 - (centerY - side / 2);
    int right = centerX + side / 2 - 1 - x2;
    int bottom = centerY + side / 2 - 1 - y2;
    if (left >= side || right >= side || top >= side || bottom >= side)
        return 0;
    if (top < 0) top = 0;
    if (bottom < 0) bottom = 0;
    right += 64 - side;
    const MaskFrame (*banks)[5] = reinterpret_cast<const MaskFrame (*)[5]>(object + 1);
    const MaskFrame& mask = banks[object->bank][object->frame];
    for (int y = top; y < side - bottom; ++y) {
        MaskRow row = mask.rows[y];
        if (left > 0) row = (row >> left) << left;
        if (right > 0) row = (row << right) >> right;
        if (row) return 1;
    }
    return 0;
}
