#!/usr/bin/env python3

# MT25037 - Part D: Cache Misses vs Message Size Plot
# ChatGPT-generated code to visualize cache misses for different message sizes and configurations (A1, A2, A3).

import matplotlib.pyplot as plt
import numpy as np

# Real experimental data
msg_sizes = [256, 1024, 4096, 16384]

# Actual cache misses from experiments (cpu_core/cache-misses, 4 threads)
cache_misses_data = {
    'A1': [106986, 167558, 150019, 175460],        # Two-copy
    'A2': [92237, 125952, 144421, 178718],         # One-copy
    'A3': [1517470, 7586135, 7114938, 502341],     # Zero-copy (higher due to MSG_ZEROCOPY)
}

plt.figure(figsize=(10, 6))

plt.plot(msg_sizes, cache_misses_data['A1'], marker='o', label='A1 (Two-Copy)', linewidth=2)
plt.plot(msg_sizes, cache_misses_data['A2'], marker='s', label='A2 (One-Copy)', linewidth=2)
plt.plot(msg_sizes, cache_misses_data['A3'], marker='^', label='A3 (Zero-Copy)', linewidth=2)

plt.xlabel('Message Size (bytes)', fontsize=12)
plt.ylabel('Cache Misses (LLC)', fontsize=12)
plt.title('Cache Misses vs Message Size', fontsize=14, fontweight='bold')
plt.legend(fontsize=10)
plt.grid(True, alpha=0.3)
plt.xscale('log')
plt.yscale('log')

# Add system configuration note
plt.text(0.02, 0.98, 'System: Intel i7, 16GB RAM, Ubuntu 22.04\nThreads: 4',
         transform=plt.gca().transAxes, fontsize=8,
         verticalalignment='top', bbox=dict(boxstyle='round', facecolor='wheat', alpha=0.3))

plt.tight_layout()
plt.savefig('cache_misses_vs_msg_size.png', dpi=300, bbox_inches='tight')
print("Saved: cache_misses_vs_msg_size.png")
plt.close()
