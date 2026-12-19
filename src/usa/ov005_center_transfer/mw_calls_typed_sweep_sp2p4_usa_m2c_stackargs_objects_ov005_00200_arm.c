/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StopWiiExchange ov005_021e8f1c_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define StopWiiExchangeAtShelf ov005_021e9320_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define gCenterStepReturnToConnectMenuAfterWii target_022063e8
#define gCenterStepReturnToConnectMenuFromShelf target_02205510
#define EndDelivery target_021faf08
#define CloseLinkThen target_021ffb5c
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
extern SceneCallback gCenterStepReturnToConnectMenuAfterWii;
extern SceneCallback gCenterStepReturnToConnectMenuFromShelf;
#define kReturnToConnectMenuAfterWii gCenterStepReturnToConnectMenuAfterWii  /* 021e8f34 */
#define kReturnToConnectMenuFromShelf gCenterStepReturnToConnectMenuFromShelf  /* 021e9338 */

/* Link guards while the Wii's product is received and while it is
 * stocked. */

void StopWiiExchange(CenterScene *scene) {
    EndDelivery(scene, kReturnToConnectMenuAfterWii);
}

/* The same while the shelf is open. */
void StopWiiExchangeAtShelf(CenterScene *scene) {
    CloseLinkThen(scene, kReturnToConnectMenuFromShelf);
}
