#ifndef HYPERLOGLOG_IMP_H
#define HYPERLOGLOG_IMP_H

#include "hyperloglog.h"

class HyperLogLogImproved {
private:
    int b;
    int m;
    double alphaMM;
    std::vector<uint8_t> registers;
    HashFuncGen hasher;

    int get_rank64(uint64_t w) {
        if (w == 0) return 64 - b + 1;
        int rank = 1;
        while ((w & 0x8000000000000000ULL) == 0) {
            rank++;
            w <<= 1;
        }
        return rank;
    }

public:
    HyperLogLogImproved(int b_bits, uint32_t seed = 0) : b(b_bits), hasher(seed) {
        m = 1 << b;
        registers.resize(m, 0);
        double alpha = 0.7213 / (1.0 + 1.079 / m);
        alphaMM = alpha * m * m;
    }

    void add(const std::string& s) {
        uint64_t x = hasher.hash64(s);
        uint32_t j = x >> (64 - b);
        uint64_t w = x << b;
        
        uint8_t rank = (uint8_t)get_rank64(w);
        if (rank > registers[j]) {
            registers[j] = rank;
        }
    }

    double count() const {
        double sum = 0.0;
        for (uint8_t val : registers) {
            sum += std::pow(2.0, -val);
        }
        double E = alphaMM / sum;

        if (E <= 2.5 * m) {
            int V = 0;
            for (uint8_t val : registers) if (val == 0) V++;
            if (V > 0) E = m * std::log((double)m / V);
        }
        
        return E;
    }

    size_t memory_usage() const {
        return registers.size() * sizeof(uint8_t);
    }
};

#endif