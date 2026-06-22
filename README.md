# 📈 AI-Based Stock Market Event Correlation Platform

[![GitHub Repo](https://img.shields.io/badge/GitHub-Repository-blue?logo=github)](https://github.com/mukeshchoudharyy08-tech/stock-market-platfom-.git)

A **C++ console application** that demonstrates how core data structures and algorithms can be applied to model real-world stock market scenarios — including news processing, event impact ranking, historical data lookup, sector relationship modeling, and influence propagation.

---

## 🚀 Features

| Module | Data Structure / Algorithm | Description |
|--------|---------------------------|-------------|
| **1. News Processing** | Queue (FIFO) | Simulates a news ingestion pipeline — articles are enqueued and processed in first-in-first-out order. |
| **2. Event Impact Ranking** | Quick Sort | Ranks market events by their influence score in descending order using the Quick Sort algorithm. |
| **3. Historical Market Search** | Binary Search | Performs efficient O(log n) lookup of historical stock closing prices by date. |
| **4. Sector Relationship Modeling** | Graph (Adjacency List) | Builds an undirected graph of sector-to-sector relationships and displays the adjacency list. |
| **5. Influence Network Discovery** | BFS (Breadth-First Search) | Traces how an event's impact propagates across connected sectors level by level. |

---

## 📁 Project Structure

```
stock-market-platfom-/
├── stock_market_platform.cpp   # Main source code (all 5 modules + menu)
├── news.txt                    # Sample news articles (pipe-delimited)
├── events.txt                  # Market events with influence scores
├── sectors.txt                 # Sector relationship pairs
├── stock_records.txt           # Historical stock prices (date|price)
└── README.md                   # This file
```

---

## 🛠️ Prerequisites

- **C++ Compiler** with C++11 (or later) support  
  - `g++` (GCC), `clang++`, or MSVC
- **Operating System**: macOS, Linux, or Windows

---

## ⚙️ How to Compile & Run

### 1. Clone the Repository

```bash
git clone https://github.com/mukeshchoudharyy08-tech/stock-market-platfom-.git
cd stock-market-platfom-
```

### 2. Compile

```bash
g++ -std=c++14 -o stock_market_platform stock_market_platform.cpp
```

### 3. Run

```bash
./stock_market_platform
```

> **Note:** Make sure the data files (`news.txt`, `events.txt`, `sectors.txt`, `stock_records.txt`) are in the **same directory** as the executable.

---

## 🖥️ Usage

On running the program, an interactive menu is displayed:

```
=====================================================================
   AI-BASED STOCK MARKET EVENT CORRELATION PLATFORM - DEMO MENU
=====================================================================
 1. News Processing                 (Queue)
 2. Event Impact Ranking             (Quick Sort)
 3. Historical Market Search         (Binary Search)
 4. Sector Relationship Modeling     (Graph)
 5. Influence Network Discovery      (BFS)
 6. Run ALL modules in sequence
 0. Exit
=====================================================================
Enter your choice:
```

- Enter a number **1–5** to run a specific module.
- Enter **6** to run all modules sequentially.
- Enter **0** to exit.

---

## 📄 Data File Formats

All data files use **pipe (`|`) delimiters**.

### `news.txt`
```
ID|Source|Headline
```
Example:
```
1|Reuters|Fed signals possible rate cut next quarter
2|Bloomberg|TechCorp announces record quarterly earnings
```

### `events.txt`
```
EventName|InfluenceScore
```
Example:
```
Fed Interest Rate Decision|92
TechCorp Earnings Report|68
```

### `sectors.txt`
```
SectorA|SectorB
```
Each line defines an undirected relationship between two sectors.  
Example:
```
Semiconductors|Technology
Semiconductors|Automotive
```

### `stock_records.txt`
```
DateKey(YYYYMMDD)|ClosePrice
```
Records **must be sorted by date** for binary search to work correctly.  
Example:
```
20260101|142.50
20260105|145.10
```

---

## 🧠 Algorithms & Data Structures Used

| Concept | Where Used | Time Complexity |
|---------|-----------|-----------------|
| **Queue (FIFO)** | News article processing pipeline | O(n) |
| **Quick Sort** | Ranking events by influence score | O(n log n) avg |
| **Binary Search** | Historical stock price lookup by date | O(log n) |
| **Graph (Adjacency List)** | Modeling sector-to-sector relationships | O(V + E) |
| **BFS** | Tracing influence propagation across sectors | O(V + E) |

---

## 🎨 Terminal Colors

The application uses **ANSI escape codes** for colorful terminal output:

- 🔴 **Red** — High-impact events / errors
- 🟡 **Yellow** — Medium-impact events / sorting module
- 🟢 **Green** — Low-impact events / search module
- 🔵 **Blue** — BFS traversal
- 🟣 **Magenta** — Graph module
- 🔷 **Cyan** — News queue module

> Colors work on most modern terminals (macOS Terminal, iTerm2, Linux terminals, Windows Terminal). Legacy Windows CMD may not render them correctly.

---

## 📝 License

This project is for **educational and demonstration purposes**.
