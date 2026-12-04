# ⚡ C++20 LIMIT ORDER BOOK (LOB) MATCHING ENGINE

![C++20](https://img.shields.io/badge/C%2B%2B-20-00599C?style=for-the-badge&logo=c%2B%2B&logoColor=white)
![Build](https://img.shields.io/badge/Build-Passing-00FF66?style=for-the-badge)
![Architecture](https://img.shields.io/badge/Architecture-Price--Time%20Priority-blueviolet?style=for-the-badge)
![License](https://img.shields.io/badge/License-MIT-black?style=for-the-badge)

> **A deterministic, tick-accurate C++20 Limit Order Book and matching engine built for ultra-low-latency market microstructure simulation.**  
> Engineered from first principles with strict integer tick arithmetic, FIFO price-time priority, and zero floating-point drift.

---

## 🎯 The Vision

Financial matching engines live and die by determinism, speed, and memory predictability. This project implements a core **Limit Order Book (LOB)** capable of ingesting buy/sell limit orders, executing partial and full fills across multiple price levels in real time, and rendering live book depth.

Designed as the foundational core for a zero-allocation, pool-backed High-Frequency Trading (HFT) execution engine.

---

## ⚙️ Architecture & Data Flow

The engine eliminates floating-point precision hazards by representing all prices as **64-bit signed integer ticks** (`10000` ticks = `100.00`) and all quantities/IDs as **unsigned 64-bit integers** (`uint64_t`).

```text
                       INCOMING ORDER (ID, Side, Ticks, Qty)
                                        │
                                        ▼
                       ┌─────────────────────────────────┐
                       │      MATCHING ENGINE CORE       │
                       │   (Price-Time FIFO Priority)    │
                       └────────┬───────────────┬────────┘
                                │               │
                 Crosses Spread │               │ Resting Liquidity
                                ▼               ▼
                   ┌──────────────────┐   ┌───────────────────────────────┐
                   │  EXECUTION LOG   │   │          ORDER BOOK           │
                   │ (Partial / Full) │   │  ASKS: std::map<Ticks, FIFO>  │
                   └──────────────────┘   │  BIDS: std::map<Ticks, FIFO>  │
                                          └───────────────┬───────────────┘
                                                          │
                                                          ▼
                                          ┌───────────────────────────────┐
                                          │        O(1) ORDER INDEX       │
                                          │ unordered_map<ID, Side/Ticks> │
                                          └───────────────────────────────┘
