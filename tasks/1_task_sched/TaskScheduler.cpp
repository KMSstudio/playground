// TaskScheduler.cpp

#include "TaskScheduler.hpp"

bool TaskScheduler::doPriorThan(Task subject, Task object) {
    if (subject.priority != object.priority) { return subject.priority > object.priority; }
    if (subject.timestamp != object.timestamp) { return subject.timestamp < object.timestamp; }
    return subject.id < object.id;
}

void TaskScheduler::swapTasksById(task_id_t a, task_id_t b) {
    size_t aIdx = taskIndexMap[a], bIdx = taskIndexMap[b];
    Task tmp = tasks[aIdx]; tasks[aIdx] = tasks[bIdx]; tasks[bIdx] = tmp;
    taskIndexMap[a] = bIdx; taskIndexMap[b] = aIdx;
}

void TaskScheduler::swapTasksByIdx(size_t aIdx, size_t bIdx) {
    task_id_t a = tasks[aIdx].id, b = tasks[bIdx].id;
    Task tmp = tasks[aIdx]; tasks[aIdx] = tasks[bIdx]; tasks[bIdx] = tmp;
    taskIndexMap[a] = bIdx; taskIndexMap[b] = aIdx;
}

void TaskScheduler::addHeap(Task task) {
    if (taskIndexMap.find(task.id) != taskIndexMap.end()) { throw std::invalid_argument("Task already exists"); }
    tasks.push_back(task);
    size_t curIdx = tasks.size() - 1;
    taskIndexMap[task.id] = curIdx;
    for (; curIdx != 1 && doPriorThan(tasks[curIdx], tasks[curIdx/2]); curIdx /= 2) {
        swapTasksByIdx(curIdx, curIdx / 2);
    }
}

bool TaskScheduler::removeHeap(task_id_t taskId) {
    if (taskIndexMap.find(taskId) == taskIndexMap.end()) { return false; }
    size_t curIdx = taskIndexMap[taskId];
    for(; curIdx != 1; curIdx /= 2) {
        swapTasksByIdx(curIdx, curIdx / 2);
    }
    swapTasksById(taskId, tasks[tasks.size() - 1].id);
    tasks.pop_back();
    while(curIdx * 2 < tasks.size()) {
        task_id_t child = curIdx * 2;
        if (curIdx * 2 + 1 < tasks.size() && doPriorThan(tasks[curIdx*2+1], tasks[child])) {
            child = curIdx * 2 + 1;
        }
        if (doPriorThan(tasks[child], tasks[curIdx])) {
            swapTasksByIdx(curIdx, child);
        } else {
            break;
        }
        curIdx = child;
    }
    taskIndexMap.erase(taskId);
    return true;
}


void TaskScheduler::addTask(int id, int priority, int timestamp) {
    addHeap({id, priority, timestamp});
}

bool TaskScheduler::cancelTask(int id) {
    return removeHeap(id);
}

bool TaskScheduler::updatePriority(int id, int newPriority) {
    if (taskIndexMap.find(id) == taskIndexMap.end()) { return false; }
    timestamp_t timestamp = tasks[taskIndexMap[id]].timestamp;
    if (!removeHeap(id)) { return false; }
    addHeap({id, newPriority, timestamp});
    return true;
}


std::optional<int> TaskScheduler::executeNext(){
    if (tasks.size() - 1 <= 0) { return std::nullopt; }
    task_id_t id = tasks[1].id; removeHeap(id);
    return id;
}
