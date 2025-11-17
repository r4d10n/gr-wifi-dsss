# gr-wifi-dsss Examples

This directory contains example flowgraphs demonstrating the use of the gr-wifi-dsss module for IEEE 802.11b Direct Sequence Spread Spectrum (DSSS) communication.

## Overview

The gr-wifi-dsss module implements the physical layer (PHY) of IEEE 802.11b DSSS, supporting data rates from 1 Mbps to 11 Mbps with both long and short preambles.

## Requirements

### Software Requirements
- GNU Radio 3.10 or later
- Python 3
- gr-wifi-dsss module (this module)

### Hardware Requirements (for USRP examples)
- Ettus USRP (B200, B210, N200, N210, X300, etc.)
- Two USRPs for full TX/RX testing (or one USRP with loopback cable)
- Appropriate antennas for your frequency band

## Example Flowgraphs

### 1. Simulation Examples (No Hardware Required)

#### `sim_dsss_loopback.grc`
**Complete DSSS transceiver simulation with channel model**

This flowgraph demonstrates a complete DSSS link without requiring any hardware. It includes:
- Packet generation with configurable data rate
- Complete DSSS transmitter chain
- Channel model with addable noise
- Complete DSSS receiver chain
- Real-time visualization of transmitted and received packets

**Parameters:**
- `Data Rate`: Select from 1M, 2M, 5.5M, 11M (long/short preamble)
- `Noise Voltage`: Adjust channel noise level (0-0.1)
- `Sample Rate`: 2 MSps (fixed)

**Usage:**
```bash
gnuradio-companion sim_dsss_loopback.grc
```

**Features:**
- Time domain visualization of transmitted signal
- Frequency domain visualization
- TX/RX packet monitoring
- No hardware required
- Perfect for algorithm testing and development

### 2. USRP Examples (Hardware Required)

#### `usrp_dsss_tx.grc`
**DSSS Transmitter with USRP**

Transmits 802.11b DSSS packets using a USRP device.

**Parameters:**
- `tx_dev`: USRP device address (e.g., "name=NI290101")
- `tx_subdev`: USRP subdevice spec (e.g., "A:A")
- `freq_data`: Center frequency (default: 915 MHz)
- `tx_gain`: Normalized TX gain (0-1, default: 0.5)
- `drate`: Data rate selection (0-6)
- `samp_rate`: 2 MSps

**Data Rates:**
- 0: Long-1Mbps (DBPSK, Barker code)
- 1: Long-2Mbps (DQPSK, Barker code)
- 2: Long-5.5Mbps (DQPSK, CCK)
- 3: Long-11Mbps (DQPSK, CCK)
- 4: Short-2Mbps (DQPSK, Barker code)
- 5: Short-5.5Mbps (DQPSK, CCK)
- 6: Short-11Mbps (DQPSK, CCK)

**Usage:**
1. Connect USRP to computer
2. Update `tx_dev` variable with your USRP address
3. Run: `gnuradio-companion usrp_dsss_tx.grc`
4. Adjust frequency and gain as needed
5. Monitor transmitted packets in the GUI

**Notes:**
- Ensure you have appropriate license/permission for your frequency
- Default frequency (915 MHz) is in ISM band in many regions
- Adjust gain to avoid saturation

#### `usrp_dsss_rx.grc`
**DSSS Receiver with USRP**

Receives and decodes 802.11b DSSS packets using a USRP device.

**Parameters:**
- `rx_dev`: USRP device address (e.g., "name=MyB210")
- `rx_subdev`: USRP subdevice spec (e.g., "A:B")
- `freq_data`: Center frequency (default: 2.4 GHz)
- `rx_gain`: Normalized RX gain (0-1, default: 0.6)
- `preType`: Preamble type (True=Long, False=Short)
- `samp_rate`: 2 MSps

**Usage:**
1. Connect USRP to computer
2. Update `rx_dev` variable with your USRP address
3. Run: `gnuradio-companion usrp_dsss_rx.grc`
4. Set preamble type to match transmitter
5. Adjust frequency and gain to match transmitter
6. Monitor received packets in the GUI

**Notes:**
- Must match TX frequency exactly
- Preamble type must match transmitter
- Adjust RX gain for optimal SNR without saturation

