/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define Transfer_IsStatusBit0Set main_020265d0_usa_context
#define IsStatusBit0Set target_02021e24
/* NAMES END */
void IsStatusBit0Set();

/* Game-side wrapper of the Wi-Fi Connection worker: bit 0 of the network
 * status flags for `friend` (GetNetworkStatusFlags); the holder is not
 * used. */
void Transfer_IsStatusBit0Set(int holder, int friend) {
    IsStatusBit0Set(friend);
}
