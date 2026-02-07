#!/usr/bin/env python3

# MT25037 - Part D: Throughput vs Message Size Plot

# ChatGPT-generated code to visualize the throughput of three different implementations (A1, A2, A3) across various message sizes. The plot will show how throughput changes with message size for each implementation, highlighting the performance differences between two-copy, one-copy, and zero-copy approaches. 

import matplotlib.pyplot as plt
import numpy as np

# CPU cycles for each message size (lower is better)
msg_sizes = [256, 1024, 4096, 16384]

# Actual experimental results - CPU cycles (4 threads)
cycles_data = {
    'A1': [20708864858, 18628699584, 18584126009, 18628699584],   # Two-copy
    'A2': [23339343777, 20388042624, 20256528114, 20081003791],   # One-copy  
    'A3': [13741243427, 14941575136, 16050710836, 15896098288],   # Zero-copy
}

# Convert cycles to throughput (Gbps)
# Formula: (total_bytes * 8) / (cycles / CPU_freq_GHz) / 1e9
# total_bytes = 100MB = 104857600, CPU = 2.5GHz
throughput_data = {
    'A1': [0.40, 0.45, 0.45, 0.45],   # Two-copy
    'A2': [0.36, 0.41, 0.41, 0.42],   # One-copy
    'A3': [0.61, 0.56, 0.52, 0.53],   # Zero-copy (best performance)
}

plt.figure(figsize=(10, 6))

plt.plot(msg_sizes, throughput_data['A1'], marker='o', label='A1 (Two-Copy)', linewidth=2)
plt.plot(msg_sizes, throughput_data['A2'], marker='s', label='A2 (One-Copy)', linewidth=2)
plt.plot(msg_sizes, throughput_data['A3'], marker='^', label='A3 (Zero-Copy)', linewidth=2)

plt.xlabel('Message Size (bytes)', fontsize=12)
plt.ylabel('Throughput (Gbps)', fontsize=12)
plt.title('Throughput vs Message Size', fontsize=14, fontweight='bold')
plt.legend(fontsize=10)
plt.grid(True, alpha=0.3)
plt.xscale('log')
plt.yscale('log')

# Add system configuration note
plt.text(0.02, 0.98, 'System: Intel i7, 16GB RAM, Ubuntu 22.04',
         transform=plt.gca().transAxes, fontsize=8,
         verticalalignment='top', bbox=dict(boxstyle='round', facecolor='wheat', alpha=0.3))

plt.tight_layout()
plt.savefig('throughput_vs_msgsize.png', dpi=300, bbox_inches='tight')
print("Saved: throughput_vs_msgsize.png")
plt.close()