#### `usrp_selfloop.grc`
**DSSS TX/RX Loopback Test**

Complete transceiver using a single USRP for testing. Can be used with:
- Full-duplex capable USRP (e.g., B210)
- Loopback cable with attenuator (30+ dB recommended)
- Two-USRP setup

**Parameters:**
- `dev_id`: USRP device address
- `freq`: Center frequency (default: 2.6 GHz)
- `rx_gain`: RX gain (0-1, default: 0.6)
- `drate`: Data rate (0-6)

**Usage:**
```bash
gnuradio-companion usrp_selfloop.grc
```

**Hardware Setup:**
1. **Option A - Loopback Cable:**
   - Connect TX port to RX port with cable
   - Add 30-40 dB attenuator to prevent receiver saturation

2. **Option B - Over-the-Air:**
   - Use full-duplex USRP (B210)
   - Set appropriate frequency
   - Add physical separation or shielding if needed

## Block Descriptions

### wifi_dsss_ppdu_prefixer
Adds PLCP preamble and header to PSDU (MAC frame). Supports all 802.11b data rates.

**Parameters:**
- `rate`: Data rate selection (0-6)

**Ports:**
- Input: `psdu_in` (message port for PDUs)
- Output: `ppdu_out` (message port for PPDUs)

### wifi_dsss_ppdu_chip_mapper_bc
Maps bits to DSSS chips using Barker or CCK codes.

**Parameters:**
- `lentag`: Length tag name (default: "psdu_len")

**Ports:**
- Input: byte stream with length tags
- Output: complex chip stream

### wifi_dsss_chip_sync_c
Performs packet detection, synchronization, and decoding.

**Parameters:**
- `preType`: Preamble type (True=Long, False=Short)
- `threshold`: Detection threshold (default: 8.0)

**Ports:**
- Input: complex chip stream
- Output: `psdu_out` (message port for decoded PDUs)

## Signal Processing Chain

### Transmitter Chain
```
PDU Generation → PPDU Prefixer → PDU to Tagged Stream →
Chip Mapper → RRC Filter (SPS=4) → USRP/Channel
```

### Receiver Chain
```
USRP/Channel → RRC Matched Filter → Clock Sync →
Chip Sync & Decoder → Decoded PDU
```

## Troubleshooting

### No Packets Received
1. Check frequency match between TX and RX
2. Verify preamble type matches
3. Increase RX gain
4. Check for hardware connection
5. Verify USRP device addresses

### High Error Rate
1. Reduce noise (in simulation)
2. Increase TX power / RX gain
3. Reduce distance or add LOS path
4. Check for interference
5. Verify sample rate is exactly 2 MSps

### USRP Errors
1. Update UHD to latest version
2. Check USB cable and connection
3. Verify device address with `uhd_find_devices`
4. Check for firmware/FPGA updates

## Performance Tips

1. **Optimal Sample Rate:** Use exactly 2 MSps for best performance
2. **Gain Settings:**
   - TX: Start at 0.5, adjust to avoid saturation
   - RX: Start at 0.6, increase if weak signal
3. **Frequency Selection:**
   - 2.4 GHz band: Avoid WiFi channels (use 2.3-2.4 or 2.48-2.5 GHz)
   - 900 MHz ISM: Check local regulations
4. **Preamble Selection:**
   - Long preamble: More robust, better for weak signals
   - Short preamble: Faster, higher throughput

## Additional Resources

- IEEE 802.11-1999 Standard (original DSSS spec)
- IEEE 802.11b-1999 (HR-DSSS amendment)
- GNU Radio Wiki: https://wiki.gnuradio.org/
- UHD Documentation: https://files.ettus.com/manual/

## License

These examples are provided under the GPL-3.0-or-later license, consistent with the gr-wifi-dsss module.

## Authors

Based on the original gr-ieee802-11 module, adapted for GNU Radio 3.10+.

## Support

For issues, questions, or contributions:
- Check the GNU Radio mailing list
- File issues on the project repository
- Consult the GNU Radio wiki

---

**Last Updated:** November 2025
**GNU Radio Version:** 3.10+
**Module Version:** Compatible with gr-wifi-dsss master branch
