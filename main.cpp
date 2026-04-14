#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <fstream>
#include <limits>
#include <algorithm>
using namespace std;

#include "models/Process.h"
#include "utils/GanttChart.h"
#include "utils/Metrics.h"
#include "schedulers/Scheduler.h"
#include "schedulers/FCFS.cpp"
#include "schedulers/SJF.cpp"
#include "schedulers/SRTF.cpp"
#include "schedulers/Priority.cpp"
#include "schedulers/RoundRobin.cpp"

void clearBuffer() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void printBanner() {
    cout << "\nCPU SCHEDULING ALGORITHM VISUALIZER\n";
    cout << "====================================\n\n";
}

void printMenu() {
    cout << "\nMAIN MENU\n";
    cout << "1. Enter Processes Manually\n";
    cout << "2. Load Predefined Test Dataset\n";
    cout << "3. Load From File (input/sample.txt)\n";
    cout << "4. Display Current Processes\n";
    cout << "5. Run a Scheduling Algorithm\n";
    cout << "6. Compare All Algorithms\n";
    cout << "7. Clear Processes\n";
    cout << "0. Exit\n";
    cout << "\nEnter choice: ";
}

void printAlgorithmMenu() {
    cout << "\nSELECT ALGORITHM\n";
    cout << "1. FCFS  (First Come First Serve)\n";
    cout << "2. SJF   (Shortest Job First, NP)\n";
    cout << "3. SRTF  (Shortest Remaining Time)\n";
    cout << "4. Priority (Non-Preemptive)\n";
    cout << "5. Priority (Preemptive)\n";
    cout << "6. Round Robin (configurable quantum)\n";
    cout << "\nEnter choice: ";
}

vector<Process> inputProcesses() {
    vector<Process> procs;
    int n;

    cout << "\n  How many processes? ";
    cin >> n;
    if (n <= 0) return procs;

    bool needPriority = false;
    cout << "  Do processes have priority values? (1=Yes, 0=No): ";
    cin >> needPriority;

    cout << "\n";
    for (int i = 1; i <= n; ++i) {
        int at, bt, pri = 0;
        cout << "  Process P" << i << ":\n";
        cout << "    Arrival Time  : "; cin >> at;
        cout << "    Burst Time    : "; cin >> bt;
        if (needPriority) {
            cout << "    Priority (lower = higher priority): "; cin >> pri;
        }
        procs.emplace_back(i, at, bt, pri);
        cout << "\n";
    }
    return procs;
}

vector<Process> loadTestDataset() {
    cout << "\n  [INFO] Loading predefined dataset...\n";
    // Classic OS textbook example
    return {
        Process(1, 0, 8, 3),
        Process(2, 1, 4, 1),
        Process(3, 2, 9, 4),
        Process(4, 3, 5, 2),
        Process(5, 4, 2, 5),
    };
}

vector<Process> loadFromFile(const string& filename) {
    vector<Process> procs;
    ifstream fin(filename);
    if (!fin.is_open()) {
        cout << "  [ERROR] Cannot open file: " << filename << "\n";
        return procs;
    }

    int pid, at, bt, pri;
    while (fin >> pid >> at >> bt >> pri) {
        procs.emplace_back(pid, at, bt, pri);
    }

    cout << "  [INFO] Loaded " << procs.size()
              << " processes from " << filename << "\n";
    return procs;
}

void displayProcesses(const vector<Process>& procs) {
    if (procs.empty()) {
        cout << "\n  [!] No processes loaded. Please enter or load processes first.\n";
        return;
    }

    cout << "\nCurrent Processes:\n";
    cout << "PID    Arrival Time  Burst Time  Priority\n";
    cout << "------ ------------- ----------- ---------\n";

    for (const auto& p : procs) p.display();

    cout << "\nTotal processes: " << procs.size() << "\n";
}

