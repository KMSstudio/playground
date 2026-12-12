// main.cpp

#include <iostream>
#include "TaskScheduler.hpp"

int main(void) {
    TaskScheduler scheduler;
    for(;;) {
        std::cout << "Enter command (add, cancel, update, execute, exit): ";
        std::string command;
        std::cin >> command;
        if (command == "add") {
            int id, priority;
            std::cout << "Enter task id and priority: ";
            std::cin >> id >> priority;
            scheduler.addTask(id, priority);
            std::cout << "Task added." << std::endl;
        } else if (command == "cancel") {
            int id;
            std::cout << "Enter task id to cancel: ";
            std::cin >> id;
            if (scheduler.cancelTask(id)) {
                std::cout << "Task canceled." << std::endl;
            } else {
                std::cout << "Task not found." << std::endl;
            }
        } else if (command == "update") {
            int id, newPriority;
            std::cout << "Enter task id and new priority: ";
            std::cin >> id >> newPriority;
            if (scheduler.updatePriority(id, newPriority)) {
                std::cout << "Task priority updated." << std::endl;
            } else {
                std::cout << "Task not found." << std::endl;
            }
        } else if (command == "execute") {
            auto result = scheduler.executeNext();
            if (result) {
                std::cout << "Executed task with id: " << *result << std::endl;
            } else {
                std::cout << "No tasks to execute." << std::endl;
            }
        } else if (command == "exit") {
            break;
        } else {
            std::cout << "Unknown command." << std::endl;
        }
    }
}
