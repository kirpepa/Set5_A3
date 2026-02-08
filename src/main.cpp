#include <iostream>
#include <fstream>
#include <unordered_set>
#include <vector>
#include <iomanip>
#include "hyperloglog.h"
#include "hyperloglog_improved.h"

void run_experiments() {
    const int NUM_EXPERIMENTS = 20;
    const int STREAM_SIZE = 100000;
    const int STEP_PERCENT = 5;
    const int B_BITS = 14;
    
    std::ofstream out("results.csv");
    out << "step_pct,exact_cnt,hll_std_mean,hll_std_sigma,hll_imp_mean,hll_imp_sigma,mem_std,mem_imp\n";

    int steps_count = 100 / STEP_PERCENT;
    std::vector<std::vector<double>> std_estimates(steps_count + 1);
    std::vector<std::vector<double>> imp_estimates(steps_count + 1);
    std::vector<int> exact_counts(steps_count + 1, 0);

    size_t mem_std = 0;
    size_t mem_imp = 0;

    std::cout << "Running " << NUM_EXPERIMENTS << " experiments..." << std::endl;

    for (int exp = 0; exp < NUM_EXPERIMENTS; ++exp) {
        RandomStreamGen streamGen(42 + exp);
        std::vector<std::string> stream = streamGen.generate_batch(STREAM_SIZE);

        HyperLogLog hll_std(B_BITS);
        HyperLogLogImproved hll_imp(B_BITS);
        std::unordered_set<std::string> unique_tracker;

        mem_std = hll_std.memory_usage();
        mem_imp = hll_imp.memory_usage();

        int step_size = (STREAM_SIZE * STEP_PERCENT) / 100;
        int current_step_idx = 0;

        for (int i = 0; i < STREAM_SIZE; ++i) {
            hll_std.add(stream[i]);
            hll_imp.add(stream[i]);
            unique_tracker.insert(stream[i]);

            if ((i + 1) % step_size == 0 || i == STREAM_SIZE - 1) {
                if (exp == 0) {
                    exact_counts[current_step_idx] = unique_tracker.size();
                }
                std_estimates[current_step_idx].push_back(hll_std.count());
                imp_estimates[current_step_idx].push_back(hll_imp.count());
                current_step_idx++;
            }
        }
    }

    for (int i = 0; i < steps_count; ++i) {
        double sum_std = 0, sum_sq_std = 0;
        double sum_imp = 0, sum_sq_imp = 0;
        int N = NUM_EXPERIMENTS;

        for (int j = 0; j < N; ++j) {
            sum_std += std_estimates[i][j];
            sum_imp += imp_estimates[i][j];
        }
        double mean_std = sum_std / N;
        double mean_imp = sum_imp / N;

        for (int j = 0; j < N; ++j) {
            sum_sq_std += std::pow(std_estimates[i][j] - mean_std, 2);
            sum_sq_imp += std::pow(imp_estimates[i][j] - mean_imp, 2);
        }
        double sigma_std = std::sqrt(sum_sq_std / N);
        double sigma_imp = std::sqrt(sum_sq_imp / N);

        int pct = (i + 1) * STEP_PERCENT;
        out << pct << "," << exact_counts[i] << "," 
            << mean_std << "," << sigma_std << ","
            << mean_imp << "," << sigma_imp << ","
            << mem_std << "," << mem_imp << "\n";
    }

    out.close();
    std::cout << "Done. Results saved to results.csv" << std::endl;
}

int main() {
    run_experiments();
    return 0;
}