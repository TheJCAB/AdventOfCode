#include <array>
#include <charconv>
#include <cassert>
#include <format>
#include <fstream>
#include <print>
#include <ranges>
#include <stdexcept>
#include <string>
#include <string_view>
#include <unordered_map>
#include <unordered_set>

unsigned int ReadNumber(std::string_view& str)
{
    unsigned int result;
    auto [ptr, ec] = std::from_chars(str.data(), str.data() + str.size(), result, 10);
    if (ec != std::errc{})
    {
        throw std::system_error(std::make_error_code(ec), "Failed to parse number");
    }
    str = str.substr(ptr - str.data());
    return result;
}

struct Light
{
    std::array<unsigned int, 4> edgesPlus1;
    int                         x = -1;
    int                         y = -1;
};

void InsertEdge(Light& firstLight, unsigned int first, unsigned int second)
{
    for (auto& edgePlus1 : firstLight.edgesPlus1)
    {
        if (edgePlus1 == 0)
        {
            edgePlus1 = second + 1;
            return;
        }
        if (edgePlus1 == second + 1)
        {
            return;
        }
    }
    throw std::runtime_error(std::format("No empty slot available to insert edge for edge {}-{}", first, second));
}

/*
bool ProcessEdge(Light& seedLight, Light& edgeLight)
{
    auto const maxSeedX = seedLight.x + (seedLight.xPlus1 ? 1 : 0);
    auto const maxSeedY = seedLight.y + (seedLight.yPlus1 ? 1 : 0);
    if (edgeLight.x == -1 || edgeLight.y == -1)
    {
        if (seedLight.xMinus1 || seedLight.yMinus1)
        {
            // Too fuzzy to do.
            return false;
        }

        // We're sweeping from (0,0) onwards, so all new edges are all positive from the seed.
        // We don't yet know if this edge is along the X or the Y, so we give it the appropriate center and fuzz factors.
        // If seedX is indeterminate A or A+1 (xPlus1 is true), then edgeX can be:
        //   A   if edge is along the Y axis, or
        //   A+1 if edge is along the X axis and seed was at A or edge is along the Y axis and seed was at A+1, or 
        //   A+2 if edge is along the X axis and seed was at A+1.
        // If seedX is determinate at A (xPlus1 is false), then edgeX can be:
        //   A   if edge is along the Y axis, or
        //   A+1 if edge is along the X axis.
        edgeLight.x = maxSeedX;
        edgeLight.y = maxSeedY;
        edgeLight.xPlus1  = true;
        edgeLight.yPlus1  = true;
        edgeLight.xMinus1 = seedLight.xPlus1;
        edgeLight.yMinus1 = seedLight.yPlus1;
        return true;
    }
    auto const minSeedX = seedLight.x - (seedLight.xMinus1 ? 1 : 0);
    auto const minSeedY = seedLight.y - (seedLight.yMinus1 ? 1 : 0);
    auto const minEdgeX = edgeLight.x - (edgeLight.xMinus1 ? 1 : 0);
    auto const minEdgeY = edgeLight.y - (edgeLight.yMinus1 ? 1 : 0);
    if (minSeedX == minEdgeX)
    {
        if (edgeLight.xMinus1)
        {
            edgeLight.xMinus1 = false;
        }
        else
        {
            if (!edgeLight.xPlus1)
            {
                std::println("Inconsistent edge state: Seed X {}, {}, {}, Edge X {}, {}, {}", seedLight.x, seedLight.xMinus1, seedLight.xPlus1, edgeLight.x, edgeLight.xMinus1, edgeLight.xPlus1);
            }
            assert(edgeLight.xPlus1);
            ++edgeLight.x;
            edgeLight.xPlus1 = false;
        }
    }
    if (minSeedY == minEdgeY)
    {
        if (edgeLight.yMinus1)
        {
            edgeLight.yMinus1 = false;
        }
        else
        {
            assert(edgeLight.yPlus1);
            --edgeLight.y;
            edgeLight.yMinus1 = false;
        }
    }
    if (maxSeedX == minEdgeX)
    {
        if (seedLight.xPlus1)
        {
            seedLight.xMinus1 = false; // Can't be.
        }
        if (edgeLight.xMinus1)
        {
            --edgeLight.x;
            edgeLight.xMinus1 = false;
        }
    }
    else if (maxSeedX < minEdgeX)
    {
        if (seedLight.xPlus1)
        {
            seedLight.x       = maxSeedX;
            seedLight.xPlus1  = false;
        }
        edgeLight.x       = minEdgeX;
        edgeLight.xPlus1  = false;
        edgeLight.xMinus1 = false;
        edgeLight.y       = seedLight.y;
        edgeLight.yPlus1  = seedLight.yPlus1;
        edgeLight.yMinus1 = false;
        return true;
    }
    if (maxSeedY == minEdgeY)
    {
        if (seedLight.yPlus1)
        {
            seedLight.yMinus1 = false; // Can't be.
        }
        if (edgeLight.yMinus1)
        {
            --edgeLight.y;
            edgeLight.yMinus1 = false;
        }
    }
    else if (maxSeedY < minEdgeY)
    {
        if (seedLight.yPlus1)
        {
            seedLight.y       = maxSeedY;
            seedLight.yPlus1  = false;
        }
        edgeLight.y       = minEdgeY;
        edgeLight.yPlus1  = false;
        edgeLight.yMinus1 = false;
        edgeLight.x       = seedLight.x;
        edgeLight.xPlus1  = seedLight.xPlus1;
        edgeLight.xMinus1 = false;
        return true;
    }
    return true;
}
*/

