/*
 * CPU Scheduling Algorithm Simulator
 * Algorithms: FCFS, Shortest Job First (Non-Preemptive), Round Robin, Priority Scheduling
 * Features: Gantt Chart, Waiting Time, Turnaround Time, CPU Utilization
 */

#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <string>
#include <queue>
#include <climits>
#include <sstream>

using namespace std;

// ─────────────────────────────────────────────
//  Data Structures
// ─────────────────────────────────────────────

struct Process {
    int pid;
    int arrival;
    int burst;
    int priority;      // lower number = higher priority
    int remaining;     // used by RR
    int start_time;
    int finish_time;
    int waiting_time;
    int turnaround_time;
};

struct GanttEntry {
    int pid;           // -1 = CPU idle
    int start;
    int end;
};

// ─────────────────────────────────────────────
//  UI Helpers
// ─────────────────────────────────────────────

void printSeparator(char ch = '=', int len = 72) {
    cout << string(len, ch) << "\n";
}

void printHeader(const string& title) {
    printSeparator();
    int pad = (72 - (int)title.size()) / 2;
    cout << string(pad, ' ') << title << "\n";
    printSeparator();
}

void printGantt(const vector<GanttEntry>& gantt) {
    cout << "\n  Gantt Chart:\n";

    // Top border
    cout << "  ";
    for (auto& g : gantt) {
        int width = g.end - g.start;
        cout << "+" << string(width * 2, '-');
    }
    cout << "+\n";

    // Process labels
    cout << "  ";
    for (auto& g : gantt) {
        int width = g.end - g.start;
        string label = (g.pid == -1) ? "IDLE" : "P" + to_string(g.pid);
        int total = width * 2;
        int lpad = (total - (int)label.size()) / 2;
        int rpad = total - (int)label.size() - lpad;
        cout << "|" << string(lpad, ' ') << label << string(rpad, ' ');
    }
    cout << "|\n";

    // Bottom border
    cout << "  ";
    for (auto& g : gantt) {
        int width = g.end - g.start;
        cout << "+" << string(width * 2, '-');
    }
    cout << "+\n";

    // Time markers
    cout << "  ";
    int prev = -1;
    for (auto& g : gantt) {
        int width = g.end - g.start;
        string ts = to_string(g.start);
        if (g.start == prev) {
            // overlap — skip reprint but keep spacing
            cout << string(width * 2, ' ');
        } else {
            cout << ts << string(width * 2 - (int)ts.size(), ' ');
        }
        prev = g.start;
    }
    // Print last time
    if (!gantt.empty()) {
        cout << to_string(gantt.back().end);
    }
    cout << "\n";
}

void printResultsTable(const vector<Process>& procs) {
    cout << "\n";
    cout << "  " << left
         << setw(6)  << "PID"
         << setw(10) << "Arrival"
         << setw(8)  << "Burst"
         << setw(10) << "Priority"
         << setw(8)  << "Start"
         << setw(10) << "Finish"
         << setw(10) << "Waiting"
         << setw(14) << "Turnaround"
         << "\n";
    cout << "  " << string(74, '-') << "\n";

    double total_wt = 0, total_tat = 0;
    int total_burst = 0;

    for (auto& p : procs) {
        cout << "  " << left
             << setw(6)  << ("P" + to_string(p.pid))
             << setw(10) << p.arrival
             << setw(8)  << p.burst
             << setw(10) << p.priority
             << setw(8)  << p.start_time
             << setw(10) << p.finish_time
             << setw(10) << p.waiting_time
             << setw(14) << p.turnaround_time
             << "\n";
        total_wt  += p.waiting_time;
        total_tat += p.turnaround_time;
        total_burst += p.burst;
    }

    int n = (int)procs.size();
    int total_time = procs[0].finish_time;
    for (auto& p : procs) total_time = max(total_time, p.finish_time);
    int first_arrival = procs[0].arrival;
    for (auto& p : procs) { if (p.arrival < first_arrival) first_arrival = p.arrival; }
    double cpu_util = (double)total_burst / (total_time - first_arrival) * 100.0;

    cout << "\n";
    cout << "  Avg Waiting Time    : " << fixed << setprecision(2) << total_wt / n  << " ms\n";
    cout << "  Avg Turnaround Time : " << fixed << setprecision(2) << total_tat / n << " ms\n";
    cout << "  CPU Utilization     : " << fixed << setprecision(2) << cpu_util       << " %\n";
}

