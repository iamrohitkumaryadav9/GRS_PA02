# MT25037 - PA02

Performance Evaluation of Two-Copy, One-Copy and Zero-Copy TCP Communication

This assignment clarifies the performance difference of two-copy, one-copy, and zero-copy communication mechanisms. We analyze their impact on cache behavior, CPU efficiency, latency, and throughput under varying message sizes and concurrency levels through the generated csv's and the graphs plotted based on those csv's.

<!-- Quick Start -->

make clean
make
chmod +x MT25037_Part_C_Namespace.sh
sudo ./MT25037_Part_C_Namespace.sh

<!-- Files -->

1. Part A: Implementation (6 files)
MT25037_Part_A1_Server.c / MT25037_Part_A1_Client.c - Two-copy
MT25037_Part_A2_Server.c / MT25037_Part_A2_Client.c - One-copy  
MT25037_Part_A3_Server.c / MT25037_Part_A3_Client.c - Zero-copy

2. Part C: Experiment Script
MT25037_Part_C_Namespace.sh - Automated experiments for generating csv's

3. Part D: Plotting Scripts of generated csv's HardCoded (4 files)
MT25037_Part_D_Throughput_vs_MsgSize.py
MT25037_Part_D_Latency_vs_Threads.py
MT25037_Part_D_CacheMiss_vs_MsgSize.py
MT25037_Part_D_Cycles_per_Byte.py

 <!-- Data Flow -->

SERVER SENDS → CLIENT RECEIVES (Ambiguity was there in Assignment PDF)

Server in server_ns (10.0.0.1) - sends data
Client in client_ns (10.0.0.2) - receives and measures

<!-- Metrics Collected -->

1. Application-Level: Throughput, Latency
2. Hardware-Level: CPU cycles, Cache misses, Context switches

<!-- Output storing csv's -->

results_csv_namespace/

<!-- Manual Testing for network namespace -->

sudo ip netns add server_ns
sudo ip netns add client_ns
sudo ip link add veth-server type veth peer name veth-client
sudo ip link set veth-server netns server_ns
sudo ip link set veth-client netns client_ns
sudo ip netns exec server_ns ip addr add 10.0.0.1/24 dev veth-server
sudo ip netns exec server_ns ip link set veth-server up
sudo ip netns exec server_ns ip link set lo up
sudo ip netns exec client_ns ip addr add 10.0.0.2/24 dev veth-client
sudo ip netns exec client_ns ip link set veth-client up
sudo ip netns exec client_ns ip link set lo up

<!-- Run for 2 copy (A1)-->

1. Terminal 1
sudo ip netns exec server_ns ./A1_server 5000 1024 4

2. Terminal 2
sudo ip netns exec client_ns ./A1_client 10.0.0.1 5000 5 1024

3. Terminal 2 with perf
sudo ip netns exec client_ns perf stat -e cycles,cache-misses,context-switches ./A1_client 10.0.0.1 5000 5 1024

<!-- Run for 1 copy (A2)-->

1. Terminal 1
sudo ip netns exec server_ns ./A2_server 5000 1024 4

2. Terminal 2
sudo ip netns exec client_ns ./A2_client 10.0.0.1 5000 5 1024

3. Terminal 2 with perf
sudo ip netns exec client_ns perf stat -e cycles,cache-misses,context-switches ./A2_client 10.0.0.1 5000 5 1024

<!-- Run for 0 copy (A3)-->

1. Terminal 1
sudo ip netns exec server_ns ./A3_server 5000 4096 4

2. Terminal 2
sudo ip netns exec client_ns ./A3_client 10.0.0.1 5000 5 4096

3. Terminal 2 with perf
sudo ip netns exec client_ns perf stat -e cycles,cache-misses,context-switches ./A3_client 10.0.0.1 5000 5 4096

<!-- At last need to Cleanup -->

sudo ip netns delete server_ns
sudo ip netns delete client_ns

<!-- Run Python Scripts for Plotting -->

python3 -m venv venv
source venv/bin/activate
pip install matplotlib pandas numpy
python3 MT25037_Part_D_Throughput_vs_MsgSize.py
python3 MT25037_Part_D_Latency_vs_Threads.py
python3 MT25037_Part_D_CacheMiss_vs_MsgSize.py
python3 MT25037_Part_D_Cycles_per_Byte.py