// TaskScheduler.hpp

#ifndef __TASK_SCHEDULER__
#define __TASK_SCHEDULER__

#include <cstdint>
#include <type_traits>
#include <optional>
#include <vector>
#include <iostream>
#include <unordered_map>

typedef int task_id_t;
typedef int64_t timestamp_t;

class TaskScheduler {
private:
    struct Task {
        task_id_t id;
        int priority;
        timestamp_t timestamp;
    };

    std::vector<Task> tasks;
    std::unordered_map<task_id_t, size_t> taskIndexMap;

    bool doPriorThan(Task subject, Task object);

    void swapTasksById(task_id_t a, task_id_t b);

    void swapTasksByIdx(size_t aIdx, size_t bIdx);

    void addHeap(Task task);

    bool removeHeap(task_id_t taskId);

public:
    TaskScheduler() {
        tasks.push_back({-1, -1});
    }

    void addTask(int id, int priority, int timestamp);

    bool cancelTask(int id);

    bool updatePriority(int id, int newPriority);

    std::optional<int> executeNext();
};

#endif
