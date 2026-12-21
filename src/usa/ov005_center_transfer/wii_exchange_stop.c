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
