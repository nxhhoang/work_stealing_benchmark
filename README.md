# Work Stealing Benchmark

A comprehensive benchmarking suite for work stealing algorithms and task scheduling strategies in parallel computing.

## Overview

This project provides tools and benchmarks for evaluating work stealing schedulers and other parallel execution strategies. Work stealing is a key technique in parallel computing where idle processors can "steal" work from busy processors to improve load balancing and overall system performance.

## Project Structure

- **C++ Implementation** (78.4%) - Core benchmarking framework and work stealing algorithms
- **Python Scripts** (17.6%) - Analysis tools and benchmark orchestration
- **Build Configuration** - Batch files and shell scripts for cross-platform support

## Features

- Modular architecture for testing different work stealing strategies
- Performance measurement and profiling tools
- Comprehensive benchmarking suite
- Cross-platform support (Windows, Linux, macOS)

## Building

### Prerequisites

- C++11 or later
- Python 3.6+
- CMake (recommended)

### Build Instructions

```bash
# Linux/macOS
mkdir build
cd build
cmake ..
make

# Windows
mkdir build
cd build
cmake ..
msbuild work_stealing_benchmark.sln
```

## Running Benchmarks

```bash
# Run all benchmarks
./benchmark

# Run specific benchmark
./benchmark --filter <benchmark_name>

# Generate analysis report
python analysis/generate_report.py results/
```

## Usage

[Add specific usage examples based on your implementation]

## Performance Metrics

The benchmark suite measures:
- Throughput (tasks/second)
- Latency (task completion time)
- Load balance efficiency
- CPU cache efficiency
- Scalability across different core counts

## Configuration

Benchmarks can be configured via:
- Command-line arguments
- Configuration files
- Environment variables

See `docs/configuration.md` for detailed configuration options.

## Contributing

Contributions are welcome! Please:
1. Fork the repository
2. Create a feature branch (`git checkout -b feature/improvement`)
3. Commit your changes (`git commit -am 'Add improvement'`)
4. Push to the branch (`git push origin feature/improvement`)
5. Open a Pull Request

## License

[Specify your license here - MIT, Apache 2.0, GPL, etc.]

## Citation

If you use this benchmark suite in your research, please cite:

```bibtex
@misc{work_stealing_benchmark,
  author = {Hoang, NX},
  title = {Work Stealing Benchmark Suite},
  year = {2026},
  url = {https://github.com/nxhhoang/work_stealing_benchmark}
}
```

## Contact

For questions or issues, please open an issue on GitHub or contact the maintainer.

## References

- [Cilk: Efficient Multithreaded Computing](http://supertech.csail.mit.edu/cilk/)
- [Work Stealing](https://en.wikipedia.org/wiki/Work_stealing)
- [Task-based Parallelism](https://www.open-std.org/jtc1/sc22/wg21/docs/papers/2014/n3960.html)

---

**Last Updated:** 2026-05-06
