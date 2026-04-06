# Parallel Computing Lab Portfolio
**Author:** Ghayoor (2023-CS-126)

# Lab 0: Introduction to Parallel Computing


This repository contains the code for Lab 0, which introduces fundamental concepts in Parallel and Distributed Computing (PDC) using C (with POSIX Threads - Pthreads) and Python (with threading and multiprocessing).

## Overview

The lab focuses on two basic operations over large datasets (an array of 100 million elements):
1. **Counting**: Finding how many times a target number appears in the array.
2. **Searching**: Finding the first index where a target number appears.

We explore these operations using both sequential and parallel approaches to understand the performance differences, challenges, and mechanisms of multi-threading.

## Programs Included

### 1. `count-seq.c` (Sequential Counting in C)
This is the baseline program. It sequentially iterates through an array of 100 million random integers, counting occurrences of the target number `42`.
- **How it works:** A single loop processes the entire array piece by piece on a single core.
- **Performance:** This represents our baseline sequential CPU bound time.

### 2. `count-pthreads.c` (Parallel Counting using C Pthreads)
This version improves upon the sequential count by dividing the array into chunks evenly across multiple threads.
- **How it works:** We specify `NUM_THREADS` (e.g., 4). Each thread processes its assigned chunk of the array, maintaining a purely independent `local_count` without locking.
- **Synchronization:** Once a thread completely counts its chunk, it securely updates the `global_count` using a mutex lock (`pthread_mutex_lock`). This prevents race conditions and ensures valid final counts.
- **Performance:** Significantly faster than sequential counting on a multi-core processor since threads execute concurrently utilizing independent processor cores.

### 3. `search_pthread.c` (Parallel Search using C Pthreads)
This script demonstrates how parallel threads can cooperate to find a value and strategically terminate early.
- **How it works:** Threads search their respective chunks for the target number.
- **Early Exit:** Once *any* thread finds the target, it updates a shared `found_index` variable (safely protected by a mutex). Every other thread continually checks this variable and breaks out of its loop prematurely if the target has already been found elsewhere, saving valuable CPU cycles instead of continuing to search randomly.

### 4. `count_threads.py` (Parallel Counting using Python `threading`)
This demonstrates thread-based concurrency in Python.
- **How it works:** Built using Python's primitive `threading` library, it separates counting tasks into chunks exactly like the C code with shared mutable state protected by a `threading.Lock`.
- **The GIL Bottleneck:** Python's Global Interpreter Lock (GIL) prevents multiple native threads from executing Python bytecodes at once. Therefore, threading in Python for a purely CPU-bound task like number counting *does not* provide a speedup over sequential execution and adds context switching overhead.

### 5. `count_mp.py` (Parallel Counting using Python `multiprocessing`)
This overcomes the python GIL limitation by leveraging Python's `multiprocessing` library.
- **How it works:** Spawns separate, completely isolated operating system processes instead of threads. Each process has its own memory space, safely bypassing the GIL. Python's `mp.Pool` manages the processes, distributing chunks of the workload securely and collecting their return values asynchronously using `apply_async`.
- **Performance:** Noticeably faster than the Python threads approach, providing true parallel speedups, although with some initial overhead (since launching whole new processes and copying array structures inside physical memory is heavier than launching basic threads).

## How to Compile and Run (C Programs)

To compile the C code, ensure your compiler supports POSIX threads (`-pthread` flag on GCC/Clang):

```bash
# Compile and execute sequential count
gcc count-seq.c -o count-seq
./count-seq

# Compile and execute parallel count
gcc count-pthreads.c -o count-pthreads -pthread
./count-pthreads

# Compile and execute parallel search
gcc search_pthread.c -o search_pthread -pthread
./search_pthread
```

## How to Run (Python Programs)

Run the Python scripts natively using Python 3:

```bash
python count_threads.py
python count_mp.py
```

## Key Takeaways
- **Data parallelism** is highly effective for large datasets but demands accurately designed chunk sizes to distribute work efficiently.
- Shared memory operations (like updating a global counter or breaking early upon setting found flags) must be properly protected with **mutex locks** to prevent unpredictable race conditions.
- Language mechanisms severely alter parallelization capacity. Python's GIL means simple multi-threading won't speed up pure CPU-bound mathematical operations — demanding fully separate `multiprocessing` to achieve real parallel execution.