// ─────────────────────────────────────────────
//  Input
// ─────────────────────────────────────────────

vector<Process> getProcesses() {
    int n;
    cout << "\n  How many processes? ";
    while (!(cin >> n) || n < 1) {
        cout << "  Invalid. Enter a positive integer: ";
        cin.clear(); cin.ignore(1000, '\n');
    }

    vector<Process> procs(n);
    cout << "\n  Enter details for each process:\n";
    cout << "  (PID is auto-assigned 1.." << n << ")\n\n";

    for (int i = 0; i < n; i++) {
        procs[i].pid = i + 1;
        cout << "  -- Process P" << (i+1) << " --\n";

        cout << "     Arrival Time  : ";
        while (!(cin >> procs[i].arrival) || procs[i].arrival < 0) {
            cout << "     Invalid. Re-enter: ";
            cin.clear(); cin.ignore(1000, '\n');
        }

        cout << "     Burst Time    : ";
        while (!(cin >> procs[i].burst) || procs[i].burst < 1) {
            cout << "     Invalid (>= 1). Re-enter: ";
            cin.clear(); cin.ignore(1000, '\n');
        }

        cout << "     Priority (1=highest): ";
        while (!(cin >> procs[i].priority) || procs[i].priority < 1) {
            cout << "     Invalid (>= 1). Re-enter: ";
            cin.clear(); cin.ignore(1000, '\n');
        }

        procs[i].remaining    = procs[i].burst;
        procs[i].start_time   = -1;
        procs[i].finish_time  = 0;
        procs[i].waiting_time = 0;
        procs[i].turnaround_time = 0;
    }
    return procs;
}

// Reset mutable fields (keep arrival/burst/priority)
vector<Process> resetProcesses(const vector<Process>& src) {
    vector<Process> p = src;
    for (auto& x : p) {
        x.remaining       = x.burst;
        x.start_time      = -1;
        x.finish_time     = 0;
        x.waiting_time    = 0;
        x.turnaround_time = 0;
    }
    return p;
}

// ─────────────────────────────────────────────
//  Algorithm 1: FCFS
// ─────────────────────────────────────────────

void runFCFS(vector<Process> procs) {
    printHeader(" FCFS – First Come First Served ");

    sort(procs.begin(), procs.end(), [](const Process& a, const Process& b){
        return a.arrival < b.arrival || (a.arrival == b.arrival && a.pid < b.pid);
    });

    vector<GanttEntry> gantt;
    int time = 0;

    for (auto& p : procs) {
        if (time < p.arrival) {
            gantt.push_back({-1, time, p.arrival});
            time = p.arrival;
        }
        p.start_time      = time;
        gantt.push_back({p.pid, time, time + p.burst});
        time             += p.burst;
        p.finish_time     = time;
        p.turnaround_time = p.finish_time - p.arrival;
        p.waiting_time    = p.turnaround_time - p.burst;
    }

    printGantt(gantt);
    printResultsTable(procs);
}

// ─────────────────────────────────────────────
//  Algorithm 2: SJF (Non-Preemptive)
// ─────────────────────────────────────────────

