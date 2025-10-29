#include "../include/cms.h"
#include <algorithm>

static std::mt19937_64 rng(12345);

uint64_t hash_with_seed(uint64_t x, uint64_t seed) {
    x ^= seed + 0x9e3779b97f4a7c15ULL + (x<<6) + (x>>2);
    x ^= x >> 33;
    x *= 0xff51afd7ed558ccdULL;
    x ^= x >> 33;
    x *= 0xc4ceb9fe1a85ec53ULL;
    x ^= x >> 33;
    return x;
}

CMS::CMS(int d_, int w_) : d(d_), w(w_) {
    table.assign(d, std::vector<uint64_t>(w, 0));
    seeds.resize(d);
    for(int i=0;i<d;i++) seeds[i] = rng();
}

void CMS::update(uint64_t key, uint64_t delta) {
    for(int i=0;i<d;i++){
        uint64_t h = hash_with_seed(key, seeds[i]);
        int idx = h % w;
        table[i][idx] += delta;
    }
}

uint64_t CMS::estimate(uint64_t key) const {
    uint64_t mn = UINT64_MAX;
    for(int i=0;i<d;i++){
        uint64_t h = hash_with_seed(key, seeds[i]);
        int idx = h % w;
        mn = std::min(mn, table[i][idx]);
    }
    return mn == UINT64_MAX ? 0 : mn;
}
