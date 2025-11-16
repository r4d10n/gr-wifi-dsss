# Quick Start: Integrating gr-wifi-dsss into gr-ieee80211

## Overview

This guide provides step-by-step instructions for using the integration prompt to merge gr-wifi-dsss (802.11b DSSS/CCK) into gr-ieee80211 (802.11a/g/n/ac OFDM) using Claude in a web browser.

## Prerequisites

- Fork of https://github.com/cloud9477/gr-ieee80211
- Access to Claude Code (web interface)
- Basic understanding of GNU Radio and 802.11 WiFi standards

## Step-by-Step Instructions

### Step 1: Fork the gr-ieee80211 Repository

1. Go to: https://github.com/cloud9477/gr-ieee80211
2. Click the "Fork" button in the top-right corner
3. Select your GitHub account as the destination
4. Wait for the fork to complete

### Step 2: Open Fork in Claude Code

1. Navigate to your forked repository on GitHub
2. Copy the repository URL (e.g., `https://github.com/YOUR_USERNAME/gr-ieee80211`)
3. Open Claude Code web interface
4. Import the repository by providing the URL

### Step 3: Prepare the Integration Prompt

1. Open the file `INTEGRATION_PROMPT.md` in this repository
2. Scroll down to the section "# INTEGRATION PROMPT (Copy everything below this line)"
3. **Copy everything from that line to the end of the file**
4. The prompt is ~700 lines and contains:
   - Complete context about both projects
   - Detailed implementation phases
   - Code quality guidelines
   - Testing requirements
   - Success criteria

### Step 4: Start the Integration in Claude Code

1. In Claude Code, paste the entire integration prompt into the chat
2. Claude will analyze the prompt and create an implementation plan
3. Review the plan and approve it
4. Claude will begin the integration process

### Step 5: Monitor Progress

Claude will work through the following phases:

**Phase 1: Code Import (Weeks 1-2)**
- Fetch gr-wifi-dsss source code
- Refactor namespaces (wifi_dsss → ieee80211)
- Integrate into directory structure
- Update build system

**Phase 2: GNU Radio 3.10 Compatibility (Concurrent)**
- Convert SWIG to Pybind11
- Convert XML GRC blocks to YAML
- Update CMake for GR 3.10
- Modernize C++ code (C++17)

**Phase 3: Feature Enhancements (Weeks 3-4)**
- Add FCS validation
- Implement adaptive synchronization
- Add signal quality metrics (RSSI, SNR)
- VOLK optimization for CCK

**Phase 4: Multi-Mode Architecture (Weeks 5-6)**
- Create mode selector block
- Unified rate enumeration
- Common MAC frame structure
- Rate adaptation framework

**Phase 5: Testing & Examples (Weeks 7-8)**
- Create example flowgraphs
- Comprehensive unit tests
- Integration tests
- USRP validation

**Phase 6: Documentation (Concurrent)**
- API documentation (Doxygen)
- User guide
- Updated README
- Migration guide

**Phase 7: Advanced Features (Weeks 9-10, Optional)**
- PCAP capture/replay
- Spectrum visualization
- Basic MAC functions
- PBCC support

### Step 6: Review and Test

As Claude completes each phase:

1. **Review the Code:**
   - Check for code quality and consistency
   - Verify namespace integration
   - Look for potential issues

2. **Test Functionality:**
   - Compile the code
   - Run unit tests
   - Test example flowgraphs
   - Validate with hardware (if available)

3. **Provide Feedback:**
   - Report any issues to Claude
   - Request clarifications
   - Ask for modifications

### Step 7: Finalize Integration

Once all phases are complete:

1. **Run Full Test Suite:**
   ```bash
   cd build
   make test
   ```

2. **Test Example Flowgraphs:**
   - Open each .grc file in GNU Radio Companion
   - Execute and verify functionality
   - Check signal quality metrics

3. **Performance Validation:**
   - Run benchmark flowgraphs
   - Measure throughput at all rates
   - Compare with baseline performance

4. **Documentation Review:**
   - Read through updated README
   - Verify user guide accuracy
   - Check API documentation completeness

### Step 8: Create Pull Request (Optional)

If you want to contribute back to gr-ieee80211:

1. **Prepare Your Branch:**
   ```bash
   git checkout -b feature/dsss-integration
   git add .
   git commit -m "Add 802.11b DSSS/CCK support"
   git push origin feature/dsss-integration
   ```

2. **Open Pull Request:**
   - Go to your fork on GitHub
   - Click "Pull Request"
   - Provide comprehensive description (Claude can help write this)
   - Include before/after performance data
   - List all new features and changes

3. **Engage with Maintainers:**
   - Respond to code review comments
   - Make requested changes
   - Provide additional testing/documentation as needed

## Expected Timeline

- **Automated Work:** ~10 weeks of sequential implementation
- **Your Review Time:** ~2-4 hours per phase
- **Total Calendar Time:** 10-12 weeks (depending on testing iterations)

Note: Claude can work faster than human developers, but thorough testing and review are essential.

## Success Indicators

You'll know the integration is successful when:

✅ **Compilation:**
- All DSSS blocks compile without errors
- No warnings related to DSSS code
- Library links successfully

✅ **GRC Integration:**
- All DSSS blocks appear in GRC under [IEEE802.11] category
- Block parameters are configurable
- Blocks connect properly in flowgraphs

✅ **Functionality:**
- Example flowgraphs execute without errors
- DSSS receiver decodes packets correctly
- DSSS transmitter generates valid signals
- All 4 data rates (1, 2, 5.5, 11 Mbps) work

✅ **Quality:**
- Unit tests achieve >80% coverage
- All tests pass
- FCS validation working
- Signal metrics reported correctly

✅ **Performance:**
- Throughput meets expectations (near theoretical max)
- CPU utilization reasonable (<50% on modern CPU)
- No memory leaks
- Stable operation over hours

✅ **Integration:**
- OFDM functionality unchanged (no regressions)
- Multi-mode examples demonstrate both DSSS and OFDM
- Rate adaptation switches between modes appropriately

✅ **Documentation:**
- README updated with 802.11b support
- User guide explains DSSS blocks
- API documentation complete
- Examples well-commented

## Troubleshooting Common Issues

### Issue: Compilation Fails

**Symptoms:** CMake errors, linker errors, undefined references

**Solutions:**
- Verify GNU Radio 3.10 is installed: `gnuradio-config-info --version`
- Check all dependencies: VOLK, Boost, UHD
- Ensure CMakeLists.txt includes DSSS source files
- Review compiler errors and ask Claude to fix

### Issue: Blocks Don't Appear in GRC

**Symptoms:** DSSS blocks missing from block list

**Solutions:**
- Verify YAML files are in `grc/` directory
- Check YAML syntax (indentation is critical)
- Reload blocks in GRC: Tools → Reload Blocks
- Check GRC search path includes installation directory

### Issue: Runtime Errors

**Symptoms:** Flowgraph runs but crashes or produces no output

**Solutions:**
- Check GNU Radio log output for error messages
- Verify sample rates match (11 Msps for DSSS)
- Ensure message connections are correct (PDU ports)
- Use debug blocks to inspect data flow

### Issue: Poor Performance

**Symptoms:** Low throughput, high CPU usage, packet drops

**Solutions:**
- Enable VOLK profile: `volk_profile`
- Check if VOLK kernels are being used (Claude should have added)
- Reduce buffer sizes if memory-bound
- Profile code to find bottlenecks

### Issue: Decoding Failures

**Symptoms:** Receiver doesn't decode transmitted packets

**Solutions:**
- Check threshold parameter (try lower values: 1.5-3.0)
- Verify preamble type matches (long vs. short)
- Check frequency offset (CFO compensation needed?)
- Increase signal level (AGC or gain settings)
- Use spectrum analyzer to verify signal quality

### Issue: Interoperability Problems

**Symptoms:** Can't communicate with commercial WiFi devices

**Solutions:**
- Verify PLCP header format matches standard
- Check FCS calculation (must be IEEE 802.11 CRC-32)
- Ensure timing parameters are correct
- Verify center frequency and channel bandwidth
- Check MAC frame format

## Additional Resources

### Documentation in This Repository