void runSJF(vector<Process> procs) {
    printHeader(" SJF – Shortest Job First (Non-Preemptive) ");

    int n = (int)procs.size();
    vector<bool> done(n, false);
    vector<GanttEntry> gantt;
    int time = 0, completed = 0;

    while (completed < n) {
        // Find arrived, not-done process with shortest burst
        int idx = -1;
        for (int i = 0; i < n; i++) {
            if (!done[i] && procs[i].arrival <= time) {
                if (idx == -1 || procs[i].burst < procs[idx].burst ||
                    (procs[i].burst == procs[idx].burst && procs[i].arrival < procs[idx].arrival))
                    idx = i;
            }
        }
        if (idx == -1) {
            // CPU idle — jump to next arrival
            int next_arr = INT_MAX;
            for (int i = 0; i < n; i++) if (!done[i]) next_arr = min(next_arr, procs[i].arrival);
            gantt.push_back({-1, time, next_arr});
            time = next_arr;
            continue;
        }
        auto& p = procs[idx];
        p.start_time = time;
        gantt.push_back({p.pid, time, time + p.burst});
        time             += p.burst;
        p.finish_time     = time;
        p.turnaround_time = p.finish_time - p.arrival;
        p.waiting_time    = p.turnaround_time - p.burst;
        done[idx] = true;
        completed++;
    }

    printGantt(gantt);
    // Sort by PID for clean table
    sort(procs.begin(), procs.end(), [](const Process& a, const Process& b){ return a.pid < b.pid; });
    printResultsTable(procs);
}

// ─────────────────────────────────────────────
//  Algorithm 3: Round Robin
// ─────────────────────────────────────────────

void runRR(vector<Process> procs, int quantum) {
    string title = " Round Robin (Quantum = " + to_string(quantum) + ") ";
    printHeader(title);

    int n = (int)procs.size();
    // Sort by arrival for queue ordering
    sort(procs.begin(), procs.end(), [](const Process& a, const Process& b){
        return a.arrival < b.arrival || (a.arrival == b.arrival && a.pid < b.pid);
    });

    vector<GanttEntry> gantt;
    queue<int> readyQ;
    vector<bool> inQueue(n, false);
    int time = 0, completed = 0;

    // Enqueue processes arriving at time 0
    for (int i = 0; i < n; i++) {
        if (procs[i].arrival == 0) {
            readyQ.push(i);
            inQueue[i] = true;
        }
    }
    // If nothing at time 0, jump to first arrival
    if (readyQ.empty()) {
        time = procs[0].arrival;
        readyQ.push(0);
        inQueue[0] = true;
    }

    while (completed < n) {
        if (readyQ.empty()) {
            // Find next arriving process
            int next_arr = INT_MAX;
            for (int i = 0; i < n; i++) {
                if (procs[i].remaining > 0 && procs[i].arrival > time)
                    next_arr = min(next_arr, procs[i].arrival);
            }
            gantt.push_back({-1, time, next_arr});
            time = next_arr;
            for (int i = 0; i < n; i++) {
                if (procs[i].arrival <= time && procs[i].remaining > 0 && !inQueue[i]) {
                    readyQ.push(i);
                    inQueue[i] = true;
                }
            }
            continue;
        }

        int idx = readyQ.front(); readyQ.pop();
        auto& p = procs[idx];

        if (p.start_time == -1) p.start_time = time;

        int run = min(quantum, p.remaining);
        gantt.push_back({p.pid, time, time + run});
        time        += run;
        p.remaining -= run;

        // Enqueue newly arrived processes
        for (int i = 0; i < n; i++) {
            if (procs[i].arrival <= time && procs[i].remaining > 0 && !inQueue[i]) {
                readyQ.push(i);
                inQueue[i] = true;
            }
        }

        if (p.remaining == 0) {
            p.finish_time     = time;
            p.turnaround_time = p.finish_time - p.arrival;
            p.waiting_time    = p.turnaround_time - p.burst;
            completed++;
        } else {
            readyQ.push(idx);
        }
    }

    printGantt(gantt);
    sort(procs.begin(), procs.end(), [](const Process& a, const Process& b){ return a.pid < b.pid; });
    printResultsTable(procs);
}

// ─────────────────────────────────────────────
//  Algorithm 4: Priority Scheduling (Non-Preemptive)
// ─────────────────────────────────────────────

