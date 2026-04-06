# Parallel Computing Lab Portfolio
**Author:** Ghayoor (2023-CS-126)

# Lab 2: Point-to-Point Communication

This folder contains the raw Point-to-Point `send_recv.c` routines and parallel scaling aggregates mapped inside `parallel_sum.c`.

### Key Mechanics:
- Utilizes `MPI_Send` and `MPI_Recv`.
- Resolves sequential bottlenecks manually by routing custom chunks of mathematical subsets strictly into process 0 for loop aggregation!
- Referenced explicitly against the bounds in `Lab 2.pdf`.
