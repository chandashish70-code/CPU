#include "Metrics.h"
#include <iostream>
#include <iomanip>
#include <numeric>
#include <algorithm>

// ============================================================
// Metrics.cpp — Calculates scheduling performance metrics
// ============================================================

// Calculate TAT = CT - AT, WT = TAT - BT for every process
void Metrics::calculate(std::vector<Process>& processes) {
    for (auto& p : processes) {
        int tat = p.getCompletionTime() - p.getArrivalTime();
        int wt  = tat - p.getBurstTime();
        p.setTurnaroundTime(tat);
        p.setWaitingTime(wt < 0 ? 0 : wt);
    }
}

// Print formatted per-process metrics table
void Metrics::printTable(const std::vector<Process>& processes) {
    std::cout << "\n";
    std::cout << "  " << std::string(66, '=') << "\n";
    std::cout << "  " << std::setw(6)  << "PID"
              << std::setw(10) << "AT"
              << std::setw(10) << "BT"
              << std::setw(10) << "CT"
              << std::setw(10) << "TAT"
              << std::setw(10) << "WT"
              << std::setw(10) << "RT"
              << "\n";
    std::cout << "  " << std::string(66, '-') << "\n";

    for (const auto& p : processes) {
        std::cout << "  " << std::setw(6)  << "P" + std::to_string(p.getPid())
                  << std::setw(10) << p.getArrivalTime()
                  << std::setw(10) << p.getBurstTime()
                  << std::setw(10) << p.getCompletionTime()
                  << std::setw(10) << p.getTurnaroundTime()
                  << std::setw(10) << p.getWaitingTime()
                  << std::setw(10) << p.getResponseTime()
                  << "\n";
    }
    std::cout << "  " << std::string(66, '=') << "\n";
}

// Compute summary statistics
MetricsSummary Metrics::getSummary(const std::vector<Process>& processes,
                                   const GanttChart& chart) {
    MetricsSummary ms{};
    if (processes.empty()) return ms;

    double totalWT = 0, totalTAT = 0, totalRT = 0;
    for (const auto& p : processes) {
        totalWT  += p.getWaitingTime();
        totalTAT += p.getTurnaroundTime();
        totalRT  += p.getResponseTime();
    }

    int n = (int)processes.size();
    ms.avgWaitingTime    = totalWT  / n;
    ms.avgTurnaroundTime = totalTAT / n;
    ms.avgResponseTime   = totalRT  / n;

    // CPU utilization: total busy time / span of execution
    const auto& slots = chart.getSlots();
    int busyTime  = 0;
    int totalSpan = 0;
    if (!slots.empty()) {
        totalSpan = slots.back().endTime - slots.front().startTime;
        for (const auto& s : slots) {
            if (s.pid != -1) busyTime += (s.endTime - s.startTime);
        }
    }
    ms.cpuUtilization = (totalSpan > 0) ? (100.0 * busyTime / totalSpan) : 0.0;

    // Throughput: processes completed per unit time
    ms.throughput = (totalSpan > 0) ? (1.0 * n / totalSpan) : 0.0;

    return ms;
}

// Print summary statistics
void Metrics::printSummary(const MetricsSummary& summary) {
    std::cout << "\n";
    std::cout << "  Average Waiting Time    : " << std::fixed << std::setprecision(2)
              << summary.avgWaitingTime << "\n";
    std::cout << "  Average Turnaround Time : " << std::fixed << std::setprecision(2)
              << summary.avgTurnaroundTime << "\n";
    std::cout << "  Average Response Time   : " << std::fixed << std::setprecision(2)
              << summary.avgResponseTime << "\n";
    std::cout << "  CPU Utilization         : " << std::fixed << std::setprecision(2)
              << summary.cpuUtilization << "%\n";
    std::cout << "  Throughput              : " << std::fixed << std::setprecision(4)
              << summary.throughput << " processes/unit\n";
}
