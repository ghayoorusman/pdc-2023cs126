# Parallel Computing Lab Portfolio
**Author:** Ghayoor (2023-CS-126)

# Lab 3: Collective MPI Operations

This repository contains completely operational implementations of scalable Collective paradigms leveraging optimized hardware routing networks.

## Architecture

- **`bcast_example.c`**: Validating root broadcasts safely mapping native arrays linearly across the network.
- **`reduce_sum.c`**: Effectively bypasses our manual Lab 2 Master-Worker sum logic by offloading loop accumulation dynamically to the `MPI_Reduce` tree structure!
- **`scatter_gather.c`**: Divides massive capacities sequentially across worker buffers seamlessly.
- **`scatterv_gatherv.c`**: Evaluates dynamically altering boundary limits (sendcounts & displacements) handling non-divisible math safely.
- **`matvec.c`**: Parallel Matrix-Vector computations leveraging dual structural collective limits.

*(Check `lab3-report.pdf` inside this folder for scaling predictions).*