void runPriority(vector<Process> procs) {
    printHeader(" Priority Scheduling (Non-Preemptive, 1 = Highest) ");

    int n = (int)procs.size();
    vector<bool> done(n, false);
    vector<GanttEntry> gantt;
    int time = 0, completed = 0;

    while (completed < n) {
        int idx = -1;
        for (int i = 0; i < n; i++) {
            if (!done[i] && procs[i].arrival <= time) {
                if (idx == -1 || procs[i].priority < procs[idx].priority ||
                    (procs[i].priority == procs[idx].priority && procs[i].arrival < procs[idx].arrival))
                    idx = i;
            }
        }
        if (idx == -1) {
            int next_arr = INT_MAX;
            for (int i = 0; i < n; i++) if (!done[i]) next_arr = min(next_arr, procs[i].arrival);
            gantt.push_back({-1, time, next_arr});
            time = next_arr;
            continue;
        }
        auto& p = procs[idx];
        p.start_time = time;
        gantt.push_back({p.pid, time, time + p.burst});
        time             += p.burst;
        p.finish_time     = time;
        p.turnaround_time = p.finish_time - p.arrival;
        p.waiting_time    = p.turnaround_time - p.burst;
        done[idx] = true;
        completed++;
    }

    printGantt(gantt);
    sort(procs.begin(), procs.end(), [](const Process& a, const Process& b){ return a.pid < b.pid; });
    printResultsTable(procs);
}

// ─────────────────────────────────────────────
//  Main Menu
// ─────────────────────────────────────────────

void showMenu() {
    cout << "\n";
    printSeparator('-');
    cout << "  SELECT ALGORITHM\n";
    printSeparator('-');
    cout << "  1. FCFS – First Come First Served\n";
    cout << "  2. SJF  – Shortest Job First (Non-Preemptive)\n";
    cout << "  3. RR   – Round Robin\n";
    cout << "  4. PS   – Priority Scheduling (Non-Preemptive)\n";
    cout << "  5. Run ALL algorithms\n";
    cout << "  6. Re-enter processes\n";
    cout << "  0. Exit\n";
    printSeparator('-');
    cout << "  Choice: ";
}

int main() {
    printSeparator('*');
    cout << "  *" << string(70, ' ') << "*\n";
    cout << "  *" << "        CPU SCHEDULING ALGORITHM SIMULATOR  –  C++ 2025        " << "       *\n";
    cout << "  *" << string(70, ' ') << "*\n";
    printSeparator('*');
    cout << "  Algorithms : FCFS | SJF | Round Robin | Priority Scheduling\n";
    cout << "  Metrics    : Waiting Time | Turnaround Time | CPU Utilization\n";
    printSeparator('*');

    vector<Process> original = getProcesses();

    int choice;
    while (true) {
        showMenu();
        if (!(cin >> choice)) {
            cin.clear(); cin.ignore(1000, '\n');
            continue;
        }

        if (choice == 0) {
            cout << "\n  Goodbye!\n\n";
            break;
        }

        switch (choice) {
            case 1:
                runFCFS(resetProcesses(original));
                break;

            case 2:
                runSJF(resetProcesses(original));
                break;

            case 3: {
                int q;
                cout << "\n  Enter time quantum: ";
                while (!(cin >> q) || q < 1) {
                    cout << "  Invalid (>= 1). Re-enter: ";
                    cin.clear(); cin.ignore(1000, '\n');
                }
                runRR(resetProcesses(original), q);
                break;
            }

            case 4:
                runPriority(resetProcesses(original));
                break;

            case 5: {
                int q;
                cout << "\n  Enter time quantum for Round Robin: ";
                while (!(cin >> q) || q < 1) {
                    cout << "  Invalid (>= 1). Re-enter: ";
                    cin.clear(); cin.ignore(1000, '\n');
                }
                runFCFS(resetProcesses(original));
                runSJF(resetProcesses(original));
                runRR(resetProcesses(original), q);
                runPriority(resetProcesses(original));

                cout << "\n";
                printSeparator('=');
                cout << "  COMPARISON SUMMARY\n";
                printSeparator('=');
                cout << "  All four algorithms simulated above.\n";
                cout << "  Compare Avg Waiting/Turnaround/CPU Utilization values.\n";
                printSeparator('=');
                break;
            }

            case 6:
                original = getProcesses();
                break;

            default:
                cout << "  Invalid choice. Try again.\n";
        }
    }

    return 0;
}
