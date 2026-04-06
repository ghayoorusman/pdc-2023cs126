# Parallel Computing Lab Portfolio
**Author:** Ghayoor (2023-CS-126)

# Lab 1: Distributed Memory Programming with MPI (Message Passing Interface)

This repository contains the source code, experimental analysis, and documentation for Lab 1, which introduces distributed parallel programming using MPI.
Unlike shared-memory threading (like Pthreads from Lab 0), MPI operates across purely distinct memory spaces, requiring explicit message sending and receiving to synchronize state and share memory.

## Included MPI Programs

### 1. `hello_mpi.c` (Introduction to Communicators)
- **Objective**: Basic instantiation of MPI.
- **How it Works**: It initializes the MPI environment and uses `MPI_Comm_rank` and `MPI_Comm_size` to determine the total pool of processes and print each process's unique identifier.

### 2. `pingpong.c` (Network Latency and Point-to-Point Messaging)
- **Objective**: Demonstrate point-to-point communication and measure process-to-process latency.
- **How it Works**: Two processes repeatedly pass an integer back and forth using explicit `MPI_Send` and `MPI_Recv`. 
- **Analysis**: We time the duration of `10,000` cycles and divide to find the extremely precise round-trip communication latency between nodes/cores.

### 3. `count-mpi.c` (Parallel Array Processing & Reduction)
- **Objective**: Scale the massive array counting problem (from Lab 0) into a distributed cluster framework.
- **How it Works**: The master array logic is broken down. Each process physically allocates only the `local_n` elements mathematically required for its chunk. Once `local_count` is calculated, `MPI_Reduce` silently handles aggregating these values into a single global total securely without race conditions.

### 4. `pi_mpi.c` (Computing Pi using Numerical Integration)
- **Objective**: Use integral approximation to compute Pi over 1 billion intervals efficiently.
- **How it Works**: We evaluate $f(x) = \frac{4}{1 + x^2}$ by breaking the summation loops across processes.
- **Performance**: We use `MPI_Bcast` to send the parameter $N$ identically to all worker processes simultaneously, minimizing initial payload overhead. A final `MPI_Reduce` with the `MPI_SUM` operation seamlessly sums up the partial geometric areas calculated by all nodes to yield Pi up to 16 decimal places.

## Execution and Compilation

Ensure an MPI implementation is installed (such as OpenMPI or MS-MPI). **Use the `mpicc` compiler wrapper.**

```bash
# Compile
mpicc hello_mpi.c -o hello
mpicc pingpong.c -o pingpong
mpicc count-mpi.c -o count
mpicc pi_mpi.c -o pi

# Run with N processes (e.g., 4)
mpiexecute -np 4 ./hello
mpiexecute -np 2 ./pingpong
mpiexecute -np 4 ./count
mpiexecute -np 4 ./pi
```

## Performance & Analysis Report

As the number of processes (`np`) assigned to `count-mpi.c` and `pi_mpi.c` scales, the execution times boundingly decrease until physical cores are perfectly mapped. 

Below is the Speedup vs Processes visualization which captures the performance efficiency metrics mapped during testing:

![Speedup vs Processes Analysis](speedup-vs-processes-graphs.png)

> **Note:** A completely detailed and in-depth performance analysis writeup outlining absolute execution times, exact scaling efficiency percentages, physical hardware boundaries, and point-to-point payload topologies is available in the attached **`lab1-report.docx`** document locally.
