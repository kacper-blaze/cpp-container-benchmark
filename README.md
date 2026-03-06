# C++ Container Performance Benchmark

A comprehensive C++ project for benchmarking and comparing the performance of standard library containers (vector, list, deque) through a unified wrapper interface.

## 🎯 Project Overview

This project implements a wrapper pattern around standard C++ containers to provide a consistent interface for performance testing and comparison. It's designed as an educational tool for understanding container performance characteristics and modern C++ development practices.

## 🏗️ Architecture

### Core Components

- **`IContainerWrapper`** - Abstract base class defining the container interface
- **`LazyContainerWrapper`** - Stub implementation for development/testing (currently active)
- **`VectorWrapper`** - `std::vector` implementation
- **`VectorPreallocatedWrapper`** - `std::vector` with memory pre-allocation
- **`ListWrapper`** - `std::list` implementation  
- **`DequeWrapper`** - `std::deque` implementation

### Key Features

- **Unified Interface**: All containers implement the same API for fair comparison
- **Comprehensive Testing**: Google Test integration with extensive test coverage
- **Performance Benchmarking**: Google Benchmark integration for detailed performance analysis
- **Modern C++17**: Uses contemporary C++ features and best practices
- **Incremental Development**: Start with stub implementation and progress to full functionality

## 🚀 Getting Started

### Prerequisites

- C++17 compatible compiler
- CMake 3.19 or higher
- Google Test (included in `unit_tests/lib/`)
- Google Benchmark (included in `benchmark/lib/`)

### Building

```bash
mkdir build && cd build
cmake ..
make
```

### Running Tests

```bash
make run_unit_tests
```

### Running Benchmarks

```bash
make run_benchmark
```

## 📖 Usage

### Switching Between Container Types

In `containerWrapper.h`, uncomment the desired container type:

```cpp
// Currently using LazyContainer (stub implementation)
using ContainerWrapper = LazyContainerWrapper;

// Switch to real implementations:
// using ContainerWrapper = VectorWrapper;
// using ContainerWrapper = VectorPreallocatedWrapper; 
// using ContainerWrapper = ListWrapper;
// using ContainerWrapper = DequeWrapper;
```

### LazyContainerWrapper Purpose

`LazyContainerWrapper` serves as:
- **Development scaffold**: Allows the project to compile before full implementations
- **Testing baseline**: Provides empty implementations for incremental development
- **Educational tool**: Shows the interface structure without implementation complexity

## 🧪 Testing

The project includes comprehensive tests covering:
- Construction and initialization
- Element insertion (push_back, push_front, insert)
- Random access and element retrieval
- Sorting and searching
- Element removal and popping
- Counting and aggregation operations

Tests use preprocessor directives to gracefully handle unimplemented functionality when using `LazyContainerWrapper`.

## 📊 Benchmarking

Performance benchmarks measure:
- Insertion performance at different positions
- Random access patterns
- Sorting efficiency
- Memory allocation patterns
- Iteration performance

## 🎓 Educational Value

This project demonstrates:
- **Wrapper Pattern**: Abstracting container implementations
- **Interface Design**: Creating consistent APIs across different data structures
- **Performance Analysis**: Understanding container trade-offs
- **Modern C++**: Using contemporary language features and best practices
- **Testing Strategy**: Comprehensive unit testing with Google Test
- **Build Systems**: CMake for project organization

## 🛠️ Development Status

- ✅ Project structure and build system
- ✅ Test framework integration
- ✅ Benchmark framework integration  
- ✅ LazyContainerWrapper (stub implementation)
- ✅ VectorWrapper implementation
- ✅ ListWrapper implementation
- ✅ DequeWrapper implementation
- 🔄 Performance comparison results (pending)

## 📚 Resources

- [C++ Containers Reference](https://en.cppreference.com/w/cpp/container)
- [Google Test Documentation](https://google.github.io/googletest/)
- [Google Benchmark Documentation](https://github.com/google/benchmark)
- [C++ Container Performance Analysis](https://baptiste-wicht.com/posts/2017/05/cpp-containers-benchmark-vector-list-deque-plf-colony.html)

## 📄 License

This project is provided for educational purposes. Feel free to use, modify, and distribute for learning and teaching.