void runAlgorithm(const vector<Process>& procs) {
    if (procs.empty()) {
        cout << "\n  [!] No processes loaded.\n";
        return;
    }

    printAlgorithmMenu();
    int choice;
    cin >> choice;

    switch (choice) {
        case 1: {
            FCFS_Scheduler s;
            s.loadProcesses(procs);
            s.run("First Come First Serve (FCFS)");
            break;
        }
        case 2: {
            SJF_Scheduler s;
            s.loadProcesses(procs);
            s.run("Shortest Job First — Non-Preemptive (SJF)");
            break;
        }
        case 3: {
            SRTF_Scheduler s;
            s.loadProcesses(procs);
            s.run("Shortest Remaining Time First (SRTF)");
            break;
        }
        case 4: {
            Priority_NP_Scheduler s;
            s.loadProcesses(procs);
            s.run("Priority Scheduling — Non-Preemptive");
            break;
        }
        case 5: {
            Priority_P_Scheduler s;
            s.loadProcesses(procs);
            s.run("Priority Scheduling — Preemptive");
            break;
        }
        case 6: {
            int tq;
            cout << "\n  Enter Time Quantum: ";
            cin >> tq;
            RoundRobin_Scheduler s(tq);
            s.loadProcesses(procs);
            s.run("Round Robin (TQ=" + to_string(tq) + ")");
            break;
        }
        default:
            cout << "  [!] Invalid choice.\n";
    }
}

void compareAlgorithms(const vector<Process>& procs) {
    if (procs.empty()) {
        cout << "\n  [!] No processes loaded.\n";
        return;
    }

    int tq;
    cout << "\n  Enter Time Quantum for Round Robin: ";
    cin >> tq;

    struct Row {
        string name;
        MetricsSummary ms;
    };

    auto getResult = [&](Scheduler& s, const string& name) -> Row {
        s.loadProcesses(procs);
        s.runScheduling();
        Metrics::calculate(s.getProcesses());
        return { name, Metrics::getSummary(s.getProcesses(), s.getGanttChart()) };
    };

    FCFS_Scheduler      fcfs;
    SJF_Scheduler       sjf;
    SRTF_Scheduler      srtf;
    Priority_NP_Scheduler pnp;
    Priority_P_Scheduler  pp;
    RoundRobin_Scheduler  rr(tq);

    vector<Row> rows = {
        getResult(fcfs, "FCFS"),
        getResult(sjf,  "SJF (NP)"),
        getResult(srtf, "SRTF"),
        getResult(pnp,  "Priority (NP)"),
        getResult(pp,   "Priority (P)"),
        getResult(rr,   "Round Robin (TQ=" + to_string(tq) + ")"),
    };

    cout << "\nALGORITHM COMPARISON TABLE\n";
    cout << "Algorithm         | Avg WT | Avg TAT | CPU Util% | Thrput\n";
    cout << "------------------+--------+---------+-----------+--------\n";

    for (const auto& r : rows) {
        cout << left  << setw(17) << r.name
                  << " | " << right << setw(6)  << fixed << setprecision(2) << r.ms.avgWaitingTime
                  << " | " << setw(7)  << r.ms.avgTurnaroundTime
                  << " | " << setw(9)  << r.ms.cpuUtilization
                  << " | " << setw(6)  << setprecision(4) << r.ms.throughput
                  << "\n";
    }

    cout << "\n";

    auto best = min_element(rows.begin(), rows.end(),
        [](const Row& a, const Row& b) { return a.ms.avgWaitingTime < b.ms.avgWaitingTime; });
    cout << "  Best Avg Waiting Time    → " << best->name << "\n";

    best = min_element(rows.begin(), rows.end(),
        [](const Row& a, const Row& b) { return a.ms.avgTurnaroundTime < b.ms.avgTurnaroundTime; });
    cout << "  Best Avg Turnaround Time → " << best->name << "\n";

    best = max_element(rows.begin(), rows.end(),
        [](const Row& a, const Row& b) { return a.ms.cpuUtilization < b.ms.cpuUtilization; });
    cout << "  Best CPU Utilization     → " << best->name << "\n\n";
}

int main() {
    vector<Process> processes;
    int choice;

    printBanner();

    while (true) {
        printMenu();
        cin >> choice;

        switch (choice) {
            case 1:
                processes = inputProcesses();
                if (!processes.empty())
                    cout << "\n  [OK] " << processes.size() << " processes loaded.\n";
                break;

            case 2:
                processes = loadTestDataset();
                displayProcesses(processes);
                break;

            case 3:
                processes = loadFromFile("input/sample_input.txt");
                if (!processes.empty()) displayProcesses(processes);
                break;

            case 4:
                displayProcesses(processes);
                break;

            case 5:
                runAlgorithm(processes);
                break;

            case 6:
                compareAlgorithms(processes);
                break;

            case 7:
                processes.clear();
                cout << "\n  [OK] Process list cleared.\n";
                break;

            case 0:
                cout << "\n Thanks for using CPU Scheduler Visualizer.\n\n";
                return 0;

            default:
                cout << "\n  [!] Invalid option. Please try again.\n";
        }
    }
}
