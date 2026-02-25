//
// Created by lovro on 24/02/2026.
// Copyright (c) 2026 lovro. All rights reserved.
//

#include "script_mkmap.hpp"

#include <cmath>
#include <map>
#include <filesystem>
#include <fstream>
#include <ranges>
#include <vector>

constexpr double EARTH_CIRCUMFERENCE_M       = 40'075'017.0;
constexpr double EARTH_POLAR_CIRCUMFERENCE_M = 40'007'863.0;

typedef struct
{
    latLonInt tileTopLeft,        tileBottomRight;
    int       tileTopWidthMeters, tileBottomWidthMeters, tileMeanWidthMeters;
    int       bboxTopWidthMeters, bboxBottomWidthMeters, bboxMeanWidthMeters;
    int       bboxHeightMeters;

    int tileMaxLat, tileMaxLon, tileMinLat, tileMinLon;

    latLon bboxTopLeft, bboxBottomRight;

    // TODO: merge map data into one big tile.

    std::map<uint32_t, uint16_t *> tilesMap;

    double getWidthAtLatInMeters(float pLat) const
    {
        return std::cos(pLat * std::numbers::pi / 180.0) * (EARTH_CIRCUMFERENCE_M * (bboxBottomRight.lon - bboxTopLeft.lon) / 360.0);
    }

    void calculateBboxSize()
    {
        bboxTopWidthMeters    = (int) getWidthAtLatInMeters(bboxTopLeft.lat);
        bboxBottomWidthMeters = (int) getWidthAtLatInMeters(bboxBottomRight.lat);
        bboxMeanWidthMeters   = (bboxTopWidthMeters + bboxBottomWidthMeters) / 2;

        bboxHeightMeters = (int) (((bboxTopLeft.lat - bboxBottomRight.lat) / 360) * EARTH_POLAR_CIRCUMFERENCE_M);
    }
} mapContext;

void mkmap(const mkmapParams &pParams)
{
    // collect all known tiles and store them in a dictionary.
    mapContext ctx = {};

    ctx.bboxTopLeft     = pParams.topLeft;
    ctx.bboxBottomRight = pParams.bottomRight;

    ctx.calculateBboxSize();

    constexpr int TILE_VALUE_COUNT = 3601 * 3601;
    constexpr int TILE_SIZE_BYTES  = TILE_VALUE_COUNT * 2;

    int maxLat = -1000, maxLon = -1000, minLat = 1000, minLon = 1000;

    for (const auto &e: std::filesystem::directory_iterator("."))
    {
        if (!e.is_regular_file())
        {
            continue;
        }

        auto filePath = e.path();
        auto ext      = filePath.extension().generic_string();
        if (ext == ".hgt")
        {
            auto coord = retrieveCoordinatesFromTileFilePath(filePath);
            if (coord.lat > maxLat)
            {
                maxLat = coord.lat;
            }
            if (coord.lat < minLat)
            {
                minLat = coord.lat;
            }
            if (coord.lon > maxLon)
            {
                maxLon = coord.lon;
            }
            if (coord.lon < minLon)
            {
                minLon = coord.lon;
            }

            std::ifstream file(filePath, std::ios::binary);

            ctx.tilesMap[coord.latLon] = new uint16_t[TILE_VALUE_COUNT];
            file.read((char *) ctx.tilesMap[coord.latLon], TILE_SIZE_BYTES);

            file.close();
        }
    }

    auto lonDeltaM   = (maxLon + 1 - minLon) / 360.0 * EARTH_CIRCUMFERENCE_M;
    int  topWidth    = (int) (std::cos((double) maxLat * std::numbers::pi / 180.0) * lonDeltaM);
    int  bottomWidth = (int) (std::cos((double) (minLat - 1) * std::numbers::pi / 180.0) * lonDeltaM);

    for (auto t: ctx.tilesMap | std::ranges::views::keys)
    {
        latLonInt coords = {.latLon = t};
    }

    // cleanup
    for (auto x: ctx.tilesMap | std::ranges::views::values)
    {
        delete[] x;
    }
}
