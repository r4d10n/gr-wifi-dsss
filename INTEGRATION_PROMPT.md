# Detailed Integration Prompt for gr-ieee80211 Fork

## Purpose
This document contains a comprehensive prompt to be used with Claude (web interface) when working with a fork of the gr-ieee80211 repository. The goal is to integrate gr-wifi-dsss 802.11b DSSS/CCK support into gr-ieee80211 to create a complete WiFi evolution platform supporting 802.11b/a/g/n/ac.

## Instructions
1. Fork the repository: https://github.com/cloud9477/gr-ieee80211
2. Open the fork in Claude Code (web interface)
3. Copy and paste the prompt below into Claude
4. Follow Claude's implementation plan and review all changes

---

# INTEGRATION PROMPT (Copy everything below this line)

---

# Task: Integrate 802.11b DSSS/CCK Support into gr-ieee80211

## Context & Background

I have analyzed the **gr-wifi-dsss** implementation (https://github.com/r4d10n/gr-wifi-dsss) which provides complete IEEE 802.11b DSSS/CCK PHY layer support for GNU Radio. A comprehensive analysis has been completed showing:

1. **gr-wifi-dsss** implements IEEE 802.11b with:
   - All 4 data rates: 1, 2, 5.5, 11 Mbps
   - DBPSK, DQPSK, and CCK modulation schemes
   - Both long and short preambles
   - Complete transmit and receive chains
   - Barker code spreading and CCK chip generation
   - Standards-compliant scrambling, header CRC, synchronization

2. **gr-ieee80211** (current repository) implements:
   - IEEE 802.11a/g/n/ac (WiFi 5) with OFDM
   - Data rates: 6-866 Mbps
   - Up to 2x2 SU-MIMO and MU-MIMO
   - GNU Radio 3.10 compatible
   - BUT: No 802.11b support, cannot communicate with legacy DSSS devices

3. **Strategic Goal**: Merge these implementations to create the most comprehensive open-source WiFi platform supporting the complete WiFi evolution: **802.11b/a/g/n/ac**

## Your Mission

Integrate the gr-wifi-dsss 802.11b implementation into this gr-ieee80211 repository to create a unified, robust, and complete WiFi research and development platform.

## Source Code Access

You will need to fetch and analyze the gr-wifi-dsss source code. The key implementation files are:

**Repository:** https://github.com/r4d10n/gr-wifi-dsss
**Analysis Report:** Available in branch `claude/gnuradio-3.10-analysis-01SbiP3RMSABNUEPHy9WfyMr`

**Key source files to integrate:**
1. `lib/chip_sync_c_impl.cc` - DSSS/CCK receiver (demodulation, synchronization)
2. `lib/chip_sync_c_impl.h` - Receiver header with CCK chip tables
3. `lib/ppdu_chip_mapper_bc_impl.cc` - DSSS/CCK transmitter (chip generation)
4. `lib/ppdu_chip_mapper_bc_impl.h` - Transmitter header
5. `lib/ppdu_prefixer.cc` - PLCP header and preamble generation
6. `include/wifi_dsss/*.h` - Public API headers
7. `grc/*.xml` - GRC block definitions (need conversion to YAML)
8. `examples/*.grc` - Example flowgraphs

**Analysis Document:** `ANALYSIS_REPORT.md` - Contains complete feature analysis, recommendations, and integration roadmap

## Detailed Requirements

### Phase 1: Code Import & Namespace Integration

**Step 1.1: Fetch gr-wifi-dsss Source**
- Clone or fetch the gr-wifi-dsss repository
- Extract all implementation files listed above
- Review the ANALYSIS_REPORT.md for architectural understanding

**Step 1.2: Namespace Refactoring**
- Current gr-wifi-dsss namespace: `gr::wifi_dsss`
- Target namespace: `gr::ieee80211::dsss` or `gr::ieee80211` (unified)
- Refactor all C++ code to use the unified namespace
- Update header guards, includes, and references

**Step 1.3: Directory Structure Integration**
- Add DSSS/CCK blocks to appropriate directories:
  - `lib/dsss/` - DSSS-specific implementations
  - `include/ieee80211/dsss/` - Public DSSS headers
  - `python/ieee80211/dsss/` - Python bindings
  - `grc/` - Add DSSS block definitions (YAML format)
  - `examples/dsss/` - DSSS-specific examples

**Step 1.4: Build System Integration**
- Update `CMakeLists.txt` to include DSSS sources
- Add DSSS library compilation targets
- Ensure VOLK dependencies are available
- Create optional compilation flag: `ENABLE_DSSS_SUPPORT` (default: ON)

### Phase 2: GNU Radio 3.10 Compatibility (Critical)

**Step 2.1: Update DSSS Code for GR 3.10**

Since gr-wifi-dsss targets GR 3.7+, update the imported code:

1. **CMake Updates:**
   - Ensure CMake 3.8+ compatibility
   - Use modern GNU Radio find modules
   - Update deprecated CMake policies

2. **Python Bindings:**
   - Convert SWIG bindings to Pybind11 (GR 3.10 standard)
   - Create `python/bindings/dsss_*.cc` files
   - Follow gr-ieee80211's existing Pybind11 patterns

3. **GRC Block Definitions:**
   - Convert XML block definitions to YAML format
   - Follow gr-ieee80211 YAML block structure
   - Example transformation:
     ```yaml
     id: ieee80211_dsss_chip_sync_c
     label: 802.11b DSSS Packet Sink
     category: '[IEEE802.11]'

     parameters:
     - id: long_preamble
       label: Long Preamble
       dtype: bool
       default: 'True'
     - id: threshold
       label: Correlation Threshold
       dtype: float
       default: '2.3'

     inputs:
     - domain: stream
       dtype: complex

     outputs:
     - domain: message
       id: out
     ```

4. **Code Modernization:**
   - Replace `boost::thread` with `std::thread`
   - Replace `boost::mutex` with `std::mutex`
   - Update to C++17 standard
   - Fix deprecated GNU Radio API calls
   - Update include paths (e.g., `gnuradio/io_signature.h`)

**Step 2.2: Verify Compatibility**
- Compile all DSSS blocks successfully
- Test Python imports: `from gnuradio import ieee80211`
- Verify GRC blocks load in GNU Radio Companion
- Run basic loopback tests

### Phase 3: Feature Enhancements & Robustness

**Step 3.1: Add Missing Error Handling**

1. **FCS (Frame Check Sequence) Implementation:**
   - Add IEEE 802.11 CRC-32 calculation to PPDU prefixer
   - Add FCS validation in chip_sync receiver
   - Create utility functions in `lib/utils/crc32.cc`:
     ```cpp
     namespace gr::ieee80211::utils {
       uint32_t calc_fcs(const uint8_t* data, size_t len);
       bool validate_fcs(const uint8_t* data, size_t len, uint32_t received_fcs);
     }
     ```
   - Integrate into DSSS transmit/receive chains
   - Add statistics for FCS pass/fail rates

2. **Input Validation:**
   - Validate all block parameters in constructors
   - Add bounds checking on buffer operations
   - Implement maximum packet length limits (2304 bytes for data)
   - Add error messages for invalid configurations

3. **State Machine Timeouts:**
   - Add timeout mechanism in chip_sync_c receiver states
   - Return to SEARCH state after timeout in SYNC/PSDU
   - Make timeout configurable (default: 100ms)
   - Log timeout events for debugging

**Step 3.2: Adaptive Synchronization**

1. **Noise Floor Estimation:**
   - Implement moving average of received signal energy
   - Calculate noise floor in SEARCH state
   - Update periodically to adapt to environment

2. **Dynamic Threshold Adjustment:**
   - Make correlation threshold adaptive based on noise floor
   - Formula: `threshold = noise_floor + margin_dB`
   - Add block parameter for margin (default: 10 dB)
   - Prevent false triggers in high-noise environments

3. **AGC Integration:**
   - Add normalization based on signal level
   - Interface with GNU Radio AGC blocks
   - Provide RSSI output via stream tags

**Step 3.3: Signal Quality Metrics**

1. **RSSI (Received Signal Strength Indicator):**
   - Calculate from correlation peak amplitude
   - Output as stream tag on each packet
   - Tag name: `"rssi"`, type: `float` (dBm)

2. **SNR (Signal-to-Noise Ratio):**
   - Estimate from correlation peak vs. noise floor
   - Output as stream tag on each packet
   - Tag name: `"snr"`, type: `float` (dB)

3. **Packet Statistics:**
   - Create new block: `ieee80211_dsss_statistics`
   - Track: packets received, CRC failures, sync losses, throughput
   - Provide message output for monitoring
   - Add performance counter API

**Step 3.4: VOLK Optimization**

1. **CCK Correlation Kernel:**
   - Create VOLK kernel for 64-code CCK correlation
   - File: `lib/dsss/volk/volk_cck_correlate.cc`
   - Use SIMD instructions (SSE4, AVX2)
   - Expected speedup: 2-4x in CCK11 decoding

2. **Barker Correlation:**
   - Optimize 11-chip Barker correlation with VOLK
   - Pre-compute conjugate for correlation
   - Use existing VOLK dot product kernels

3. **Differential Detection:**
   - Vectorize DBPSK/DQPSK phase detection
   - Batch process multiple symbols

### Phase 4: Unified Multi-Mode Architecture

**Step 4.1: Mode Detection & Selection**

1. **Create Mode Selector Block:**
   - New block: `ieee80211_mode_selector`
   - Input: Rate/modulation selection (1-866 Mbps)
   - Outputs: Route to DSSS or OFDM chain
   - Support both manual and automatic mode selection

2. **Auto-Detection Logic:**
   - Analyze packet preamble characteristics
   - DSSS: Barker code correlation peak
   - OFDM: STF autocorrelation pattern
   - Route to appropriate demodulator
   - Create block: `ieee80211_phy_detector`

**Step 4.2: Unified Rate Enumeration**

Create common rate definition in `include/ieee80211/rates.h`:

```cpp
namespace gr::ieee80211 {
  enum class wifi_rate {
    // 802.11b DSSS/CCK
    DSSS_1M_LONG,
    DSSS_2M_LONG,
    DSSS_5_5M_LONG,
    DSSS_11M_LONG,
    DSSS_2M_SHORT,
    DSSS_5_5M_SHORT,
    DSSS_11M_SHORT,

    // 802.11a/g OFDM
    OFDM_6M,
    OFDM_9M,
    OFDM_12M,
    // ... continue for all rates up to 802.11ac
  };

  struct rate_info {
    wifi_rate rate;
    float mbps;
    modulation_type mod;  // DSSS, OFDM
    coding_type coding;   // NONE, BCC, LDPC
    int bandwidth_mhz;
    // ... other properties
  };

  const rate_info& get_rate_info(wifi_rate r);
}
```

**Step 4.3: Common MAC Frame Structure**

1. **MAC Frame Parser/Generator:**
   - Create `lib/mac/frame.cc` with IEEE 802.11 MAC frame handling
   - Support frame types: Data, Management, Control
   - Address handling (1-4 addresses)
   - Sequence number management
   - Duration/ID field

2. **PLCP Abstraction:**
   - Create `lib/phy/plcp.h` interface
   - Implement DSSS PLCP: `lib/phy/plcp_dsss.cc`
   - Implement OFDM PLCP: `lib/phy/plcp_ofdm.cc`
   - Unified API for upper layers

**Step 4.4: Rate Adaptation Framework**

1. **Create Rate Adaptation Block:**
   - New block: `ieee80211_rate_adapter`
   - Monitor packet success/failure via feedback
   - Implement Minstrel or AARF algorithm
   - Support cross-mode adaptation (DSSS ↔ OFDM)

2. **Link Quality Monitoring:**
   - Collect RSSI, SNR, FCS success rate
   - Sliding window statistics (last 10 packets)
   - Recommend rate adjustments
   - Hysteresis to prevent thrashing

3. **Automatic Fallback:**
   - On decode failures, recommend lower rate
   - On consecutive successes, try higher rate
   - Mode switching: OFDM → DSSS in low SNR
   - DSSS → OFDM when SNR improves

### Phase 5: Integration Testing & Examples

**Step 5.1: Example Flowgraphs**

Create comprehensive examples in `examples/`:

1. **`dsss_tx_rx_loopback.grc`:**
   - File-based DSSS transmit/receive
   - All 4 data rates demonstrated
   - Both preamble types
   - Signal quality visualization

2. **`usrp_dsss_transceiver.grc`:**
   - USRP-based 802.11b transceiver
   - Interactive rate selection
   - Real-time statistics display
   - Packet error rate monitoring

3. **`multi_mode_transceiver.grc`:**
   - Unified 802.11b/a/g/n/ac transceiver
   - Automatic mode selection
   - Rate adaptation demonstration
   - Cross-mode communication

4. **`interoperability_test.grc`:**
   - Communication with commercial WiFi devices
   - Capture and decode real 802.11b traffic
   - Transmit compatible frames
   - Monitor mode support

**Step 5.2: Unit Tests**

Create comprehensive test suite in `lib/dsss/qa_*.cc`:

1. **Test Scrambler/Descrambler:**
   - Round-trip data integrity
   - Correct initialization states
   - Known test vectors from IEEE spec

2. **Test PLCP Header:**
   - CRC-16 calculation
   - Length field for all rates
   - Service field encoding
   - Header parsing

3. **Test Modulation:**
   - DBPSK symbol generation/detection
   - DQPSK symbol generation/detection
   - CCK chip table accuracy
   - Known modulation test vectors

4. **Test Synchronization:**
   - Barker correlation peak detection
   - Threshold behavior
   - PLL lock and tracking
   - State machine transitions

**Step 5.3: Integration Tests**

1. **File-Based Tests:**
   - Pre-recorded signal files for all rates
   - Decode and verify known packet contents
   - Measure packet error rate vs. SNR
   - Benchmark processing latency

2. **Loopback Tests:**
   - TX → RX same-process loopback
   - All rate combinations
   - Varying packet sizes
   - Stress testing (continuous operation)

3. **Cross-Mode Tests:**
   - DSSS TX → OFDM RX fallback detection
   - Mode switching latency
   - Rate adaptation behavior
   - Multi-rate scenario handling

### Phase 6: Documentation & Polish

**Step 6.1: API Documentation**

1. **Doxygen Comments:**
   - Document all public classes and methods
   - Explain block parameters and behavior
   - Include usage examples
   - Document signal flow and state machines

2. **User Manual:**
   - Create `docs/dsss/user_guide.md`
   - Explain 802.11b PHY layer
   - Block usage instructions
   - Troubleshooting guide
   - Performance tuning tips

**Step 6.2: Update README**

Update main README.md to reflect new capabilities:

```markdown
# gr-ieee80211: Complete WiFi Evolution Platform

A GNU Radio based WiFi platform supporting **IEEE 802.11b/a/g/n/ac** with single-user
and multi-user MIMO capability.

## Supported Standards

- **802.11b (DSSS/CCK)**: 1, 2, 5.5, 11 Mbps - NEW!
- **802.11a/g (OFDM)**: 6-54 Mbps
- **802.11n (HT)**: Up to 2x2 MIMO, 6.5-300 Mbps
- **802.11ac (VHT)**: Up to 2x2 MU-MIMO, 6.5-866 Mbps

## Features

- Complete WiFi PHY layer from 1 Mbps (DSSS) to 866 Mbps (VHT)
- Legacy 802.11b support for IoT and backward compatibility
- Automatic rate adaptation across all modes
- SISO, SU-MIMO, and MU-MIMO support
- Signal quality metrics (RSSI, SNR, FCS stats)
- Comprehensive examples and test suite

...
```

**Step 6.3: Migration Guide**

Create `docs/MIGRATION_GUIDE.md` for existing gr-ieee80211 users:

- Explain new DSSS blocks
- How to enable/disable DSSS support
- Compatibility with existing flowgraphs
- New features and APIs
- Breaking changes (if any)

**Step 6.4: Contributing Guide**

Update `CONTRIBUTING.md`:

- Code style guidelines for DSSS code
- Testing requirements for new features
- How to add new rates or modes
- Performance testing methodology

### Phase 7: Advanced Features (Optional but Recommended)

**Step 7.1: PCAP Capture/Replay**

1. **PCAP Writer Block:**
   - Save decoded packets to PCAP format
   - Include radiotap header with RSSI, rate, channel
   - Compatible with Wireshark analysis

2. **PCAP Reader Block:**
   - Load packets from PCAP files
   - Replay through DSSS/OFDM transmitters
   - Useful for testing and interoperability

**Step 7.2: Spectrum Visualization**

1. **Channel State Display:**
   - Real-time visualization of detected preambles
   - Show DSSS vs. OFDM activity
   - Interference detection

2. **Constellation Display:**
   - Show DBPSK/DQPSK constellation
   - CCK decision boundaries
   - Signal quality visualization

**Step 7.3: MAC Layer Development**

1. **Basic MAC Functions:**
   - CSMA/CA with exponential backoff
   - ACK frame generation/handling
   - RTS/CTS for hidden node problem
   - Note: Will be non-real-time due to GNU Radio constraints

2. **Frame Handling:**
   - Association request/response
   - Beacon generation/parsing
   - Probe request/response
   - Data frame queueing

**Step 7.4: Additional Modulation Support**

1. **PBCC (Packet Binary Convolutional Coding):**
   - Optional 802.11b high-rate mode
   - 22 and 33 Mbps data rates
   - Convolutional encoding for DSSS

2. **Antenna Diversity:**
   - Support for multiple receive antennas
   - Selection combining
   - Diversity gain in DSSS mode

## Implementation Guidelines

### Code Quality Standards

1. **Follow Existing Patterns:**
   - Study gr-ieee80211 coding style
   - Use same naming conventions
   - Match indentation and formatting
   - Follow established block structure

2. **Error Handling:**
   - Use exceptions for construction failures
   - Return error codes from work functions
   - Log errors using GR logging framework
   - Provide helpful error messages

3. **Performance:**
   - Profile critical paths
   - Use VOLK where beneficial
   - Minimize memory allocations in work functions
   - Pre-compute lookup tables

4. **Thread Safety:**
   - Use std::mutex for shared state
   - Avoid race conditions in message handlers
   - Use atomic operations where appropriate

5. **Documentation:**
   - Every public method needs Doxygen comment
   - Explain non-obvious algorithms
   - Reference IEEE 802.11 spec sections
   - Include code examples

### Testing Requirements

1. **Every block must have:**
   - Unit tests with >80% coverage
   - Known test vectors from spec
   - Edge case testing
   - Performance benchmarks

2. **Integration testing:**
   - File-based loopback tests
   - USRP hardware validation (if available)
   - Interoperability tests with commercial devices
   - Long-duration stability tests

3. **Continuous Integration:**
   - Set up GitHub Actions workflow
   - Build on Ubuntu 22.04 + GR 3.10
   - Run all tests automatically
   - Generate coverage reports

### Git Workflow

1. **Branch Strategy:**
   - Create feature branch: `feature/dsss-integration`
   - Commit frequently with clear messages
   - Use conventional commit format:
     - `feat: Add DSSS receiver block`
     - `fix: Correct CCK correlation threshold`
     - `docs: Update README with 802.11b support`
     - `test: Add DSSS scrambler unit tests`

2. **Commit Organization:**
   - Logical, atomic commits
   - Each commit should compile
   - Group related changes
   - Separate refactoring from features

3. **Pull Request Preparation:**
   - Squash work-in-progress commits
   - Write comprehensive PR description
   - Include before/after performance data
   - List breaking changes clearly

## Success Criteria

Your integration is complete when:

- ✅ All DSSS blocks compile and load in GRC
- ✅ All unit tests pass (>80% coverage)
- ✅ Example flowgraphs run successfully
- ✅ USRP loopback demonstrates all rates (1-11 Mbps)
- ✅ FCS validation working on both TX and RX
- ✅ Signal quality metrics (RSSI/SNR) reported
- ✅ Rate adaptation functional across DSSS rates
- ✅ No regressions in existing OFDM functionality
- ✅ Documentation complete (API, user guide, examples)
- ✅ Code passes linting and style checks
- ✅ Performance meets or exceeds original gr-wifi-dsss
- ✅ Multi-mode examples demonstrate DSSS + OFDM

## Expected Deliverables

1. **Source Code:**
   - All DSSS blocks in `lib/dsss/`, `include/ieee80211/dsss/`
   - Pybind11 bindings in `python/bindings/`
   - YAML GRC definitions in `grc/`
   - Updated CMake build system

2. **Tests:**
   - Unit tests: `lib/dsss/qa_*.cc`
   - Integration tests: `examples/test_*.grc`
   - Performance benchmarks: `examples/benchmark_*.grc`

3. **Documentation:**
   - Updated README.md
   - User guide: `docs/dsss/user_guide.md`
   - API documentation (Doxygen)
   - Migration guide: `docs/MIGRATION_GUIDE.md`

4. **Examples:**
   - At least 4 complete GRC flowgraphs demonstrating DSSS
   - Multi-mode transceiver example
   - Interoperability test setup

5. **Performance Report:**
   - Throughput measurements (all rates)
   - CPU utilization data
   - Packet error rate vs. SNR curves
   - Comparison with original gr-wifi-dsss

## Timeline Estimate

- **Weeks 1-2:** Code import, namespace refactoring, GR 3.10 port
- **Weeks 3-4:** Feature enhancements (FCS, adaptive sync, metrics)
- **Weeks 5-6:** Multi-mode architecture and rate adaptation
- **Weeks 7-8:** Testing, documentation, examples
- **Weeks 9-10:** Performance optimization, bug fixes, polish

Total: **10 weeks for complete integration**

## Resources & References

1. **IEEE Standards:**
   - IEEE 802.11-2020 (primary reference)
   - Section 17: HR/DSSS PHY specification
   - Section 18: OFDM PHY specification

2. **Source Repositories:**
   - gr-wifi-dsss: https://github.com/r4d10n/gr-wifi-dsss
   - gr-ieee80211: https://github.com/cloud9477/gr-ieee80211

3. **GNU Radio Documentation:**
   - GNU Radio 3.10 API: https://www.gnuradio.org/doc/doxygen/
   - OOT Module Tutorial: https://wiki.gnuradio.org/index.php/OutOfTreeModules
   - Pybind11 Guide: https://pybind11.readthedocs.io/

4. **Related Projects:**
   - gr-ieee802-11 (Bloessl): https://github.com/bastibl/gr-ieee802-11
   - wifite (testing): https://github.com/derv82/wifite2

## Questions to Consider

As you implement, address these design questions:

1. **Namespace:** Should DSSS blocks be under `gr::ieee80211::dsss` or fully integrated into `gr::ieee80211`?

2. **Mode Selection:** Should mode selection be automatic, manual, or both? How to handle ambiguous cases?

3. **Sample Rate:** How to handle different sample rates between DSSS (11 Msps) and OFDM (20 MHz)? Resampling block needed?

4. **Backward Compatibility:** Should existing gr-ieee80211 flowgraphs work unchanged, or acceptable to require updates?

5. **MAC Layer:** Unified MAC for both DSSS and OFDM, or separate MAC blocks?

6. **Rate Adaptation:** Single algorithm for all modes, or mode-specific algorithms?

7. **Configuration:** Runtime rate switching, or compile-time mode selection?

## Final Notes

This is an ambitious integration that will create the most comprehensive open-source WiFi platform available. Take a methodical, phase-by-phase approach:

1. **Start Small:** Get basic DSSS RX/TX working first
2. **Test Early:** Validate each component before moving on
3. **Document as You Go:** Don't leave documentation for the end
4. **Ask Questions:** If design decisions are unclear, document trade-offs
5. **Preserve Quality:** Don't sacrifice code quality for speed

The goal is not just to merge code, but to create a production-quality, maintainable, well-documented platform that serves researchers, educators, and developers for years to come.

Good luck! This is an important contribution to the open-source SDR community.

---

## Appendix: Quick Start Checklist

Once you start, follow this checklist:

- [ ] Clone gr-wifi-dsss and read ANALYSIS_REPORT.md
- [ ] Create feature branch in gr-ieee80211 fork
- [ ] Set up build environment (Ubuntu 22.04, GR 3.10)
- [ ] Import DSSS source files to new directory structure
- [ ] Refactor namespaces from wifi_dsss to ieee80211
- [ ] Update CMake to compile DSSS blocks
- [ ] Convert GRC XML to YAML
- [ ] Create Pybind11 bindings
- [ ] Verify blocks load in GRC
- [ ] Port unit tests
- [ ] Create basic loopback example
- [ ] Test USRP operation
- [ ] Add FCS validation
- [ ] Implement adaptive synchronization
- [ ] Add signal quality metrics
- [ ] Create multi-mode selector block
- [ ] Implement rate adaptation
- [ ] Create comprehensive examples
- [ ] Write documentation
- [ ] Performance testing
- [ ] Create pull request

---

**Remember:** The analysis report (ANALYSIS_REPORT.md) contains detailed architectural information, code structure analysis, and specific recommendations. Reference it throughout the implementation.
