#ifndef HYPERLOGLOG_H
#define HYPERLOGLOG_H

#include <vector>
#include <cmath>
#include <algorithm>
#include <iostream>
#include "generators.h"

class HyperLogLog {
protected:
    int b;
    int m;
    double alphaMM;
    std::vector<int> registers;
    HashFuncGen hasher;

    int get_rank(uint32_t w) {
        if (w == 0) return 32 - b + 1;
        int rank = 1;
        while ((w & 0x80000000) == 0) {
            rank++;
            w <<= 1;
        }
        return rank;
    }

public:
    HyperLogLog(int b_bits, uint32_t seed = 0) : b(b_bits), hasher(seed) {
        m = 1 << b;
        registers.resize(m, 0);

        double alpha;
        switch (m) {
            case 16: alpha = 0.673; break;
            case 32: alpha = 0.697; break;
            case 64: alpha = 0.709; break;
            default: alpha = 0.7213 / (1.0 + 1.079 / m);
        }
        alphaMM = alpha * m * m;
    }

    void add(const std::string& s) {
        uint32_t x = hasher.hash32(s);
        uint32_t j = x >> (32 - b);
        uint32_t w = (x << b);
        
        int rank = get_rank(w);
        if (rank > registers[j]) {
            registers[j] = rank;
        }
    }

    double count() const {
        double sum = 0.0;
        for (int val : registers) {
            sum += std::pow(2.0, -val);
        }
        double E = alphaMM / sum;

        if (E <= 2.5 * m) {
            int V = 0;
            for (int val : registers) {
                if (val == 0) V++;
            }
            if (V > 0) {
                E = m * std::log((double)m / V);
            }
        }
        else if (E > (1.0/30.0) * 4294967296.0) {
            E = -4294967296.0 * std::log(1.0 - E / 4294967296.0);
        }

        return E;
    }
    
    size_t memory_usage() const {
        return registers.size() * sizeof(int);
    }
};

#endif