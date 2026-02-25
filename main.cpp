#include <iostream>
#include <argparse/argparse.hpp>

#include <scripts/script_mkmap.hpp>

#include <main.h>

#include "scripts/script_merge.hpp"

latLon retrieveCoordinatesFromGoogleMapsUrl(const std::string &pUrl)
{
    auto i   = pUrl.find('@') + 1;
    auto c   = pUrl.find(',') + 1;
    auto lat = pUrl.substr(i, c - 1 - i);
    auto lon = pUrl.substr(c, pUrl.find(',', c) - c);

    return {std::stof(lat), std::stof(lon)};
}

latLonInt retrieveCoordinatesFromTileFilePath(const std::filesystem::path &pName)
{
    auto      filename = pName.filename().replace_extension().generic_string();
    latLonInt coord    = {
        std::stoi(filename.substr(1, 2)),
        std::stoi(filename.substr(4))
    };

    if (filename[0] == 's')
    {
        coord.lat = -coord.lat;
    }

    if (filename[3] == 'w')
    {
        coord.lon = -coord.lon;
    }

    return coord;
}

int main(int argc, char *argv[])
{
    argparse::ArgumentParser program("brm5pkc-mapgen");

    argparse::ArgumentParser subMerge("merge");
    subMerge.add_argument("inputFiles").nargs(argparse::nargs_pattern::any);

    argparse::ArgumentParser subMkMap("mkmap");
    subMkMap.add_argument("--topLat").scan<'g', float>();
    subMkMap.add_argument("--leftLon").scan<'g', float>();
    subMkMap.add_argument("--bottomLat").scan<'g', float>();
    subMkMap.add_argument("--rightLon").scan<'g', float>();

    subMkMap.add_argument("--topg-url", "--topLeftGoogleMapsUrl");
    subMkMap.add_argument("--botg-url", "--bottomRightGoogleMapsUrl");

    subMkMap.add_argument("--res", "--resolution").required().help("The map will be sampled at this resolution (meters)").scan<'g', float>();

    program.add_subparser(subMkMap);
    program.add_subparser(subMerge);

    try
    {
        program.parse_args(argc, argv);

        if (program.is_subcommand_used(subMkMap))
        {
            auto params = mkmapParams{
                .resolution = subMkMap.get<float>("resolution")
            };

            if (subMkMap.is_used("--topLeftGoogleMapsUrl"))
            {
                params.topLeft     = retrieveCoordinatesFromGoogleMapsUrl(subMkMap.get("--topLeftGoogleMapsUrl"));
                params.bottomRight = retrieveCoordinatesFromGoogleMapsUrl(subMkMap.get("--bottomRightGoogleMapsUrl"));
            }
            else
            {
            }


            mkmap(params);
        }
        else if (program.is_subcommand_used(subMerge))
        {
            mergeTiles(subMerge.get<std::vector<std::string> >("inputFiles"));
        }
        else
        {
        }
    } catch (const std::exception &err)
    {
        std::cerr << err.what() << std::endl;

        if (program.is_subcommand_used(subMkMap))
        {
            std::cerr << subMkMap;
        }
        else
        {
            std::cerr << program;
        }

        return 1;
    }

    return 0;
}
