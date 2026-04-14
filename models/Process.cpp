#include "Process.h"
#include <iostream>
#include <iomanip>

// ============================================================
// Process.cpp — Implementation of the Process class
// ============================================================

// Default constructor
Process::Process()
    : pid(0), arrivalTime(0), burstTime(0), remainingTime(0), priority(0),
      completionTime(0), turnaroundTime(0), waitingTime(0), responseTime(0),
      started(false) {}

// Parameterized constructor
Process::Process(int pid, int arrivalTime, int burstTime, int priority)
    : pid(pid), arrivalTime(arrivalTime), burstTime(burstTime),
      remainingTime(burstTime), priority(priority),
      completionTime(0), turnaroundTime(0), waitingTime(0), responseTime(0),
      started(false) {}

// ---- Getters ----
int  Process::getPid()            const { return pid; }
int  Process::getArrivalTime()    const { return arrivalTime; }
int  Process::getBurstTime()      const { return burstTime; }
int  Process::getRemainingTime()  const { return remainingTime; }
int  Process::getPriority()       const { return priority; }
int  Process::getCompletionTime() const { return completionTime; }
int  Process::getTurnaroundTime() const { return turnaroundTime; }
int  Process::getWaitingTime()    const { return waitingTime; }
int  Process::getResponseTime()   const { return responseTime; }
bool Process::hasStarted()        const { return started; }

// ---- Setters ----
void Process::setRemainingTime(int t)   { remainingTime = t; }
void Process::setCompletionTime(int t)  { completionTime = t; }
void Process::setTurnaroundTime(int t)  { turnaroundTime = t; }
void Process::setWaitingTime(int t)     { waitingTime = t; }
void Process::setResponseTime(int t)    { responseTime = t; }
void Process::setStarted(bool s)        { started = s; }

// Reset computed metrics so process can be re-simulated
void Process::reset() {
    remainingTime  = burstTime;
    completionTime = 0;
    turnaroundTime = 0;
    waitingTime    = 0;
    responseTime   = 0;
    started        = false;
}

// Display basic process info (for input confirmation)
void Process::display() const {
    std::cout << std::setw(6) << "P" + std::to_string(pid)
              << std::setw(14) << arrivalTime
              << std::setw(12) << burstTime
              << std::setw(10) << priority
              << "\n";
}
