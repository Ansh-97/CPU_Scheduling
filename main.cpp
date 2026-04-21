#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <iomanip>
#include <limits>

using namespace std;

struct Process {
    int id;
    int arrival;
    int burst;
    int remaining;
    int completion;
    int waiting;
    int turnaround;
};

// Print the Gantt chart using a fixed-width format.
void printGanttChart(const vector<pair<string, int>>& chart) {
    const int segmentWidth = 10;
    cout << "\nGantt Chart:\n";
    cout << string(5 + chart.size() * segmentWidth, '-') << "\n";
    cout << "|";
    for (const auto& segment : chart) {
        cout << setw(segmentWidth - 1) << right << segment.first << "|";
    }
    cout << "\n";
    cout << string(5 + chart.size() * segmentWidth, '-') << "\n";

    int time = 0;
    cout << setw(4) << right << time;
    for (const auto& segment : chart) {
        time += segment.second;
        cout << setw(segmentWidth) << right << time;
    }
    cout << "\n";
}

// Print the results table for each process.
void printTable(const vector<Process>& procs) {
    cout << left << setw(10) << "Process"
         << setw(12) << "Arrival"
         << setw(12) << "Burst"
         << setw(12) << "Waiting"
         << setw(15) << "Turnaround"
         << "\n";
    cout << string(61, '-') << "\n";

    double totalWaiting = 0;
    double totalTurnaround = 0;

    for (const auto& p : procs) {
        cout << left << setw(10) << p.id
             << setw(12) << p.arrival
             << setw(12) << p.burst
             << setw(12) << p.waiting
             << setw(15) << p.turnaround
             << "\n";
        totalWaiting += p.waiting;
        totalTurnaround += p.turnaround;
    }

    int n = procs.size();
    cout << "\n";
    cout << fixed << setprecision(2);
    cout << "Average Waiting Time    : " << totalWaiting / n << "\n";
    cout << "Average Turnaround Time : " << totalTurnaround / n << "\n";
    cout << resetiosflags(ios::fixed);
}

// Compare processes by arrival time, then by ID for deterministic scheduling.
bool compareByArrivalThenId(const Process& a, const Process& b) {
    if (a.arrival != b.arrival) return a.arrival < b.arrival;
    return a.id < b.id;
}

// First Come First Serve scheduling.
void fcfs(vector<Process> procs) {
    cout << "============================ FCFS Scheduling ============================\n";
    sort(procs.begin(), procs.end(), compareByArrivalThenId);

    int currentTime = 0;
    vector<pair<string, int>> gantt;

    for (auto& p : procs) {
        if (currentTime < p.arrival) {
            gantt.push_back({"IDLE", p.arrival - currentTime});
            currentTime = p.arrival;
        }
        p.waiting = currentTime - p.arrival;
        p.turnaround = p.waiting + p.burst;
        currentTime += p.burst;
        gantt.push_back({"P" + to_string(p.id), p.burst});
    }

    printGanttChart(gantt);
    printTable(procs);
}

// Shortest Job First (non-preemptive) scheduling.
void sjf(vector<Process> procs) {
    cout << "============================ SJF Scheduling ============================\n";
    int n = procs.size();
    int completed = 0;
    int currentTime = 0;
    vector<bool> finished(n, false);
    vector<pair<string, int>> gantt;

    while (completed < n) {
        int idx = -1;
        for (int i = 0; i < n; ++i) {
            if (!finished[i] && procs[i].arrival <= currentTime) {
                if (idx == -1 ||
                    procs[i].burst < procs[idx].burst ||
                    (procs[i].burst == procs[idx].burst && procs[i].arrival < procs[idx].arrival) ||
                    (procs[i].burst == procs[idx].burst && procs[i].arrival == procs[idx].arrival && procs[i].id < procs[idx].id)) {
                    idx = i;
                }
            }
        }

        if (idx == -1) {
            int nextArrival = numeric_limits<int>::max();
            for (int i = 0; i < n; ++i) {
                if (!finished[i]) nextArrival = min(nextArrival, procs[i].arrival);
            }
            gantt.push_back({"IDLE", nextArrival - currentTime});
            currentTime = nextArrival;
            continue;
        }

        procs[idx].waiting = currentTime - procs[idx].arrival;
        procs[idx].turnaround = procs[idx].waiting + procs[idx].burst;
        currentTime += procs[idx].burst;
        procs[idx].completion = currentTime;
        finished[idx] = true;
        completed++;
        gantt.push_back({"P" + to_string(procs[idx].id), procs[idx].burst});
    }

    printGanttChart(gantt);
    printTable(procs);
}

