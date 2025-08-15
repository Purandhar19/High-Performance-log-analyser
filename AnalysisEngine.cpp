// AnalysisEngine.cpp
#include "AnalysisEngine.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
AnalysisEngine::AnalysisEngine(std::string logFilePath, int consumerCount)
    : m_logFilePath(std::move(logFilePath)), m_consumerCount(consumerCount) {}
// Producer: Reads log file and pushes entries into the safe queue
void AnalysisEngine::producer_task() {
    std::ifstream logFile(m_logFilePath);
    if (!logFile.is_open()) {
        std::cerr << "Error: Could not open log file " << m_logFilePath << std::endl;
        m_queue.shutdown(); // Ensure consumers don't wait forever
        return;
    }
    std::string line;
    while (std::getline(logFile, line)) {
        // Simple parsing: assumes "LEVEL: Message" format
        // A real-world scenario would use regex or more robust parsing.
        std::istringstream iss(line);
        std::string level;
        std::getline(iss, level, ':');
        
        if (!level.empty()) {
            LogEntry entry;
            entry.level = level;
            // The rest of the line is the message
            std::getline(iss, entry.message); 
            m_queue.push(entry);
        }
    }
    
    // Signal that production is finished
    m_queue.shutdown();
}
// Consumer: Pops entries from queue and processes them
void AnalysisEngine::consumer_task() {
    LogEntry entry;
    while (m_queue.try_pop(entry)) {
        // This is the "analysis" part. We just count log levels.
        std::lock_guard<std::mutex> lock(m_resultsMutex);
        m_logLevelCounts[entry.level]++;
    }
}
void AnalysisEngine::run() {
    // 1. Start the producer thread
    std::thread producer(&AnalysisEngine::producer_task, this);
    // 2. Start consumer threads
    std::vector<std::thread> consumers;
    for (int i = 0; i < m_consumerCount; ++i) {
        consumers.emplace_back(&AnalysisEngine::consumer_task, this);
    }
    // 3. Wait for all threads to complete (Join)
    producer.join();
    for (auto& consumer : consumers) {
        consumer.join();
    }
}
void AnalysisEngine::printResults() const {
    std::cout << "\n--- Log Analysis Results ---\n";
    for (const auto& pair : m_logLevelCounts) {
        std::cout << pair.first << ": " << pair.second << " entries\n";
    }
    std::cout << "--------------------------\n";
}
