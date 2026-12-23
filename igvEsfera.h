#ifndef __IGV_ESFERA
#define __IGV_ESFERA

#include "Mallas.h"

/**
 * Los objetos de esta clase representan esferas en 3D
 */
class igvEsfera : public Mallas
{
public:
    // Constructores y destructor
    igvEsfera();
    igvEsfera(float radio, int meridianos, int paralelos);
    ~igvEsfera();
};

#endif   // __IGV_ESFERA
