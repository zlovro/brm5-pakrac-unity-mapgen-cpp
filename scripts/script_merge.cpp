//
// Created by lovro on 25/02/2026.
// Copyright (c) 2026 lovro. All rights reserved.
//

#include "script_merge.hpp"

#include <fstream>
#include <map>
#include <ranges>
#include <format>

#include "main.h"

void mergeTiles(const std::vector<std::string> &pFiles)
{
    std::map<typeof(latLonInt::latLon), uint16_t *> tilesData;

    int maxLat = -1000, maxLon = -1000, minLat = 1000, minLon = 1000;

    for (const auto &pStr: pFiles)
    {
        auto path  = std::filesystem::path(pStr);
        auto coord = retrieveCoordinatesFromTileFilePath(path);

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

        constexpr int TILE_VALUE_COUNT = 3601 * 3601;
        constexpr int TILE_SIZE_BYTES  = TILE_VALUE_COUNT * 2;

        tilesData[coord.latLon] = new uint16_t[TILE_VALUE_COUNT];

        std::ifstream file(path, std::ios::binary);
        file.read((char *) tilesData[coord.latLon], TILE_SIZE_BYTES);
        file.close();
    }

    uint16_t *newData = nullptr;

    for (int lat = minLat; lat <= maxLat; lat++)
    {
        for (int lon = minLon; lon <= maxLon; lon++)
        {
            auto coord = latLonInt{.lat = lat, .lon = lon};
            if (!tilesData.contains(coord.latLon))
            {
                goto cleanup;
            }
        }
    } {
        auto tilesWidth  = maxLon + 1 - minLon;
        auto tilesHeight = maxLat + 1 - minLat;

        newData = new uint16_t[tilesHeight * 3600 * tilesWidth * 3600];

        for (int lat = minLat, newY = 0; lat <= maxLat; lat++, newY += 3600)
        {
            for (int lon = minLon, newX = 0; lon <= maxLon; lon++, newX += 3600)
            {
                auto coord    = latLonInt{.lat = lat, .lon = lon};
                auto tileData = tilesData[coord.latLon];

                for (int y = 0; y < 3600; y++)
                {
                    for (int x = 0; x < 3600; x++)
                    {
                        newData[(newY + y) * tilesWidth * 3600 + (newX + x)] = _byteswap_ushort(tileData[y * 3601 + x]);
                    }
                }
            }
        }

        std::ofstream file(std::format("merged_{}-{}_{}-{}.merged.hgt", minLat, maxLat + 1, minLon, maxLon + 1), std::ios::binary);
        file.write((char *) newData, tilesHeight * 3600 * tilesWidth * 3600 * sizeof(uint16_t));
        file.close();
    }

cleanup:
    delete[] newData;

    for (auto t: tilesData | std::views::values)
    {
        delete[] t;
    }
}
