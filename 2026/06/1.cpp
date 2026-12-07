#include <array>
#include <charconv>
#include <format>
#include <fstream>
#include <print>
#include <stdexcept>
#include <string>
#include <string_view>
#include <unordered_map>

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

void InsertEdge(std::array<unsigned int, 4>& firstEdges, unsigned int first, unsigned int second)
{
    for (auto& slot : firstEdges)
    {
        if (slot == 0)
        {
            slot = second + 1;
            return;
        }
        if (slot == second + 1)
        {
            return;
        }
    }
    throw std::runtime_error(std::format("No empty slot available to insert edge for edge {}-{}", first, second));
}


int main()
{
    std::unordered_map<unsigned int, std::array<unsigned int, 4>> allEdges;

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
                InsertEdge(allEdges[first], first, second);
                InsertEdge(allEdges[second], second, first);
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

    // Find corners
    unsigned int currentDistance = 1;
    std::vector<unsigned int> seeds;
    std::unordered_map<unsigned int, unsigned int> shortestDistances;
    std::unordered_map<unsigned int, unsigned int> edgeCountHistogram;
    for (auto const& [key, edges] : allEdges)
    {
        unsigned int nonZeroEdges = 0;
        for (auto edge : edges)
        {
            if (edge == 0)
            {
                break;
            }
            ++nonZeroEdges;
        }
        ++edgeCountHistogram[nonZeroEdges];
        if (nonZeroEdges == 2)
        {
            for (auto edge : edges)
            {
                if (edge == 0)
                {
                    break;
                }
                seeds.push_back(edge - 1);
            }
            std::println("Corner found: {}", key);
            shortestDistances[key] = currentDistance;
        }
    }
    std::println("Total edges found: {}", allEdges.size());
    std::println("Edge count histogram:");
    for (auto const& [count, frequency] : edgeCountHistogram)
    {
        std::println("Edges: {}, Frequency: {}", count, frequency);
    }

    std::vector<unsigned int> newSeeds;
    unsigned int lastProcessedSeed = 0;
    for (;;)
    {
        ++currentDistance;
        unsigned int seedsProcessed = 0;
        for (auto seed : seeds)
        {
            auto& distance = shortestDistances[seed];
            if (distance > 0 && distance <= currentDistance)
            {
                // We've already done this seed.
                continue;
            }
            distance = currentDistance;
            for (auto edge : allEdges[seed])
            {
                if (edge == 0)
                {
                    break;
                }
                newSeeds.push_back(edge - 1);
            }
            ++seedsProcessed;
            lastProcessedSeed = seed;
        }
        std::println("Current distance: {}, seeds = {}, processed = {}", currentDistance, seeds.size(), seedsProcessed);
        if (newSeeds.empty())
        {
            std::println("Last processed seed must be the center: {}", lastProcessedSeed);
            return 0;
        }
        std::swap(seeds, newSeeds);
        newSeeds.clear();
    }
}
