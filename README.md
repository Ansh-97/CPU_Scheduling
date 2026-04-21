# CPU Scheduling Simulator

A small C++ project that simulates CPU scheduling algorithms using MinGW and Visual Studio Code.

## Supported Algorithms
- First Come First Serve (FCFS)
- Shortest Job First (SJF) - Non-preemptive
- Round Robin (RR)

## Features
- Accepts process details: ID, arrival time, burst time
- Accepts time quantum for Round Robin
- Displays a Gantt chart for each algorithm
- Computes waiting times, turnaround times, and averages
- Handles same arrival times, idle CPU time, and different burst times

## Build and Run

Open a terminal in `d:\CPU sheduling` and run:

```bash
g++ main.cpp -o cpu
cpu.exe
```

### VS Code Tasks

If you use Visual Studio Code, a task can be configured to build and run the project.

Press `Ctrl+Shift+B` to build the program.

To run the simulator from VS Code, open the command palette and choose `Tasks: Run Task`, then select `Run CPU Simulator`.

## Sample Input

```
Enter number of processes: 4
Process 1:
Process ID: 1
Arrival time: 0
Burst time: 5
Process 2:
Process ID: 2
Arrival time: 1
Burst time: 3
Process 3:
Process ID: 3
Arrival time: 2
Burst time: 8
Process 4:
Process ID: 4
Arrival time: 3
Burst time: 6
Enter time quantum for Round Robin: 3
```

## Expected Output

The program prints:
- FCFS schedule, waiting times, turnaround times, averages
- SJF schedule, waiting times, turnaround times, averages
- Round Robin schedule, waiting times, turnaround times, averages
- Algorithm explanations and time complexity notes

## Viva Explanation

- **FCFS**: Processes are executed in the order they arrive. It is simple but may cause a high average waiting time if a long process arrives first.
- **SJF (Non-preemptive)**: Among available processes, it selects the one with the smallest burst time. This reduces average waiting time, but can suffer from starvation if short tasks keep arriving.
- **Round Robin**: Each ready process executes for a fixed time quantum. If it does not finish, it returns to the queue. This is fair and responsive for time-sharing systems.

## Time Complexity
- FCFS: O(n log n) due to sorting by arrival time.
- SJF: O(n^2) in the implemented ready selection loop.
- RR: O(n * (total_burst / quantum)) as the queue cycles through processes.
