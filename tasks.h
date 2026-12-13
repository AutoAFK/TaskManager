#pragma once

#include <string>
#include <vector>

struct Task
{
    std::string title{};
    int priority{};
    bool completed{};
};

void print_tasks(const std::vector<Task> &tasks);
void print_numbered_tasks(const std::vector<Task> &tasks);
void print_pending_tasks(const std::vector<Task> &tasks);
void add_task(std::vector<Task> &tasks);
void remove_task_by_number(std::vector<Task> &tasks, int task_number);
void remove_task(std::vector<Task> &tasks);
void toggle_task_completed(std::vector<Task> &tasks, int task_number);
void toggle_task(std::vector<Task> &tasks);
void save_tasks(const std::vector<Task> &tasks, const std::string &filename);
void load_tasks(std::vector<Task> &tasks, const std::string &filename);
void sort_tasks_by_priority(std::vector<Task> &tasks);
void find_task_by_keyword(const std::vector<Task> &tasks, const std::string &keyword);
void find_task(const std::vector<Task> &tasks);
void edit_task_title(std::vector<Task> &tasks,const std::string &keyword);
void edit_task(std::vector<Task> &tasks);