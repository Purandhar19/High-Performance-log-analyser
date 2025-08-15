#include <iostream>
#include <thread>
#include <chrono> // <-- ADD THIS
#include "AnalysisEngine.h"

int main(int argc, char* argv[]) {
    if (argc < 2 || argc > 3) { // Allow an optional second argument
        std::cerr << "Usage: " << argv[0] << " <path_to_log_file> [num_threads]" << std::endl;
        return 1;
    }

    std::string logFile = argv[1];
    int numThreads;

    if (argc == 3) {
        numThreads = std::stoi(argv[21]);
    } else {
        numThreads = std::thread::hardware_concurrency();
    }
    
    std::cout << "Starting analysis of " << logFile << " with " << numThreads << " consumer threads..." << std::endl;
    
    AnalysisEngine engine(logFile, numThreads);

    // --- Start Timer ---
    auto start_time = std::chrono::high_resolution_clock::now();

    engine.run();

    // --- Stop Timer and Calculate Duration ---
    auto end_time = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time);

    engine.printResults();
    
    std::cout << "\nTotal analysis time: " << duration.count() << " ms\n"; // Print the time

    return 0;
}
