#include "io.h"
#include "tasks.h"

#include <iostream>
#include <string>
#include <vector>

void print_menu()
{
    std::cout << "--- Task Menu ---\n";
    std::cout << "1. Show tasks\n";
    std::cout << "2. Add task\n";
    std::cout << "3. Remove task\n";
    std::cout << "4. Toggle status\n";
    std::cout << "5. Print pending tasks\n";
    std::cout << "6. Save tasks\n";
    std::cout << "7. Load tasks\n";
    std::cout << "8. Sort tasks by priority\n";
    std::cout << "9. Find task by keyword\n";
    std::cout << "10. Edit task title\n";
    std::cout << "0. Quit\n";
}

int main()
{
    std::vector<Task> tasks{};
    int choice{-1};
    const std::string filename{"tasks.txt"};

    load_tasks(tasks, filename);

    while (choice != 0)
    {
        print_menu();
        choice = read_int("Choice: ");

        switch (choice)
        {
        case 1:
            print_tasks(tasks);
            break;
        case 2:
            add_task(tasks);
            break;
        case 3:
            remove_task(tasks);
            break;
        case 4:
            toggle_task(tasks);
            break;
        case 5:
            print_pending_tasks(tasks);
            break;
        case 6:
            save_tasks(tasks, filename);
            break;
        case 7:
            load_tasks(tasks, filename);
            break;
        case 8:
            sort_tasks_by_priority(tasks);
            break;
        case 9:
            find_task(tasks);
            break;
        case 10:
            edit_task(tasks);
            break;
        case 0:
            std::cout << "Goodbye!\n";
            break;
        default:
            std::cout << "Invalid option.\n";
            break;
        }
    }

    save_tasks(tasks, filename);

    return 0;
}
