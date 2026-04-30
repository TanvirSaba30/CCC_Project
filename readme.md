# Minimum Coin Change System

## Overview

A C++ terminal application that solves the **Minimum Coin Change Problem** using:

- **Greedy Algorithm** (primary — fastest, largest denomination first)
- **Dynamic Programming** (fallback — used when greedy is non-optimal)

-----

## Files

|File             |Description     |
|-----------------|----------------|
|`coin_change.cpp`|Main source code|
|`README.md`      |This file       |

-----

## How to Compile & Run

### Linux / macOS / WSL

```bash
g++ -std=c++17 -o coin_change coin_change.cpp
./coin_change
```

### Windows (MinGW)

```bash
g++ -std=c++17 -o coin_change.exe coin_change.cpp
coin_change.exe
```

-----

## Features

###  Greedy Algorithm

- Picks the **largest denomination first** and repeats.
- Works perfectly for **canonical** systems (USD, BDT, EUR, etc.)
- Time Complexity: **O(D)** where D = number of denominations

###  Dynamic Programming

- Always finds the **globally optimal** solution.
- Automatically triggered when greedy is **sub-optimal**.
- Time Complexity: **O(amount × D)**

###  Edge Case Handling

|Edge Case              |Behavior                    |
|-----------------------|----------------------------|
|Amount = 0             |Reports 0 coins needed      |
|Negative amount        |Displays error              |
|Non-canonical system   |Auto-falls back to DP       |
|Amount not achievable  |Reports “cannot make amount”|
|Duplicate denominations|Deduplicated automatically  |
|Invalid input (letters)|Graceful error message      |

-----

## Demo: Non-Canonical System {1, 3, 4}

For **amount = 6**:

|Method|Coins Used|Total        |
|------|----------|-------------|
|Greedy|4+1+1     |**3 coins** |
|DP    |3+3       |**2 coins** |

The program **detects** this mismatch and **switches to DP automatically**.

-----

## Denomination Presets

1. **Bangladeshi Taka (BDT):** 1, 2, 5, 10, 20, 50, 100, 200, 500, 1000
1. **US Dollar (cents):** 1, 5, 10, 25, 50, 100
1. **Non-Canonical Demo:** 1, 3, 4

-----

## Algorithm Summary

### Greedy

```
sort denominations descending
for each denomination:
    use as many as possible (amount / denomination)
    subtract from remaining amount
```

### Dynamic Programming

```
dp[0] = 0
for i from 1 to amount:
    for each coin c:
        if dp[i - c] + 1 < dp[i]:
            dp[i] = dp[i - c] + 1
            lastCoin[i] = c
backtrack using lastCoin[] to find coins used
```

-----

## Requirements

- C++17 or later
- Terminal with ANSI color support (Linux/macOS natively; Windows via Windows Terminal or WSL)