/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadShelfHeaders main_0202b44c_usa_m2c_sweep_sp2p4_natural_o2p
#define ClearCreationHeader target_0202d760
#define CheckCreationHeaderStub target_0202d8d8
#define GetSlotWeeklySales target_0202a5a0
#define GetCreationSlotEntry target_0202a350
#define IsCreationHeaderValid target_0202da58
#define LoadCreation target_0202b670
/* NAMES END */
#include "wwdiy/save.h"

void ClearCreationHeader();
void CheckCreationHeaderStub();
int GetSlotWeeklySales();                /* SaveRecord.weeklySales[slot][week] */
int GetCreationSlotEntry();
int IsCreationHeaderValid();
void LoadCreation();

#define SHELF_PLACES 91
#define SALES_WEEKS 12

/* Loads the headers of all creations of a kind on the player's shelf into
 * SaveManager.headers and adds the weekly sales of each; the Center (ov005)
 * shows and sends them. */
void LoadShelfHeaders(SaveManager *manager, int kind) {
    CreationHeader *header;
    int place;
    int week;
    u16 sales;
    u8 *base;

    place = 0;
    do {
        header = &manager->headers[place];
        ClearCreationHeader(header);
        LoadCreation(manager, header, kind, 0, place, GetCreationSlotEntry(manager, kind, 0, place), 1,
                     SAVE_HEADER_SIZE, 0, manager);
        CheckCreationHeaderStub(header);
        IsCreationHeaderValid(header);
        week = 0;
nextWeek:
        sales = GetSlotWeeklySales(manager, kind, place, week);
        /* headers[place].weeklySales[week]; the retail code adds the offsets
         * in this order. */
        base = (u8 *)manager + (place << 8) + (week * 2) + 0x23000;
        week += 1;
        *(u16 *)(base + 0xB4) = sales;
        if (week < SALES_WEEKS) {
            goto nextWeek;
        }
        place += 1;
    } while (place < SHELF_PLACES);
}