// Round Robin scheduling with a circular ready queue.
void roundRobin(vector<Process> procs, int quantum) {
    cout << "========================= Round Robin Scheduling =========================\n";
    int n = procs.size();
    int currentTime = 0;
    int completed = 0;
    vector<pair<string, int>> gantt;
    queue<int> readyQueue;
    vector<bool> inQueue(n, false);

    for (auto& p : procs) {
        p.remaining = p.burst;
        p.waiting = 0;
        p.turnaround = 0;
    }

    int nextIndex = 0;
    sort(procs.begin(), procs.end(), compareByArrivalThenId);

    while (completed < n) {
        while (nextIndex < n && procs[nextIndex].arrival <= currentTime) {
            readyQueue.push(nextIndex);
            inQueue[nextIndex] = true;
            nextIndex++;
        }

        if (readyQueue.empty()) {
            if (nextIndex < n) {
                int idleTime = procs[nextIndex].arrival - currentTime;
                gantt.push_back({"IDLE", idleTime});
                currentTime = procs[nextIndex].arrival;
                continue;
            }
            break;
        }

        int idx = readyQueue.front();
        readyQueue.pop();
        inQueue[idx] = false;

        int execution = min(quantum, procs[idx].remaining);
        gantt.push_back({"P" + to_string(procs[idx].id), execution});
        currentTime += execution;
        procs[idx].remaining -= execution;

        while (nextIndex < n && procs[nextIndex].arrival <= currentTime) {
            readyQueue.push(nextIndex);
            inQueue[nextIndex] = true;
            nextIndex++;
        }

        if (procs[idx].remaining == 0) {
            completed++;
            procs[idx].completion = currentTime;
            procs[idx].turnaround = procs[idx].completion - procs[idx].arrival;
            procs[idx].waiting = procs[idx].turnaround - procs[idx].burst;
        } else {
            if (!inQueue[idx]) {
                readyQueue.push(idx);
                inQueue[idx] = true;
            }
        }
    }

    printGanttChart(gantt);
    printTable(procs);
}

int main() {
    cout << "CPU Scheduling Simulator\n";
    cout << "========================\n";

    int n;
    cout << "Enter number of processes: ";
    cin >> n;
    while (n <= 0) {
        cout << "Number of processes must be greater than 0. Try again: ";
        cin >> n;
    }

    vector<Process> processes;
    processes.reserve(n);

    for (int i = 0; i < n; ++i) {
        Process p;
        cout << "\nProcess " << i + 1 << ":\n";
        cout << "  Process ID: ";
        cin >> p.id;
        cout << "  Arrival time: ";
        cin >> p.arrival;
        cout << "  Burst time: ";
        cin >> p.burst;
        p.remaining = p.burst;
        p.completion = 0;
        p.waiting = 0;
        p.turnaround = 0;
        processes.push_back(p);
    }

    int quantum;
    cout << "\nEnter time quantum for Round Robin: ";
    cin >> quantum;
    while (quantum <= 0) {
        cout << "Time quantum must be greater than 0. Try again: ";
        cin >> quantum;
    }

    cout << "\n";
    fcfs(processes);
    cout << "\n";
    sjf(processes);
    cout << "\n";
    roundRobin(processes, quantum);

    cout << "\n=================== Algorithm Notes and Time Complexity ===================\n";
    cout << "FCFS: First Come First Serve schedules processes in arrival order.\n";
    cout << "      Time Complexity: O(n log n) due to sorting on arrival time.\n";
    cout << "SJF: Shortest Job First selects the ready process with the smallest burst time.\n";
    cout << "     This implementation is non-preemptive and handles idle CPU periods.\n";
    cout << "      Time Complexity: O(n^2) in the worst case for ready selection.\n";
    cout << "RR: Round Robin gives each ready process a time quantum in a rotating queue.\n";
    cout << "      Time Complexity: O(n * (total_burst / quantum)).\n";

    cout << "\nSample test case:\n";
    cout << "Number of processes: 4\n";
    cout << "Processes: (ID, Arrival, Burst) = (1, 0, 5), (2, 1, 3), (3, 2, 8), (4, 3, 6)\n";
    cout << "Time Quantum: 3\n";
    cout << "\nExpected behaviour: The simulator prints a Gantt chart, waiting/turnaround time, and averages for each algorithm.\n";

    return 0;
}