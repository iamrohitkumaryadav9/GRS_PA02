#!/bin/bash
# MT25037 - PA02 Automated Experiment Script (Using Network Namespace)
# Server sends data to client in separate namespaces

# ChatGPT-generated, debugged script to automate experiments for MT25037 PA02 Part C using network namespaces.

# This script sets up two network namespaces (server_ns and client_ns), compiles the server and client programs, and runs the experiments while collecting performance data using perf. 


PORT=5000
SERVER_IP=10.0.0.1  # IP of server in server_ns
DURATION=5

MSG_SIZES=(256 1024 4096 16384)
THREADS=(1 2 4 8)

OUTDIR="results_csv_namespace"
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

# Check if running as root
if [ "$EUID" -ne 0 ]; then 
    echo "ERROR: This script must be run with sudo"
    echo "Usage: sudo bash $0"
    exit 1
fi

# Setup namespaces
setup_namespaces() {
    echo "Setting up network namespaces..."
    
    # Create namespaces
    ip netns add server_ns 2>/dev/null || echo "server_ns already exists"
    ip netns add client_ns 2>/dev/null || echo "client_ns already exists"
    
    # Create veth pair
    ip link add veth-server type veth peer name veth-client 2>/dev/null || {
        echo "veth pair already exists, deleting and recreating..."
        ip link delete veth-server 2>/dev/null
        ip link add veth-server type veth peer name veth-client
    }
    
    # Assign to namespaces
    ip link set veth-server netns server_ns
    ip link set veth-client netns client_ns
    
    # Configure server namespace
    ip netns exec server_ns ip addr add 10.0.0.1/24 dev veth-server
    ip netns exec server_ns ip link set veth-server up
    ip netns exec server_ns ip link set lo up
    
    # Configure client namespace
    ip netns exec client_ns ip addr add 10.0.0.2/24 dev veth-client
    ip netns exec client_ns ip link set veth-client up
    ip netns exec client_ns ip link set lo up
    
    # Test connectivity
    echo -n "Testing connectivity... "
    if ip netns exec client_ns ping -c 1 -W 1 10.0.0.1 >/dev/null 2>&1; then
        echo "OK"
    else
        echo "FAILED"
        echo "ERROR: Cannot ping server namespace from client namespace"
        cleanup_namespaces
        exit 1
    fi
}

# Cleanup namespaces
cleanup_namespaces() {
    echo "Cleaning up namespaces..."
    ip netns delete server_ns 2>/dev/null
    ip netns delete client_ns 2>/dev/null
}

# Compile programs
echo "Compiling..."
cd "$SCRIPT_DIR"
make clean
make

if [ $? -ne 0 ]; then
    echo "ERROR: Compilation failed"
    exit 1
fi

# Setup output directory
rm -rf "$OUTDIR"
mkdir -p "$OUTDIR"

# Verify perf works
if perf stat ls >/dev/null 2>&1; then
    echo "perf usable: hardware counters enabled"
else
    echo "WARNING: perf NOT usable, results may be incomplete"
    echo "Try: sudo sysctl -w kernel.perf_event_paranoid=-1"
fi

# Setup namespaces
setup_namespaces

run_test() {
    local part=$1
    local msg_size=$2
    local threads=$3

    local outfile="${OUTDIR}/MT25037_${part}_msg${msg_size}_thr${threads}.csv"

    echo "Running $part | msg=$msg_size | threads=$threads"

    # Start server in server_ns
    if [ "$part" = "A1" ]; then
        ip netns exec server_ns "$SCRIPT_DIR/A1_server" $PORT $msg_size $threads &
    elif [ "$part" = "A2" ]; then
        ip netns exec server_ns "$SCRIPT_DIR/A2_server" $PORT $msg_size $threads &
    elif [ "$part" = "A3" ]; then
        ip netns exec server_ns "$SCRIPT_DIR/A3_server" $PORT $msg_size $threads &
    else
        echo "Unknown part $part"
        return
    fi

    SERVER_PID=$!
    sleep 2

    # Check if server is still running
    if ! kill -0 $SERVER_PID 2>/dev/null; then
        echo "ERROR: Server failed to start"
        return
    fi

    # Run client in client_ns with perf
    ip netns exec client_ns perf stat -x, \
        -e cycles,instructions,context-switches,cache-misses,L1-dcache-load-misses \
        -o "$outfile" \
        timeout ${DURATION}s \
        "$SCRIPT_DIR/${part}_client" $SERVER_IP $PORT $DURATION $msg_size

    # Kill server unconditionally
    kill $SERVER_PID 2>/dev/null
    wait $SERVER_PID 2>/dev/null

    sleep 1
}

# Run all experiments
for msg in "${MSG_SIZES[@]}"; do
    for th in "${THREADS[@]}"; do
        run_test A1 "$msg" "$th"
        run_test A2 "$msg" "$th"
        run_test A3 "$msg" "$th"
    done
done

echo ""
echo "All experiments completed."
echo "Results saved in: $OUTDIR"

# Cleanup
cleanup_namespaces

echo "Namespaces cleaned up."
echo ""

