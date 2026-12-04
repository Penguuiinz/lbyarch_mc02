# Dot Product Kernel: C vs x86-64 (Scalar SIMD)
 Roman Jedrich E. Jarilla - S30G

Computes `sdot = A[0]*B[0] + A[1]*B[1] + ... + A[n-1]*B[n-1]` for double-precision vectors A and B, using:

1. **C kernel**: `c_kernel.c`, which is the "sanity check answer key"
2. **x86-64 kernel**: `asmfunc.asm` (NASM, Windows x64 calling convention), using **scalar SIMD registers** (`XMM0`, `XMM1`) and **scalar SIMD floating-point instructions** (`CVTSI2SD`, `MOVSD`, `MULSD`, `ADDSD`)

`main.c` initializes A and B with random values, calls both kernels, times **only the kernel call** (with `QueryPerformanceCounter`), averages over **30 runs**, and checks the x86-64 result against the C result.

Vector sizes: n = 2²⁰, 2²⁴, 2³⁰. If 2³⁰ (16 GB for two vectors) does not fit in free RAM, the program automatically drops to 2²⁹ or 2²⁸.


## (i) Comparative execution time (average of 30 runs, in ms)

| Vector size n   | C (Debug)  | x86-64 (Debug) | C (Release)   | x86-64 (Release) |
|-----------------|------------|----------------|---------------|------------------|
|     2²⁰         | 2.8259     |    0.7670      |   0.7806      |    0.7728        |
|     2²⁴         | 44.5349    |    12.499      |   12.1573     |    12.1542       |
|     2²⁹         | 1436.8139  |    411.3799    |   393.0139    |    390.1477      |

Machine used: CPU AMD Ryzen 7 5700X 8-Core Processor, 16 GB RAM. n = 2³⁰ was reduced to 2²⁹ because the two vectors alone would need 16 GB, which is all of the machine's RAM.

All runs: x86-64 output matched the C output exactly (difference = 0) in all 30 runs.

### Short analysis

Debug: x86-64 was about 3.5–3.7x faster than C. Unoptimized C reads and writes sum and i in memory every loop, while the assembly keeps them in registers (XMM0, RAX).

Release: C sped up about 3.6x and ran at almost the same speed as x86-64, because the compiler optimized the C loop into nearly the same instructions. The x86-64 time barely changed, since Debug/Release only affects how the C code is compiled.

Vector size: time grew roughly in proportion to n (2²⁹ is 512x more elements than 2²⁰ and took about 500x longer).

Correctness: both kernels add the products in the same order, so the results were exactly equal (difference = 0).

## (ii) Program output with correctness check (C)

The `C kernel` lines show the C result (the answer key).

Debug:

![Debug output](screenshots/DEBUG_output.png)

Release:

![Release output](screenshots/RELEASE_output.png)

## (iii) Program output with correctness check (x86-64)

The `x86-64 kernel` lines show the x86-64 result, and the `Correctness check` line shows it checked against the C result.

Debug:

![Debug output](screenshots/DEBUG_output.png)

Release:

![Release output](screenshots/RELEASE_output.png)

## (iv) LINK FOR VIDEO DEMO

https://drive.google.com/drive/folders/1MHcrdd_d5ukzhfXq_51YdHsYMCTKR3yy?usp=sharing
