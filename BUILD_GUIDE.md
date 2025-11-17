# GNU Radio 3.10 Build Guide for gr-wifi-dsss

This guide provides detailed instructions for building and installing the gr-wifi-dsss module for GNU Radio 3.10.

## Prerequisites

### Required Dependencies

- **GNU Radio**: Version 3.10.0 or later
- **CMake**: Version 3.16.3 or later
- **C++ Compiler**: Supporting C++17 (GCC 7+, Clang 5+, MSVC 2017+)
- **Python**: Version 3.6.5 or later
- **pybind11**: Version 2.4.3 or later
- **VOLK**: Version 2.4.1 or later
- **CppUnit**: For running unit tests

### Optional Dependencies

- **Doxygen**: For generating documentation
- **UHD**: For USRP hardware examples (optional)

### Installing Prerequisites on Ubuntu/Debian

```bash
# Install GNU Radio 3.10
sudo apt-get install gnuradio gnuradio-dev

# Install build tools
sudo apt-get install cmake g++ python3-dev python3-pip

# Install pybind11
sudo apt-get install pybind11-dev
# OR
python3 -m pip install pybind11

# Install VOLK
sudo apt-get install libvolk-dev

# Install CppUnit for tests
sudo apt-get install libcppunit-dev

# Optional: Install UHD for USRP examples
sudo apt-get install libuhd-dev uhd-host
```

### Verifying GNU Radio Installation

```bash
gnuradio-config-info --version
# Should output: 3.10.x.x

gnuradio-config-info --prefix
# Shows GNU Radio installation directory
```

## Building gr-wifi-dsss

### 1. Clone the Repository

```bash
git clone https://github.com/r4d10n/gr-wifi-dsss.git
cd gr-wifi-dsss
git checkout claude/port-gnuradio-3.10-017UbNj8wbHoaTDErEXZdkTm
```

### 2. Create Build Directory

```bash
mkdir build
cd build
```

### 3. Configure with CMake

```bash
cmake ..
```

**Common CMake Options:**

```bash
# Specify installation prefix
cmake -DCMAKE_INSTALL_PREFIX=/opt/gr-wifi-dsss ..

# Specify GNU Radio installation path
cmake -DCMAKE_PREFIX_PATH=/usr/local ..

# Build with debug symbols
cmake -DCMAKE_BUILD_TYPE=Debug ..

# Disable documentation generation
cmake -DENABLE_DOXYGEN=OFF ..
```

### 4. Build the Module

```bash
make -j$(nproc)
```

This will:
- Compile all C++ blocks (ppdu_prefixer, ppdu_chip_mapper_bc, chip_sync_c)
- Generate pybind11 Python bindings
- Compile unit and integration tests
- Process GRC block YAML files

### 5. Run Tests (Recommended)

```bash
make test
```

Or run the test executable directly for detailed output:

```bash
./lib/test-wifi_dsss
```

**Expected test results:**
- 37 total test cases
- Test suites:
  - qa_ppdu_prefixer: 13 tests
  - qa_ppdu_chip_mapper_bc: 10 tests
  - qa_chip_sync_c: 7 tests
  - qa_integration: 7 tests

### 6. Install the Module

```bash
sudo make install
```

Or install to a custom location:

```bash
cmake -DCMAKE_INSTALL_PREFIX=$HOME/gr-wifi-dsss-install ..
make install
# No sudo needed for user directory
```

### 7. Update Library Cache (Linux only)

```bash
sudo ldconfig
```

## Verifying Installation

### Check Python Module

```bash
python3 -c "import wifi_dsss; print(wifi_dsss.__file__)"
```

Should output the path to the wifi_dsss Python module.

### Check GRC Blocks

```bash
gnuradio-companion
```

In GRC, search for "wifi_dsss" or "dsss" - you should see three blocks:
- DSSS Packet Sink (chip_sync_c)
- ppdu_chip_mapper
- ppdu_prefixer

### Test Example Flowgraph

```bash
cd ../examples
gnuradio-companion sim_dsss_loopback.grc
```

Click the "Execute" button to run the simulation example.

## Troubleshooting

### CMake Cannot Find GNU Radio

**Error:**
```
CMake Error: Could not find a package configuration file provided by "Gnuradio"
```

**Solution:**
```bash
# Find GNU Radio installation
gnuradio-config-info --prefix

# Set CMAKE_PREFIX_PATH
cmake -DCMAKE_PREFIX_PATH=/usr/local ..
```

### pybind11 Not Found

**Error:**
```
CMake Error: Could not find a package configuration file provided by "pybind11"
```

**Solution:**
```bash
# Install pybind11
python3 -m pip install --user pybind11

# OR install system package
sudo apt-get install pybind11-dev
```

### VOLK Not Found

**Error:**
```
CMake Error: Could not find a package configuration file provided by "Volk"
```

**Solution:**
```bash
sudo apt-get install libvolk-dev
```

### Python Module Not Found After Installation

**Error:**
```python
ModuleNotFoundError: No module named 'wifi_dsss'
```

**Solution:**

Check Python path matches GNU Radio:
```bash
python3 -c "import gnuradio; print(gnuradio.__file__)"
# Note the directory

# Add to PYTHONPATH if needed
export PYTHONPATH=/usr/local/lib/python3/dist-packages:$PYTHONPATH
```

