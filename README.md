# CPU Scheduling Algorithm Visualizer
### Console-Based C++ | Operating Systems Mini Project

---

## Project Description

A modular, object-oriented C++ console application that **simulates and visualizes six CPU scheduling algorithms**. For each algorithm it produces a text-based Gantt Chart, per-process performance metrics, and summary statistics. A built-in comparison mode lets you run all algorithms on the same input and instantly see which performs best.

---

## Features

- **6 Scheduling Algorithms** — FCFS, SJF, SRTF, Priority (NP & P), Round Robin
- **ASCII Gantt Chart** — both box-style and compact arrow-style
- **Full Metrics Table** — CT, TAT, WT, RT per process
- **Summary Statistics** — Avg WT, Avg TAT, CPU Utilization %, Throughput
- **Algorithm Comparison Table** — side-by-side view with best-pick highlights
- **Three Input Modes** — manual entry, predefined dataset, file-based input
- **Idle Time Handling** — CPU gaps represented as IDLE slots in Gantt
- **Clean OOP Design** — base Scheduler class with polymorphic derived schedulers

---

## Project Structure

```
CPU_Scheduler_Visualizer/
│
├── main.cpp                    # Entry point — menu-driven interface
│
├── models/
│   ├── Process.h               # Process class declaration
│   └── Process.cpp             # Process class implementation
│
├── schedulers/
│   ├── Scheduler.h             # Abstract base scheduler class
│   ├── Scheduler.cpp           # Base scheduler pipeline (run, display)
│   ├── FCFS.cpp                # First Come First Serve
│   ├── SJF.cpp                 # Shortest Job First (Non-Preemptive)
│   ├── SRTF.cpp                # Shortest Remaining Time First (Preemptive)
│   ├── Priority.cpp            # Priority NP + Priority Preemptive
│   └── RoundRobin.cpp          # Round Robin with configurable quantum
│
├── utils/
│   ├── GanttChart.h            # GanttChart class declaration
│   ├── GanttChart.cpp          # Box & compact Gantt chart renderer
│   ├── Metrics.h               # Metrics class declaration
│   └── Metrics.cpp             # Metrics calculation & display
│
├── input/
│   └── sample_input.txt        # Sample file input (PID AT BT Priority)
│
└── README.md
```

---

## Algorithms Explained

| Algorithm | Type | Key Property |
|-----------|------|-------------|
| **FCFS** | Non-Preemptive | Execute in order of arrival; simple but can cause convoy effect |
| **SJF** | Non-Preemptive | Pick the shortest job from ready queue; minimizes average WT |
| **SRTF** | Preemptive | Preempt running process if a shorter job arrives; optimal avg WT |
| **Priority (NP)** | Non-Preemptive | Pick highest priority job; run to completion; may starve low-priority |
| **Priority (P)** | Preemptive | Preempt if a higher priority job arrives; more responsive |
| **Round Robin** | Preemptive | Each process gets a time quantum; fair and good for interactive systems |

**Priority convention:** lower number = higher priority (e.g., priority 1 > priority 5).

---

## Metrics Defined

| Metric | Formula |
|--------|---------|
| Completion Time (CT) | Time when process finishes |
| Turnaround Time (TAT) | CT − Arrival Time |
| Waiting Time (WT) | TAT − Burst Time |
| Response Time (RT) | First CPU access − Arrival Time |
| CPU Utilization | (Busy Time / Total Span) × 100% |
| Throughput | Processes Completed / Total Time |

---

## How to Compile

### Using g++ (recommended)

```bash
g++ main.cpp models/Process.cpp utils/GanttChart.cpp utils/Metrics.cpp schedulers/Scheduler.cpp -o scheduler
```

### Run the program

```bash
./scheduler          # Linux / Mac / WSL
scheduler.exe        # Windows (MinGW)
```

### Requirements
- C++11 or later (`-std=c++11` flag if needed on older compilers)
- g++ 7.0+ or any modern C++ compiler

---

## How to Use

1. **Launch** the program — the main menu appears
2. **Load processes** using option 1 (manual), 2 (predefined), or 3 (file)
3. **View processes** with option 4 to confirm input
4. **Run an algorithm** with option 5 — select from the sub-menu
5. **Compare all algorithms** with option 6 — enter a time quantum for RR
6. **Exit** with option 0

### File Input Format (`input/sample_input.txt`)

```
PID  ArrivalTime  BurstTime  Priority
1    0            8          3
2    1            4          1
3    2            9          4
```

One process per line, space-separated integers.

---

## Example Output

### FCFS — Gantt Chart

```
  +------+------+------+------+------+
  |  P1  |  P2  |  P3  |  P4  |  P5  |
  +------+------+------+------+------+
  0      8      12     21     26     28
```

### SRTF — Process Metrics Table

```
  ==================================================================
  PID   AT        BT        CT        TAT       WT        RT
  ------------------------------------------------------------------
  P1    0         8         19        19        11        0
  P2    1         4         5         4         0         0
  P3    2         9         28        26        17        17
  P4    3         5         12        9         4         4
  P5    4         2         7         3         1         1
  ==================================================================
```

### Algorithm Comparison Table

```
  ╔═══════════════════╦═══════════╦═══════════╦═══════════╦══════════╗
  ║ Algorithm         ║   Avg WT  ║  Avg TAT  ║ CPU Util% ║ Thrput   ║
  ╠═══════════════════╬═══════════╬═══════════╬═══════════╬══════════╣
  ║ FCFS              ║     11.40 ║     17.00 ║    100.00 ║   0.1786 ║
  ║ SJF (NP)          ║      8.20 ║     13.80 ║    100.00 ║   0.1786 ║
  ║ SRTF              ║      6.60 ║     12.20 ║    100.00 ║   0.1786 ║
  ║ Priority (NP)     ║     10.60 ║     16.20 ║    100.00 ║   0.1786 ║
  ║ Priority (P)      ║      9.60 ║     15.20 ║    100.00 ║   0.1786 ║
  ║ Round Robin (TQ=2)║     13.00 ║     18.60 ║    100.00 ║   0.1786 ║
  ╚═══════════════════╩═══════════╩═══════════╩═══════════╩══════════╝

  Best Avg Waiting Time    → SRTF
  Best Avg Turnaround Time → SRTF
  Best CPU Utilization     → FCFS
```

---

## Class Design Overview

```
Scheduler (abstract base)
    ├── FCFS_Scheduler
    ├── SJF_Scheduler
    ├── SRTF_Scheduler
    ├── Priority_NP_Scheduler
    ├── Priority_P_Scheduler
    └── RoundRobin_Scheduler

Process          — stores all per-process data and computed metrics
GanttChart       — records and renders the execution timeline
Metrics          — calculates TAT/WT/RT and prints tables & summaries
```

---

## Learning Outcomes

By studying this project you will understand:
- How different scheduling policies affect waiting time and fairness
- Why SRTF gives optimal average waiting time (but has high overhead)
- Why Round Robin is preferred in interactive/time-sharing systems
- How preemption works and when it helps
- How to model OS concepts in clean OOP C++

---

## Author

Operating Systems Mini Project — C++ Console Application  
Demonstrates: OOP, STL, Algorithm Design, OS Scheduling Concepts
