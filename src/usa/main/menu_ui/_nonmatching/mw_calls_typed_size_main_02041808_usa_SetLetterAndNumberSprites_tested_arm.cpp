/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawPackageNumber main_02041808_usa_SetLetterAndNumberSprites
#define SetEntryAnimation target_02011960
#define GetCharacterSpriteWidth target_020406a0
/* NAMES END */
typedef unsigned char u8;
extern "C" {
int GetCharacterSpriteWidth(int);
void SetEntryAnimation(u8 *, int, int);
}

extern "C" void DrawPackageNumber(u8 *control, int style, int letter, u8 *data) {
    if (!(*(u8 **)(control + (0) * 4 + 0x234)))
        return;
    int bank = GetCharacterSpriteWidth(style) == 1;
    SetEntryAnimation((*(u8 **)(control + (0) * 4 + 0x234)), bank, letter - 'a');
    u8 *name = data + 0xcf;
    if (name) {
        for (int i = 2; i <= 5; i++) {
            int pos = i - 2;
            u8 *sprite = (*(u8 **)(control + (i) * 4 + 0x234));
            if (sprite) {
                int c = name[pos];
                if (c)
                    SetEntryAnimation(sprite, bank, c - 'a');
                else
                    SetEntryAnimation(sprite, bank, 0);
            }
        }
    }
    {
        unsigned value = *(unsigned *)(data + 0xd4);
        int divisor = 1;
        for (int i = 7; i < 10; i++)
            divisor *= 10;
        for (int i = 7; i <= 10; i++) {
            u8 *sprite = (*(u8 **)(control + (i) * 4 + 0x234));
            if (sprite)
                SetEntryAnimation(sprite, bank, (value + 1) / divisor % 10);
            divisor /= 10;
        }
    }
    {
        int divisor = 1;
        int value = *(unsigned short *)(data + 0xd8);
        int i;
        if (value > 999)
            value = 999;
        for (i = 12; i < 14; i++)
            divisor *= 10;
        for (i = 12; i <= 14; i++) {
            u8 *sprite = (*(u8 **)(control + (i) * 4 + 0x234));
            if (sprite)
                SetEntryAnimation(sprite, bank, (value) / divisor % 10);
            divisor /= 10;
        }
    }
    if ((*(u8 **)(control + (1) * 4 + 0x234)))
        SetEntryAnimation((*(u8 **)(control + (1) * 4 + 0x234)), bank, 0);
    if ((*(u8 **)(control + (6) * 4 + 0x234)))
        SetEntryAnimation((*(u8 **)(control + (6) * 4 + 0x234)), bank, 0);
    if ((*(u8 **)(control + (11) * 4 + 0x234)))
        SetEntryAnimation((*(u8 **)(control + (11) * 4 + 0x234)), bank, 0);
}