Or reinstall with matching prefix:
```bash
cmake -DCMAKE_INSTALL_PREFIX=$(gnuradio-config-info --prefix) ..
make install
```

### Blocks Not Appearing in GRC

**Solution:**

Refresh GRC block cache:
```bash
# Update GRC cache
gnuradio-config-info --prefix
# Note the prefix, then:
rm -rf ~/.cache/gnuradio/grc_gnuradio/

# Restart GNU Radio Companion
gnuradio-companion
```

### Test Failures

If tests fail, run with verbose output:

```bash
ctest --verbose
# OR
./lib/test-wifi_dsss --verbose
```

Common issues:
- **VOLK not aligned**: Ensure VOLK 2.4.1+ is installed
- **Floating point precision**: Some tests may have platform-specific tolerances

## Build System Details

### Project Structure

```
gr-wifi-dsss/
├── CMakeLists.txt          # Main build configuration
├── cmake/                  # CMake modules
├── include/wifi_dsss/      # Public C++ headers
│   ├── ppdu_prefixer.h
│   ├── ppdu_chip_mapper_bc.h
│   └── chip_sync_c.h
├── lib/                    # C++ implementations and tests
│   ├── ppdu_prefixer.cc
│   ├── ppdu_chip_mapper_bc_impl.{cc,h}
│   ├── chip_sync_c_impl.{cc,h}
│   ├── qa_*.{cc,h}        # Unit tests
│   └── test_wifi_dsss.cc  # Test runner
├── python/                 # Python module
│   ├── __init__.py
│   └── bindings/          # pybind11 bindings
├── grc/                    # GRC block definitions (YAML)
│   ├── wifi_dsss_ppdu_prefixer.block.yml
│   ├── wifi_dsss_ppdu_chip_mapper_bc.block.yml
│   └── wifi_dsss_chip_sync_c.block.yml
└── examples/               # Example flowgraphs
    ├── sim_dsss_loopback.grc
    ├── usrp_dsss_tx.grc
    └── usrp_dsss_rx.grc
```

### CMake Build Targets

- **gnuradio-wifi_dsss**: Main C++ library
- **test-wifi_dsss**: Unit test executable
- **wifi_dsss_python**: Python bindings module
- **install**: Installation target
- **test**: Run all tests

### Installation Locations

Default installation paths (with `/usr/local` prefix):

```
/usr/local/lib/libgnuradio-wifi_dsss.so              # C++ library
/usr/local/include/wifi_dsss/*.h                      # C++ headers
/usr/local/lib/python3/dist-packages/wifi_dsss/      # Python module
/usr/local/share/gnuradio/grc/blocks/*.block.yml     # GRC blocks
/usr/local/share/gnuradio/examples/wifi_dsss/*.grc   # Examples
```

## Performance Optimization

### Build with Release Mode

For production use, build with optimizations:

```bash
cmake -DCMAKE_BUILD_TYPE=Release ..
make -j$(nproc)
```

### Enable VOLK Optimizations

Ensure VOLK is properly profiled:

```bash
volk_profile
```

This creates `~/.volk/volk_config` with optimized kernel selections for your CPU.

## Development Builds

### Incremental Builds

After making changes:

```bash
cd build
make -j$(nproc)
# No need to run cmake again unless CMakeLists.txt changed
```

### Rebuild from Scratch

```bash
cd build
make clean
# OR completely remove build directory
cd ..
rm -rf build
mkdir build
cd build
cmake ..
make -j$(nproc)
```

## Cross-Platform Notes

### macOS (Homebrew)

```bash
brew install gnuradio cmake pybind11 volk cppunit
# Then follow standard build steps
```

### Windows (MSVC)

Requires Visual Studio 2017 15.7 or later.

```powershell
# Use vcpkg for dependencies
vcpkg install gnuradio pybind11 volk

# Build with CMake
mkdir build
cd build
cmake -G "Visual Studio 16 2019" -DCMAKE_TOOLCHAIN_FILE=[vcpkg root]/scripts/buildsystems/vcpkg.cmake ..
cmake --build . --config Release
```

## Advanced Configuration

### Custom Python Installation

```bash
cmake -DPYTHON_EXECUTABLE=/usr/bin/python3.9 ..
```

### Parallel Test Execution

```bash
ctest -j$(nproc)
```

### Verbose Build Output

```bash
make VERBOSE=1
```

## Getting Help

If you encounter issues:

1. Check this guide's Troubleshooting section
2. Review `/home/user/gr-wifi-dsss/PORTING_SUMMARY.md` for porting details
3. Check GNU Radio 3.10 documentation: https://wiki.gnuradio.org
4. File an issue on GitHub: https://github.com/r4d10n/gr-wifi-dsss/issues

## Next Steps

After successful installation:

1. **Read the examples**: See `examples/README.md`
2. **Run simulation example**: `gnuradio-companion examples/sim_dsss_loopback.grc`
3. **Experiment with parameters**: Try different data rates and preamble types
4. **Build your own flowgraphs**: Use the wifi_dsss blocks in your projects

---

**Build System Version**: GNU Radio 3.10+
**CMake Minimum Version**: 3.16.3
**C++ Standard**: C++17
**Last Updated**: 2025-11-17
