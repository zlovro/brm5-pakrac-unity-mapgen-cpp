//
// Created by lovro on 24/02/2026.
// Copyright (c) 2026 lovro. All rights reserved.
//

#ifndef MAIN_H
#define MAIN_H

#include <cstdint>
#include <string>
#include <filesystem>

typedef union latLonInt
{
    struct
    {
        int lat: 16;
        int lon: 16;
    };

    uint32_t latLon;
} latLonInt;

typedef struct latLon
{
    float lat, lon;

    static latLon fromLatLonInt(latLonInt pCoord)
    {
        return latLon{.lat = (float) pCoord.lat, .lon = (float) pCoord.lon};
    }

    latLon operator-(const latLon &pB) const
    {
        return {lat - pB.lat, lon - pB.lon};
    }
} latLon;


typedef struct
{
    int x, y;
} point;

static_assert(sizeof(latLonInt) == sizeof(uint32_t));

latLon retrieveCoordinatesFromGoogleMapsUrl(const std::string &pUrl);
latLonInt retrieveCoordinatesFromTileFilePath(const std::filesystem::path& pName);

#endif //MAIN_H
