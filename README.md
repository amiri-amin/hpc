# High-Performance Computing — Exercises in C, MPI, OpenMP & CUDA

[![Language](https://img.shields.io/badge/C-C99-00599c.svg)](https://en.cppreference.com/w/c)
[![Parallel](https://img.shields.io/badge/MPI%20%7C%20OpenMP%20%7C%20pthreads-parallel-orange.svg)]()
[![GPU](https://img.shields.io/badge/CUDA-GPU-76b900.svg)](https://developer.nvidia.com/cuda-zone)
[![License](https://img.shields.io/badge/License-MIT-green.svg)](LICENSE)

A collection of **high-performance computing exercises** progressing from serial C through
every major shared- and distributed-memory parallel paradigm: **POSIX threads**, **OpenMP**,
**MPI**, and **CUDA**. Each program is a self-contained, heavily commented example built while
working through an HPC course at the SimCenter.

---

## Table of contents

- [Topics covered](#topics-covered)
- [Exercise index](#exercise-index)
- [Building](#building)
- [Running](#running)
- [Requirements](#requirements)
- [License](#license)

---

## Topics covered

| Paradigm | Where | What it demonstrates |
|----------|-------|----------------------|
| **Serial C** | `ex1`, `ex5*`, `ex6*` | Baseline implementations (arrays, matrix multiply, image filters) |
| **POSIX threads (pthreads)** | `ex2`, `ex3` | Multithreading, mutexes, condition variables |
| **OpenMP** | `ex4` | `parallel for` with reduction, wall-clock timing |
| **MPI** | `ex5_parallel_*` | Point-to-point (blocking / non-blocking) and collective communication |
| **CUDA** | `ex6_convoloution.cu` | GPU kernels, 2D thread/block indexing |

---

## Exercise index

### Exercise 1 — Arrays & reductions (serial)
- **`ex1.c`** — Fill an array with scaled random doubles and compute its sum; foundational C
  memory and loop patterns.

### Exercise 2 & 3 — Multithreading with pthreads
- **`ex2.c`** — Parallel prime search across 100 threads using the `6k ± 1` primality test.
- **`ex3.c`** — Threaded prime generation with a **mutex** and **condition variable** to
  synchronize a fixed number of results across worker threads.

### Exercise 4 — OpenMP
- **`ex4_simcenterVersion.c`** — Array sum parallelized with `#pragma omp parallel for
  reduction(+:sum)`, timed with `clock_gettime` for nanosecond-precision wall time.

### Exercise 5 — Matrix multiplication: serial → MPI
- **`ex5.c`** / **`ex5_serial.c`** — Serial dense matrix multiply (reference implementation).
- **`ex5_parallel_p2p.c`** — Distributed multiply using **blocking** MPI point-to-point
  (`MPI_Send` / `MPI_Recv`).
- **`ex5_parallel_non_blockingp2p.c`** — Same, using **non-blocking** point-to-point
  (`MPI_Isend` / `MPI_Irecv` / `MPI_Wait`).
- **`ex5_parallel_collective_comm.c`** — Same, using **collective** operations
  (`MPI_Scatter` / `MPI_Bcast` / `MPI_Gather`).

### Exercise 6 — Image processing: CPU & GPU
- **`ex6_sin_function.c`** — Generate a synthetic image containing a configurable sine wave.
- **`ex6_convolution.c`** — 3×3 kernel convolution over an RGB image (CPU).
- **`ex6_convoloution.cu`** — The same convolution as a **CUDA** kernel with 2D block/grid
  indexing (GPU).
- **`ex6_edge_detection.c`** — Gradient-magnitude edge detection with thresholding.
- **`ex6_gaussian_blur.c`** — Separable Gaussian blur with a sigma-derived kernel.

---

## Building

Each file is independent. Compile whichever exercise you need:

```bash
# Serial C
gcc -O2 -o ex1 ex1.c -lm

# pthreads
gcc -O2 -o ex2 ex2.c -lpthread -lm
gcc -O2 -o ex3 ex3.c -lpthread -lm

# OpenMP
gcc -O2 -fopenmp -o ex4 ex4_simcenterVersion.c -lm

# Serial matrix multiply
gcc -O2 -o ex5 ex5_serial.c

# MPI variants
mpicc -O2 -o ex5_p2p          ex5_parallel_p2p.c
mpicc -O2 -o ex5_nonblocking  ex5_parallel_non_blockingp2p.c
mpicc -O2 -o ex5_collective   ex5_parallel_collective_comm.c

# Image processing (CPU)
gcc  -O2 -o ex6_conv  ex6_convolution.c -lm
gcc  -O2 -o ex6_edge  ex6_edge_detection.c -lm
gcc  -O2 -o ex6_blur  ex6_gaussian_blur.c -lm

# CUDA
nvcc -O2 -o ex6_conv_gpu ex6_convoloution.cu
```

---

## Running

```bash
./ex1
./ex2
./ex4

# MPI programs launch with mpirun / mpiexec:
mpirun -np 4 ./ex5_p2p
mpirun -np 4 ./ex5_collective

# CUDA program (requires an NVIDIA GPU):
./ex6_conv_gpu
```

---

## Requirements

- **C compiler:** GCC / Clang (C99)
- **pthreads:** POSIX threads (`-lpthread`)
- **OpenMP:** compiler OpenMP support (`-fopenmp`)
- **MPI:** an MPI implementation (Open MPI, MPICH) providing `mpicc` / `mpirun`
- **CUDA:** NVIDIA CUDA Toolkit (`nvcc`) and a CUDA-capable GPU for the `.cu` example
- `-lm` for the math library where used

---

## License

Released under the [MIT License](LICENSE) © Amin Amiri.
