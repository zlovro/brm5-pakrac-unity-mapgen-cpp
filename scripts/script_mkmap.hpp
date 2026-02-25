//
// Created by lovro on 24/02/2026.
// Copyright (c) 2026 lovro. All rights reserved.
//

#ifndef MKMAP_HPP
#define MKMAP_HPP
#include "main.h"

typedef struct
{
    latLon topLeft, bottomRight;
    float  resolution;
} mkmapParams;

void mkmap(const mkmapParams &pParams);

#endif //MKMAP_HPP
