#ifndef GENERATORS_H
#define GENERATORS_H

#include <string>
#include <vector>
#include <random>
#include <algorithm>
#include "murmur3.h"

class RandomStreamGen {
private:
    std::mt19937 gen;
    std::uniform_int_distribution<> len_dist;
    std::uniform_int_distribution<> char_dist;
    const std::string chars = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-";

public:
    RandomStreamGen(unsigned int seed = 42) : gen(seed), len_dist(1, 30), char_dist(0, 62) {}

    std::string next() {
        int len = len_dist(gen);
        std::string s;
        s.reserve(len);
        for (int i = 0; i < len; ++i) {
            s += chars[char_dist(gen)];
        }
        return s;
    }

    std::vector<std::string> generate_batch(size_t count) {
        std::vector<std::string> batch;
        batch.reserve(count);
        for(size_t i=0; i<count; ++i) batch.push_back(next());
        return batch;
    }
};

class HashFuncGen {
private:
    uint32_t seed;
public:
    HashFuncGen(uint32_t s) : seed(s) {}

    uint32_t hash32(const std::string& s) const {
        return MurmurHash3_x86_32(s.data(), s.size(), seed);
    }
    
    uint64_t hash64(const std::string& s) const {
        return MurmurHash3_x64_64(s.data(), s.size(), seed);
    }
};

#endif