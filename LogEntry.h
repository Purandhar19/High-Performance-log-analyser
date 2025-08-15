// LogEntry.h
#pragma once
#include <string>
#include <ctime>

// A simple structure to hold parsed log data.
struct LogEntry {
    std::time_t timestamp;
    std::string level;
    std::string message;
};
