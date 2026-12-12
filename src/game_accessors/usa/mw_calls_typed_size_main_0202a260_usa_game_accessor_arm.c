/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AreAllStatusesCompleteFirst main_0202a260_usa_game_accessor
/* NAMES END */
struct StatusBlock { unsigned char reserved[0xa94]; unsigned char status[]; };
struct StatusLimits { int first; int reserved[2]; int second; };
extern const struct StatusLimits target_020c0df0;

int AreAllStatusesCompleteFirst(const struct StatusBlock *block) {
    int index;
    int count = target_020c0df0.first;

    for (index = 0; index < count; ++index) {
        if (block->status[index] != 3) return 0;
    }
    return 1;
}
