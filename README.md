# CPU Scheduling Algorithm Simulator — C++ 2025

## Overview
Console-based simulator implementing **4 CPU scheduling algorithms** with
real-time Gantt chart output and OS performance metrics.

## Algorithms Implemented
| # | Algorithm | Type |
|---|-----------|------|
| 1 | FCFS – First Come First Served | Non-Preemptive |
| 2 | SJF – Shortest Job First | Non-Preemptive |
| 3 | Round Robin | Preemptive |
| 4 | Priority Scheduling | Non-Preemptive |

## Metrics Computed (per algorithm)
- **Average Waiting Time**
- **Average Turnaround Time**
- **CPU Utilization (%)**

## Process Inputs
- Arrival Time
- Burst Time
- Priority (1 = highest priority)

## Build & Run

### Linux / macOS
```bash
make
./scheduler
```
Or directly:
```bash
g++ -std=c++17 -Wall -O2 -o scheduler scheduler.cpp
./scheduler
```

### Windows (MinGW)
```cmd
g++ -std=c++17 -Wall -O2 -o scheduler.exe scheduler.cpp
scheduler.exe
```

## Usage
1. Enter number of processes and their details (arrival, burst, priority).
2. Select algorithm from the menu (1–5 or run ALL).
3. View Gantt chart + metrics table instantly.
4. Re-run different algorithms **without recompilation**.
5. Option 6 lets you re-enter a new process set.
6. Enter `0` to exit.

## Sample Session
```
  How many processes? 3
  -- Process P1 --
     Arrival Time  : 0
     Burst Time    : 5
     Priority (1=highest): 2
  -- Process P2 --
     Arrival Time  : 1
     Burst Time    : 3
     Priority (1=highest): 1
  -- Process P3 --
     Arrival Time  : 2
     Burst Time    : 8
     Priority (1=highest): 3

  Choice: 1   ← FCFS

  Gantt Chart:
  +----------+------+----------------+
  |    P1    |  P2  |       P3       |
  +----------+------+----------------+
  0          5      8               16

  Avg Waiting Time    : 4.00 ms
  Avg Turnaround Time : 9.33 ms
  CPU Utilization     : 100.00 %
```

## File Structure
```
cpu_scheduler/
├── scheduler.cpp   ← Full source (~350 lines)
├── Makefile
└── README.md
```
