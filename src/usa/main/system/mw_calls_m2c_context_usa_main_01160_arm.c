/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define Transfer_IsFriendRecordUsed main_020265d0_usa_context
#define IsFriendRecordUsed target_02021e24
/* NAMES END */
void IsFriendRecordUsed();

/* Game-side wrapper of the Wi-Fi Connection worker: bit 0 of the network
 * status flags for `friend` (GetFriendRecordFlags); the holder is not
 * used. */
void Transfer_IsFriendRecordUsed(int holder, int friend) {
    IsFriendRecordUsed(friend);
}
