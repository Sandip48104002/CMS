#pragma once
#include <vector>
#include <cstdint>
#include <random>

class CMS {
public:
    int d, w;
    std::vector<std::vector<uint64_t>> table;
    std::vector<uint64_t> seeds;

    CMS(int d_, int w_);
    void update(uint64_t key, uint64_t delta=1);
    uint64_t estimate(uint64_t key) const;
};
