# CPU Scheduling Simulator

C++ console project comparing:
- First Come, First Served (FCFS)
- Priority Scheduling (Non-Preemptive)

## Features
- Reads processes from `processes.txt`
- Displays a Gantt chart for each algorithm
- Calculates Waiting Time, Turnaround Time, and Response Time
- Displays average metrics and compares both algorithms
- Handles CPU idle time

## Input format
`PID ArrivalTime BurstTime Priority`

A smaller priority number means a higher priority. For ties, earlier arrival wins, then original file order.

## Compile
```bash
g++ -std=c++11 -Wall -Wextra -o scheduler main.cpp
```

## Run
Keep `processes.txt` in the program's working directory, then run `scheduler` (or `scheduler.exe` on Windows).

## Files
- `main.cpp` - source code
- `processes.txt` - sample input
- `.gitignore` - excludes generated and IDE files
