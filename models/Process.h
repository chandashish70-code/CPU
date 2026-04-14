#ifndef PROCESS_H
#define PROCESS_H

#include <string>

// ============================================================
// Process.h — Defines the Process class representing a CPU job
// ============================================================

class Process {
private:
    int pid;             // Process ID
    int arrivalTime;     // Time when process arrives in ready queue
    int burstTime;       // Total CPU time required
    int remainingTime;   // Remaining burst time (used in preemptive algorithms)
    int priority;        // Priority level (lower number = higher priority)

    // Computed metrics (filled after scheduling)
    int completionTime;  // Time when process finishes execution
    int turnaroundTime;  // CT - AT
    int waitingTime;     // TAT - BT
    int responseTime;    // First time process gets CPU - AT

    bool started;        // Flag: has the process received CPU at least once?

public:
    // ---- Constructors ----
    Process();
    Process(int pid, int arrivalTime, int burstTime, int priority = 0);

    // ---- Getters ----
    int getPid()            const;
    int getArrivalTime()    const;
    int getBurstTime()      const;
    int getRemainingTime()  const;
    int getPriority()       const;
    int getCompletionTime() const;
    int getTurnaroundTime() const;
    int getWaitingTime()    const;
    int getResponseTime()   const;
    bool hasStarted()       const;

    // ---- Setters ----
    void setRemainingTime(int t);
    void setCompletionTime(int t);
    void setTurnaroundTime(int t);
    void setWaitingTime(int t);
    void setResponseTime(int t);
    void setStarted(bool s);

    // ---- Utility ----
    void reset(); // Reset computed fields for re-simulation
    void display() const;
};

#endif // PROCESS_H
