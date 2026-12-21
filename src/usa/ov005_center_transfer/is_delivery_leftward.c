#include "wwdiy/center_exchange.h"
extern CenterDelivery gCenterDeliveries[];

/* Whether the carrier walks from right to left: the route's own direction,
 * turned round when the product comes in. */
int IsDeliveryLeftward(CenterScene *scene) {
    unsigned int route;
    unsigned char returns;
    unsigned char leftward;
    route = scene->deliveryRoute;
    returns = scene->deliveryReturns;
    leftward = *(unsigned char *)&gCenterDeliveries[route];   /* incoming */
    if (((unsigned int)(leftward) != (unsigned int)(returns))) {
    } else {
    }
    return (((unsigned int)(leftward) != (unsigned int)(returns)) ? 1 : 0);
}
