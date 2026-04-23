# 🚀 Low-Latency Risk Management System (HFT Style)

A multi-threaded C++ Risk Management System simulating pre-trade validation used in High-Frequency Trading (HFT).

## 🔥 Features
- Multi-threaded order processing
- Pre-trade risk checks:
  - Max order size
  - Max position
  - Max notional
- Shared risk state
- Low-latency design (minimal locking)

## 🏗️ Architecture

Order Producer → RMS Engine → Execution

## ⚙️ Build

```bash
mkdir build && cd build
cmake ..
make