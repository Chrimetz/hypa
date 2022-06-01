# PTX Analyser

## Building the Analyser

The easiest way to build the PTX Analyser is by using the follwing commands:
```bash
mkdir build
cmake ..
cd build
make
```

You should consider using atleast the `BOOST` configuration.

### Configurations

- BOOST
  - use the [boost](https://www.boost.org/) library (up to 12x faster)
- BUILD_TESTS
  - build the CTest Unit Tests
- VERBOSE
  - verbose output
- DEBUG
  - use the compiler flags `-g`, `-Wall`, `-Werror` and `-Wextra`

#### Configure CMake variables

```bash
mkdir build
cmake -DBOOST=1 -DBUILD_TESTS=0 -DVERBOSE=0 -DDEBUG=0 ..
cd build
make
```
