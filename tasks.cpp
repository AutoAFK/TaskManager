#include "tasks.h"
#include "io.h"

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>

void print_tasks(const std::vector<Task> &tasks)
{
    std::cout << "==================\n";
    if (tasks.empty())
    {
        std::cout << "No tasks.\n";
    }
    else
    {
        for (const auto &task : tasks)
        {
            std::cout << (task.completed ? "[x] " : "[ ] ")
                      << task.title << " | " << task.priority << "\n";
        }
    }
    std::cout << "==================\n";
}

void print_numbered_tasks(const std::vector<Task> &tasks)
{
    if (tasks.empty())
    {
        std::cout << "No tasks.\n";
        return;
    }

    for (std::size_t i{0}; i < tasks.size(); ++i)
    {
        std::cout << (i + 1) << ". "
                  << (tasks[i].completed ? "[x] " : "[ ] ")
                  << tasks[i].title << " | " << tasks[i].priority << "\n";
    }
}

void print_pending_tasks(const std::vector<Task> &tasks)
{
    std::vector<Task> pending_tasks{};
    for (const Task &task : tasks)
    {
        if (!task.completed)
        {
            pending_tasks.push_back(task);
        }
    }
    if (pending_tasks.empty())
    {
        std::cout << "No pending tasks.\n";
        return;
    }
    print_tasks(pending_tasks);
}

void add_task(std::vector<Task> &tasks)
{
    Task new_task{};

    new_task.priority = read_int("Enter priority: ");
    std::cout << "Enter title: ";
    std::getline(std::cin >> std::ws, new_task.title);

    tasks.push_back(new_task);
}

void remove_task_by_number(std::vector<Task> &tasks, int task_number)
{
    if (tasks.empty() || task_number < 1 || static_cast<std::size_t>(task_number) > tasks.size())
    {
        std::cout << "Invalid task number.\n";
        return;
    }

    tasks.erase(tasks.begin() + (task_number - 1));
    std::cout << "Removed.\n";
}

void remove_task(std::vector<Task> &tasks)
{
    print_numbered_tasks(tasks);
    if (tasks.empty())
    {
        return;
    }
    int task_to_delete{read_int("Enter task to delete: ")};
    remove_task_by_number(tasks, task_to_delete);
}

void toggle_task_completed(std::vector<Task> &tasks, int task_number)
{
    if (tasks.empty() || task_number < 1 || static_cast<std::size_t>(task_number) > tasks.size())
    {
        std::cout << "Invalid task number.\n";
        return;
    }

    std::size_t index{static_cast<std::size_t>(task_number) - 1};
    tasks[index].completed = !tasks[index].completed;
    std::cout << "Task status changed to: " << (tasks[index].completed ? "completed" : "not completed") << ".\n";
}

void toggle_task(std::vector<Task> &tasks)
{
    print_numbered_tasks(tasks);
    if (tasks.empty())
    {
        return;
    }
    int task_to_toggle{read_int("Enter task to toggle completed: ")};
    toggle_task_completed(tasks, task_to_toggle);
}

void save_tasks(const std::vector<Task> &tasks, const std::string &filename)
{
    std::ofstream out{filename};
    if (!out)
    {
        std::cout << "Couldn't open file.\n";
        return;
    }

    for (const Task &task : tasks)
    {
        out << task.completed << "|" << task.priority << "|" << task.title << "\n";
    }

    std::cout << "Saved " << tasks.size() << " task(s).\n";
}

void load_tasks(std::vector<Task> &tasks, const std::string &filename)
{
    std::ifstream in{filename};
    if (!in)
    {
        std::cout << "No save file found.\n";
        return;
    }

    tasks.clear();
    std::string line{};

    while (std::getline(in, line))
    {
        if (line.empty())
        {
            continue;
        }

        std::istringstream iss{line};
        std::string completed_str{};
        std::string priority_str{};
        std::string title{};

        if (std::getline(iss, completed_str, '|') && std::getline(iss, priority_str, '|') && std::getline(iss, title))
        {
            Task task{};
            task.completed = (completed_str == "1");
            task.priority = std::stoi(priority_str);
            task.title = title;
            tasks.push_back(task);
        }
    }

    std::cout << "Tasks loaded.\n";
}

bool compare_priority(const Task &a, const Task &b)
{
    return a.priority < b.priority;
}

void sort_tasks_by_priority(std::vector<Task> &tasks)
{
    if (tasks.size() < 2)
    {
        std::cout << "Not enough tasks to sort.\n";
        return;
    }

    std::sort(tasks.begin(), tasks.end(), compare_priority);
    std::cout << "Tasks sorted by priority.\n";
}

void find_task_by_keyword(const std::vector<Task> &tasks, const std::string &keyword)
{
    if (tasks.empty())
    {
        std::cout << "You need at least 1 task to search.\n";
        return;
    }
    else if (keyword.empty())
    {
        std::cout << "Keyword cannot be empty.\n";
        return;
    }

    auto it = std::find_if(tasks.begin(), tasks.end(),
                           [&keyword](const Task &task)
                           {
                               return task.title.find(keyword) != std::string::npos;
                           });

    if (it == tasks.end())
    {
        std::cout << "No matching task found.\n";
        return;
    }

    std::cout << "First match: "
              << (it->completed ? "[x] " : "[] ")
              << it->title << " | " << it->priority << "\n";
}

void find_task(const std::vector<Task> &tasks)
{
    std::string keyword{};
    std::cout << "Enter a keyword: ";
    std::cin >> keyword;

    find_task_by_keyword(tasks, keyword);
}

void edit_task_title(std::vector<Task> &tasks, const std::string &keyword)
{
    if (tasks.empty())
    {
        std::cout << "There are no task to edit.\n";
        return;
    }
    else if (keyword.empty())
    {
        std::cout << "Please enter a valid keyword to search.\n";
        return;
    }

    auto it = std::find_if(tasks.begin(), tasks.end(),
                           [&keyword](const Task &task)
                           {
                               return task.title.find(keyword) != std::string::npos;
                           });

    if (it == tasks.end())
    {
        std::cout << "No matching task found.\n";
        return;
    }

    std::cout << "Enter new title: ";
    std::getline(std::cin >> std::ws, it->title);

    std::cout << "Task title has been changed.\n";
}

void edit_task(std::vector<Task> &tasks)
{
    std::string keyword{};
    std::cout << "Enter a keyword: ";
    std::cin >> keyword;

    edit_task_title(tasks, keyword);
}
