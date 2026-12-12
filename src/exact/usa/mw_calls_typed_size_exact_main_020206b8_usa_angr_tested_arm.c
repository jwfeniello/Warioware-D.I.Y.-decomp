/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateWirelessChannelEventState main_020206b8_usa_angr
#define CopyConnectionSlotData target_0201f248
#define FlagChannelEventMatch target_0201eef0
#define FlagChannelEventPending target_0201ef1c
#define RequestChannelState target_0201ef74
/* NAMES END */
typedef unsigned int u32;
#define NULL 0

typedef _Bool bool;
typedef struct st_20206b8_0 {
    char padding_0[2];
    unsigned short field_2;
    char padding_4[4];
    unsigned short field_8;
    char field_a;
    char padding_b[5];
    unsigned short field_10;
} st_20206b8_0;

extern int FlagChannelEventMatch(unsigned int, int);
extern int FlagChannelEventPending(unsigned int, int);
extern int RequestChannelState(unsigned int, int, unsigned int, st_20206b8_0 *);
extern int CopyConnectionSlotData(unsigned int, int, unsigned int, void *, void *);

void UpdateWirelessChannelEventState(unsigned int a0, st_20206b8_0 *a1, unsigned int a2)
{
    if (a1->field_2)
    {
        RequestChannelState(a0, 5, a2, a1);
        FlagChannelEventPending(a0, 11);
        return;
    }
    switch (a1->field_8)
    {
    case 7:
        CopyConnectionSlotData(a0, 1, a1->field_10, &a1[1].field_2, &a1->field_a);
        break;
    case 9:
        CopyConnectionSlotData(a0, 0, a1->field_10, NULL, NULL);
        break;
    case 26:
        CopyConnectionSlotData(a0, 0, a1->field_10, NULL, NULL);
        break;
    case 0:
        FlagChannelEventMatch(a0, 9);
        break;
    case 2:
        break;
    }
}