int main()
{
    std::unordered_map<unsigned int, Light> allLights;

    {
        auto file = std::ifstream("input.txt");
        for (std::string lineString; std::getline(file, lineString); )
        {
            std::string_view line = lineString;
            auto const first = ReadNumber(line);
            if (line.empty() || line.front() != '-')
            {
                continue;
            }
            line.remove_prefix(1);
            for (;;)
            {
                auto const second = ReadNumber(line);
                InsertEdge(allLights[first], first, second);
                InsertEdge(allLights[second], second, first);
                if (line.empty() || line.front() != ',')
                {
                    break;
                }
                line.remove_prefix(1);
            }
            if (!line.empty())
            {
                throw std::runtime_error(std::format("Unexpected characters at the end of line: {}", line));
            }
        }
    }
    std::println("Total lights found: {}", allLights.size());

    // Find an arbitrary corner and set it to (0,0).
    // The two connected lights will be arbitrarily set to represent the two positive coordinate directions.
    std::unordered_set<unsigned int> seeds;
    for (auto& [key, light] : allLights)
    {
        unsigned int nonZeroEdges = 0;
        for (auto edgePlus1 : light.edgesPlus1)
        {
            if (edgePlus1 == 0)
            {
                break;
            }
            ++nonZeroEdges;
        }
        if (nonZeroEdges == 2)
        {
            std::println("Corner found: {}", key);
            // Fix the coordinates of this corner light.
            light.x = 0;
            light.y = 0;
            // Pick the directions of the two adjacent lights, arbitrarily.
            // Those will be the first "seeds".
            // The rest will be processed in successive diagonals.
            auto const edgeX = light.edgesPlus1[0] - 1;
            auto const edgeY = light.edgesPlus1[1] - 1;
            auto& lightX = allLights[edgeX];
            auto& lightY = allLights[edgeY];
            for (auto& edgePlus1 : lightX.edgesPlus1)
            {
                if (edgePlus1 == key + 1)
                {
                    edgePlus1 = 0;
                    break;
                }
            }
            for (auto& edgePlus1 : lightY.edgesPlus1)
            {
                if (edgePlus1 == key + 1)
                {
                    edgePlus1 = 0;
                    break;
                }
            }
            lightX.x = 1;
            lightX.y = 0;
            lightY.x = 0;
            lightY.y = 1;
            seeds.insert(edgeX);
            seeds.insert(edgeY);
            break;
        }
    }

    // Calculate the light coordinates starting from the arbitrary corner and directions set up above.
    // The seed will always be a diagonal of lights with known coordinates.
    // On each pass we will calculate the next diagonal of new lights.
    // Each new light is connected to two seeds, except on the edges where it may only have one seed.
    // On the edges, we'll use the other new light connected to the same seed in order to determine direction.
    for (;;)
    {
        // Capture the new digonal of lights based on the current seeds.
        struct TempLight
        {
            // seedPlus1 is set when we initialize this light from its first seed, then cleared when we merge the second seed.
            unsigned int seedPlus1 = 0;
            int x = -1;
            int y = -1;
        };
        std::unordered_map<unsigned int, TempLight> newLights;
        for (auto seed : seeds)
        {
            auto& seedLight = allLights[seed];
            for (auto& edgePlus1 : allLights[seed].edgesPlus1)
            {
                if (edgePlus1 == 0)
                {
                    continue;
                }
                if (seeds.find(edgePlus1 - 1) != seeds.end())
                {
                    edgePlus1 = 0;
                    continue;
                }
                auto& edgeLight = newLights[edgePlus1 - 1];
                if (edgeLight.seedPlus1 == 0)
                {
                    std::println("Creating new seed[{}] {},{} edge[{}]", seed, seedLight.x, seedLight.y, edgePlus1 - 1);
                    edgeLight.x    = seedLight.x;
                    edgeLight.y    = seedLight.y;
                    edgeLight.seedPlus1 = seed + 1;
                }
                else
                {
                    std::println("Merging seed[{}] {},{} into edge[{}] {},{}", seed, seedLight.x, seedLight.y, edgePlus1 - 1, edgeLight.x, edgeLight.y);
                    edgeLight.x    = std::max(edgeLight.x, seedLight.x);
                    edgeLight.y    = std::max(edgeLight.y, seedLight.y);
                    edgeLight.seedPlus1 = 0;
                }
            }
        }
        // Remove the edges from the new lights back to the seeds. We don't need them anymore and they get in the way.
        for (auto& [key, newLight] : newLights)
        {
            auto& light = allLights[key];
            for (auto& edgePlus1 : light.edgesPlus1)
            {
                if (edgePlus1 != 0 && seeds.find(edgePlus1 - 1) != seeds.end())
                {
                    edgePlus1 = 0;
                }
            }
        }
        seeds.clear();
        if (newLights.empty())
        {
            break;
        }
        // Find the new lights that lie on the edges.
        // They only had a single seed so we need to examine the other new light connected to the seed.
        // If the other new light was vertical, this one will be horizontal, and viceversa.
        for (auto& [key, edgeNewLight] : newLights)
        {
            seeds.insert(key);
            if (edgeNewLight.seedPlus1 != 0)
            {
                // It's on the edge so it only had the one seed.
                auto& seedLight = allLights[edgeNewLight.seedPlus1 - 1];
                for (auto& otherEdgePlus1 : seedLight.edgesPlus1)
                {
                    if (otherEdgePlus1 == 0 || otherEdgePlus1 == key + 1)
                    {
                        continue;
                    }
                    auto& otherEdgeLight = newLights[otherEdgePlus1 - 1];
                    if (otherEdgeLight.x > seedLight.x)
                    {
                        edgeNewLight.y = seedLight.y + 1;
                    }
                    else
                    {
                        if (otherEdgeLight.y <= seedLight.y)
                        {
                            std::println("Unexpected condition: otherEdgeLight[{}].y <= seedLight[{}].y ({},{} <= {},{})", otherEdgePlus1 - 1, edgeNewLight.seedPlus1 - 1, otherEdgeLight.x, otherEdgeLight.y, seedLight.x, seedLight.y);
                        }
                        assert(otherEdgeLight.y > seedLight.y);
                        edgeNewLight.x = seedLight.x + 1;
                    }
                    break;
                }
            }
            auto& edgeLight = allLights[key];
            edgeLight.x = edgeNewLight.x;
            edgeLight.y = edgeNewLight.y;
        }
        std::println("Current seeds = {}", seeds.size());
    }

    // All the light coordinates have now been calculated.

    // What we got from our laying out of the lights:
    // Origin is light 1 (x1, y1)
    // Basis vectors from light 1 to light 2 (x12, y12) and light 3 (x13, y13)
    int x1 = allLights[1].x;
    int y1 = allLights[1].y;
    int x12 = allLights[2].x - x1;
    int y12 = allLights[2].y - y1;
    int x13 = allLights[3].x - x1;
    int y13 = allLights[3].y - y1;

    // What the puzzle asks for:
    // Origin is light 1 (ax1, ay1)
    // Basis vectors from light 1 to light 2 (ax12, ay12) and light 3 (ax13, ay13)
    int ax1 = 47;
    int ay1 = 30;
    int ax12 = 29 - ax1;
    int ay12 = 59 - ay1;
    int ax13 = 56 - ax1;
    int ay13 = 35 - ay1;

    // From the beginning, from first principles, we need to figure out a rotation + mirroring transformation
    // that maps the two basis vectors (x12, y12) and (x13, y13) to (ax12, ay12) and (ax13, ay13).
    // (A, B) * (x12) = (ax12)
    // (C, D)   (y12)   (ax13)
    // and
    // (A, B) * (x13) = (ax13)
    // (C, D) * (y13) = (ay13)
    //
    // A * x12 + B * y12 == ax12
    // A * x13 + B * y13 == ax13
    // C * x12 + D * y12 == ay12
    // C * x13 + D * y13 == ay13
    //
    // then
    //
    //    A * x12 * x13 + B * y12 * x13 == ax12 * x13
    // -  A * x13 * x12 + B * y13 * x12 == ax13 * x12
    //    -------------------------------------------
    //    B * y12 * x13 - B * y13 * x12 == ax12 * x13 - ax13 * x12
    // 
    //    A * x12 * y13 + B * y12 * y13 == ax12 * y13
    // -  A * x13 * y12 + B * y13 * y12 == ax13 * y12
    //    -------------------------------------------
    //    A * x12 * y13 - A * x13 * y12 == ax12 * y13 - ax13 * y12
    // 
    //    C * x12 * x13 + D * y12 * x13 == ay12 * x13
    // -  C * x13 * x12 + D * y13 * x12 == ay13 * x12
    //    -------------------------------------------
    //    D * y12 * x13 - D * y13 * x12 == ay12 * x13 - ay13 * x12
    // 
    //    C * x12 * y13 + D * y12 * y13 == ay12 * y13
    // -  C * x13 * y12 + D * y13 * y12 == ay13 * y12
    //    -------------------------------------------
    //    C * x12 * y13 - C * x13 * y12 == ay12 * y13 - ay13 * y12
    //
    // so
    // 
    int A = (ax12 * y13 - ax13 * y12) / (x12 * y13 - x13 * y12);
    int B = (ax12 * x13 - ax13 * x12) / (y12 * x13 - y13 * x12);
    int C = (ay12 * y13 - ay13 * y12) / (x12 * y13 - x13 * y12);
    int D = (ay12 * x13 - ay13 * x12) / (y12 * x13 - y13 * x12);

    std::println("Light 1    = ({}, {}) => ({}, {})", x1, y1, ax1, ay1);
    std::println("Rotation + mirror matrix:");

    std::println("| A B | = | {} {} |", A, B);
    std::println("| C D | = | {} {} |", C, D);

    int x2026 = allLights[2026].x;
    int y2026 = allLights[2026].y;
    std::println("Light 2026 = ({}, {}) => ({}, {})", x2026, y2026, A * (x2026 - x1) + B * (y2026 - y1) + ax1, C * (x2026 - x1) + D * (y2026 - y1) + ay1);
}
