// AnalysisEngine.h
#pragma once
#include <string>
#include <vector>
#include <map>
#include <thread>
#include "LogEntry.h"
#include "SafeQueue.h"

class AnalysisEngine {
public:
    AnalysisEngine(std::string logFilePath, int consumerCount);
    void run();
    void printResults() const;
private:
    void producer_task();
    void consumer_task();
    std::string m_logFilePath;
    int m_consumerCount;
    SafeQueue<LogEntry> m_queue;
    std::map<std::string, int> m_logLevelCounts;
    std::mutex m_resultsMutex;
};
