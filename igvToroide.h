//
// Created by albat on 28/11/2025.
//

#ifndef PR2B_IGVTOROIDE_H
#define PR2B_IGVTOROIDE_H

#include "Mallas.h"
class igvToroide :public Mallas{
public:
    igvToroide();
    igvToroide(float radiomenor,float radiomayor,int meridianos,int paralelos);
    ~igvToroide();
};


#endif //PR2B_IGVTOROIDE_H