- **ANALYSIS_REPORT.md**: Complete analysis of gr-wifi-dsss and integration feasibility
- **INTEGRATION_PROMPT.md**: Full prompt for Claude (what you'll paste)
- **README.md**: Original gr-wifi-dsss documentation

### External Resources

- **IEEE 802.11-2020 Standard**: Official specification (requires purchase or library access)
- **GNU Radio Wiki**: https://wiki.gnuradio.org/
- **gr-ieee80211 Documentation**: https://github.com/cloud9477/gr-ieee80211
- **DSSS Tutorial**: Search for "802.11b DSSS CCK tutorial" for background

### Getting Help

1. **Ask Claude:** Claude can troubleshoot issues and provide solutions
2. **GNU Radio Mailing List:** discuss-gnuradio@gnu.org
3. **gr-ieee80211 Issues:** Open issue on GitHub repository
4. **Stack Overflow:** Tag questions with [gnuradio] and [802.11]

## What Claude Will Create

By the end of the integration, you will have:

### New Source Files (~20-30 files)

**C++ Implementation:**
- `lib/dsss/chip_sync_c_impl.cc` - DSSS receiver
- `lib/dsss/ppdu_chip_mapper_bc_impl.cc` - DSSS transmitter
- `lib/dsss/ppdu_prefixer.cc` - PLCP header/preamble
- `lib/dsss/volk_kernels.cc` - VOLK optimizations
- `lib/utils/crc32.cc` - FCS calculation
- `lib/qa_dsss_*.cc` - Unit tests

**Headers:**
- `include/ieee80211/dsss/*.h` - Public APIs
- `lib/dsss/*_impl.h` - Private implementations

**Python Bindings:**
- `python/bindings/dsss_*.cc` - Pybind11 bindings

**GRC Blocks:**
- `grc/ieee80211_dsss_chip_sync_c.block.yml`
- `grc/ieee80211_dsss_ppdu_chip_mapper_bc.block.yml`
- `grc/ieee80211_dsss_ppdu_prefixer.block.yml`
- `grc/ieee80211_mode_selector.block.yml`
- `grc/ieee80211_rate_adapter.block.yml`

### Example Flowgraphs (~6-8 .grc files)

- DSSS loopback (file-based)
- USRP DSSS transceiver
- Multi-mode transceiver (DSSS + OFDM)
- Interoperability test
- Performance benchmark
- Rate adaptation demo

### Documentation (~5-10 markdown files)

- Updated README.md
- docs/dsss/user_guide.md
- docs/MIGRATION_GUIDE.md
- API documentation (generated by Doxygen)
- Example descriptions

### Test Suite (~15-20 test cases)

- Unit tests for all DSSS blocks
- Integration tests (loopback)
- Performance benchmarks
- Regression tests for OFDM

## Estimated Effort

**Claude's Work:**
- Code generation: ~80 hours equivalent
- Testing: ~20 hours equivalent
- Documentation: ~10 hours equivalent
- **Total: ~110 hours of development work**

**Your Work:**
- Setup and review: ~4-8 hours
- Testing and validation: ~10-15 hours
- Feedback and iterations: ~5-10 hours
- **Total: ~20-35 hours of your time**

## Final Checklist Before Starting

Before you paste the prompt to Claude, make sure:

- [ ] You have forked gr-ieee80211 to your account
- [ ] The fork is accessible in Claude Code
- [ ] You have copied the **complete** integration prompt (all ~700 lines)
- [ ] You understand the 7 implementation phases
- [ ] You have time to review and test each phase
- [ ] You have GNU Radio 3.10 installed for local testing (optional but recommended)
- [ ] You have USRP hardware available (optional, can use file-based tests)
- [ ] You're ready to commit 10-12 weeks to the integration

## Let's Begin!

Once you're ready:

1. Open `INTEGRATION_PROMPT.md` in this repository
2. Copy everything from "# INTEGRATION PROMPT (Copy everything below this line)" onward
3. Paste into Claude Code in your gr-ieee80211 fork
4. Let Claude work its magic!

Good luck with your integration! This will create the most comprehensive open-source WiFi platform available, supporting the complete evolution from 802.11b (1999) to 802.11ac (2013).

---

**Questions?** Ask Claude! It can help troubleshoot, explain concepts, and guide you through the process.
