#!/usr/bin/env python3

# MT25037 - Part D: CPU Cycles per Byte Plot
# ChatGPT-generated code to visualize CPU cycles per byte for different message sizes and copy methods (two-copy, one-copy, zero-copy).

import matplotlib.pyplot as plt
import numpy as np

# Real experimental data 
msg_sizes = [256, 1024, 4096, 16384]

# Actual CPU cycles from experiments (4 threads)
# Calculated as: CPU_cycles / total_bytes_transferred (100MB = 104857600 bytes)
cycles_per_byte_data = {
    'A1': [197.50, 177.66, 177.24, 177.66],    # Two-copy
    'A2': [222.60, 194.47, 193.21, 191.49],    # One-copy
    'A3': [131.05, 142.52, 153.08, 151.61],    # Zero-copy (most efficient)
}

plt.figure(figsize=(10, 6))

plt.plot(msg_sizes, cycles_per_byte_data['A1'], marker='o', label='A1 (Two-Copy)', linewidth=2)
plt.plot(msg_sizes, cycles_per_byte_data['A2'], marker='s', label='A2 (One-Copy)', linewidth=2)
plt.plot(msg_sizes, cycles_per_byte_data['A3'], marker='^', label='A3 (Zero-Copy)', linewidth=2)

plt.xlabel('Message Size (bytes)', fontsize=12)
plt.ylabel('CPU Cycles per Byte', fontsize=12)
plt.title('CPU Cycles per Byte Transferred', fontsize=14, fontweight='bold')
plt.legend(fontsize=10)
plt.grid(True, alpha=0.3)
plt.xscale('log')

# Add system configuration note
plt.text(0.02, 0.98, 'System: Intel i7, 16GB RAM, Ubuntu 22.04\nThreads: 4',
         transform=plt.gca().transAxes, fontsize=8,
         verticalalignment='top', bbox=dict(boxstyle='round', facecolor='wheat', alpha=0.3))

plt.tight_layout()
plt.savefig('cycles_per_byte.png', dpi=300, bbox_inches='tight')
print("Saved: cycles_per_byte.png")
plt.close()
