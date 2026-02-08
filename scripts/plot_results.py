import pandas as pd
import matplotlib.pyplot as plt
import numpy as np

def plot_hll_analysis(filename='results.csv'):
    try:
        data = pd.read_csv(filename)
    except FileNotFoundError:
        print(f"Error: File {filename} not found. Run the C++ simulation first.")
        return

    step_pct = data['step_pct']
    exact = data['exact_cnt']
    
    
    plt.figure(figsize=(10, 6))
    plt.plot(exact, exact, 'k--', label='True Cardinality (F_t)', linewidth=1.5)
    plt.plot(exact, data['hll_std_mean'], 'b-o', label='Standard HLL E(N_t)', markersize=4, alpha=0.8)
    plt.title('Stage 2: Standard HLL Accuracy')
    plt.xlabel('True Unique Elements (F_t)')
    plt.ylabel('Estimated Cardinality (N_t)')
    plt.legend()
    plt.grid(True)
    plt.savefig('graph1_std_accuracy.png')
    plt.close()

    plt.figure(figsize=(10, 6))
    plt.plot(step_pct, exact, 'k--', label='True Cardinality')
    plt.plot(step_pct, data['hll_std_mean'], 'b-', label='Mean Estimate E(N_t)')
    plt.fill_between(step_pct, 
                     data['hll_std_mean'] - data['hll_std_sigma'], 
                     data['hll_std_mean'] + data['hll_std_sigma'], 
                     color='blue', alpha=0.2, label='E(N_t) ± σ')
    
    plt.title('Stage 2: Standard HLL Stability (Sigma)')
    plt.xlabel('Stream Processed (%)')
    plt.ylabel('Cardinality')
    plt.legend()
    plt.grid(True)
    plt.savefig('graph2_std_stability.png')
    plt.close()


    plt.figure(figsize=(10, 6))
    plt.plot(exact, exact, 'k--', label='True Cardinality (F_t)', linewidth=1.5)
    plt.plot(exact, data['hll_imp_mean'], 'g-x', label='Improved HLL E(N_t)', markersize=4, alpha=0.8)
    plt.title('Stage 4: Improved HLL Accuracy')
    plt.xlabel('True Unique Elements (F_t)')
    plt.ylabel('Estimated Cardinality (N_t)')
    plt.legend()
    plt.grid(True)
    plt.savefig('graph3_imp_accuracy.png')
    plt.close()

    plt.figure(figsize=(10, 6))
    plt.plot(step_pct, exact, 'k--', label='True Cardinality')
    plt.plot(step_pct, data['hll_imp_mean'], 'g-', label='Mean Estimate E(N_t)')
    plt.fill_between(step_pct, 
                     data['hll_imp_mean'] - data['hll_imp_sigma'], 
                     data['hll_imp_mean'] + data['hll_imp_sigma'], 
                     color='green', alpha=0.2, label='E(N_t) ± σ')
    
    plt.title('Stage 4: Improved HLL Stability (Sigma)')
    plt.xlabel('Stream Processed (%)')
    plt.ylabel('Cardinality')
    plt.legend()
    plt.grid(True)
    plt.savefig('graph4_imp_stability.png')
    plt.close()

    mem_std = data['mem_std'].iloc[0]
    mem_imp = data['mem_imp'].iloc[0]
    reduction = (1 - mem_imp / mem_std) * 100
    
    print(f"=== Memory Analysis ===")
    print(f"Standard HLL Memory: {mem_std} bytes")
    print(f"Improved HLL Memory: {mem_imp} bytes")
    print(f"Reduction: {reduction:.2f}%")

if __name__ == "__main__":
    plot_hll_analysis()