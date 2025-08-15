// SafeQueue.h
#pragma once
#include <queue>
#include <mutex>
#include <condition_variable>
// A thread-safe queue for producer-consumer patterns.
template <typename T>
class SafeQueue {
public:
    void push(T value) {
        std::lock_guard<std::mutex> lock(m_mutex);
        m_queue.push(std::move(value));
        m_cond.notify_one(); // Notify one waiting consumer
    }
    // Tries to pop a value. Returns true on success, false if the queue is 
    // empty and has been shut down.
    bool try_pop(T& value) {
        std::unique_lock<std::mutex> lock(m_mutex);
        // Wait until the queue is not empty OR it has been shut down
        m_cond.wait(lock, [this] { return !m_queue.empty() || m_shutdown; });
        if (m_queue.empty() && m_shutdown) {
            return false; // Shutdown signaled, no more items
        }
        value = std::move(m_queue.front());
        m_queue.pop();
        return true;
    }
    // Shuts down the queue, notifying all waiting threads.
    void shutdown() {
        std::lock_guard<std::mutex> lock(m_mutex);
        m_shutdown = true;
        m_cond.notify_all(); // Wake up all waiting threads
    }
private:
    std::queue<T> m_queue;
    std::mutex m_mutex;
    std::condition_variable m_cond;
    bool m_shutdown = false;
};
