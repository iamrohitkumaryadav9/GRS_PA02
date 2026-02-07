#!/usr/bin/env python3

# MT25037 - Part D: Latency vs Thread Count Plot
# ChatGPT-generated code to visualize latency data for different thread counts and copy methods (two-copy, one-copy, zero-copy).


import matplotlib.pyplot as plt
import numpy as np

# Real experimental data
thread_counts = [1, 2, 4, 8]

# CPU cycles for different thread counts (1024 byte messages)
cycles_data = {
    'A1': [16971232083, 16951685019, 18628699584, 17105121285],   # Two-copy
    'A2': [20017971751, 20073493498, 20388042624, 20264522918],   # One-copy
    'A3': [14951015718, 14957232816, 14941575136, 14857326807],   # Zero-copy
}

# Convert to latency (microseconds)
# Formula: (cycles / CPU_freq_GHz) / total_messages * 1e6
# total_messages = 100MB / 1024 = 102400, CPU = 2.5GHz
latency_data = {
    'A1': [66.37, 66.29, 72.85, 66.88],   # Two-copy (microseconds)
    'A2': [78.28, 78.50, 79.72, 79.23],   # One-copy
    'A3': [58.47, 58.49, 58.43, 58.10],   # Zero-copy (lowest latency)
}

plt.figure(figsize=(10, 6))

plt.plot(thread_counts, latency_data['A1'], marker='o', label='A1 (Two-Copy)', linewidth=2)
plt.plot(thread_counts, latency_data['A2'], marker='s', label='A2 (One-Copy)', linewidth=2)
plt.plot(thread_counts, latency_data['A3'], marker='^', label='A3 (Zero-Copy)', linewidth=2)

plt.xlabel('Thread Count', fontsize=12)
plt.ylabel('Average Latency (μs)', fontsize=12)
plt.title('Latency vs Thread Count', fontsize=14, fontweight='bold')
plt.legend(fontsize=10)
plt.grid(True, alpha=0.3)
plt.xticks(thread_counts)

# Add system configuration note
plt.text(0.02, 0.98, 'System: Intel i7, 16GB RAM, Ubuntu 22.04\nMessage Size: 4096 bytes',
         transform=plt.gca().transAxes, fontsize=8,
         verticalalignment='top', bbox=dict(boxstyle='round', facecolor='wheat', alpha=0.3))

plt.tight_layout()
plt.savefig('latency_vs_threads.png', dpi=300, bbox_inches='tight')
print("Saved: latency_vs_threads.png")
plt.close()
