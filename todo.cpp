#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <limits>

struct Task {
    bool done = false;
    std::string text;
};

const std::string FILENAME = "tasks.txt";

// ---------- file I/O ----------
void save(const std::vector<Task>& tasks) {
    std::ofstream out(FILENAME);
    if (!out) {
        std::cout << "Can't save tasks to file!" << std::endl;
        return;
    }
    for (const auto& t : tasks) {
        out << (t.done ? 1 : 0) << '|' << t.text << '\n';
    }
}

std::vector<Task> load() {
    std::vector<Task> tasks;
    std::ifstream in(FILENAME);
    if (!in) return tasks;                       // file doesn't exist yet

    std::string line;
    while (std::getline(in, line)) {
        size_t pos = line.find('|');
        if (pos == std::string::npos) continue;  // skip broken line
        Task t;
        t.done = (line[0] == '1');
        t.text = line.substr(pos + 1);
        tasks.push_back(t);
    }
    return tasks;
}

// ---------- safe number input ----------
bool readInt(int& value) {
    while (true) {
        if (std::cin >> value) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return true;
        }
        if (std::cin.eof()) return false;        // Ctrl+D / Ctrl+Z
        std::cin.clear();                        // reset fail state
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Please enter a number: ";
    }
}

// ---------- UI ----------
void menu() {
    std::cout << "-----------TODO LIST-----------" << std::endl;
    std::cout << "Menu Options:" << std::endl;
    std::cout << "1. Add Task" << std::endl;
    std::cout << "2. View Tasks" << std::endl;
    std::cout << "3. Complete Task" << std::endl;
    std::cout << "4. Exit" << std::endl;
    std::cout << "-------------------------------" << std::endl;
}

void printTasks(const std::vector<Task>& tasks) {
    for (size_t i = 0; i < tasks.size(); ++i) {
        std::cout << i + 1 << ". [" << (tasks[i].done ? "x" : " ") << "] "
                  << tasks[i].text << std::endl;
    }
}

void addTask(std::vector<Task>& tasks) {
    std::cout << "-------------------------------" << std::endl;
    std::cout << "Enter the task: ";
    Task task;
    std::getline(std::cin, task.text);           // buffer already cleaned by readInt
    if (task.text.empty()) {
        std::cout << "Task can't be empty!" << std::endl;
    } else {
        tasks.push_back(task);
        save(tasks);
        std::cout << "Task added successfully!" << std::endl;
    }
    std::cout << "-------------------------------" << std::endl;
}

void viewTasks(const std::vector<Task>& tasks) {
    std::cout << "-------------------------------" << std::endl;
    if (tasks.empty()) {
        std::cout << "No tasks available." << std::endl;
    } else {
        std::cout << "Tasks List:" << std::endl;
        printTasks(tasks);
        std::cout << "Total tasks: " << tasks.size() << std::endl;
    }
    std::cout << "-------------------------------" << std::endl;
}

void completeTask(std::vector<Task>& tasks) {
    std::cout << "-------------------------------" << std::endl;
    if (tasks.empty()) {
        std::cout << "No tasks available to complete." << std::endl;
    } else {
        printTasks(tasks);
        int n;
        std::cout << "Enter the task number to complete: ";
        if (readInt(n) && n >= 1 && n <= static_cast<int>(tasks.size())) {
            tasks[n - 1].done = true;
            save(tasks);
            std::cout << "Task marked as completed!" << std::endl;
        } else {
            std::cout << "Invalid task number!" << std::endl;
        }
    }
    std::cout << "-------------------------------" << std::endl;
}

int main() {
    std::vector<Task> tasks = load();

    while (true) {
        menu();
        std::cout << "Enter your choice: ";

        int choice;
        if (!readInt(choice)) break;             // end of input

        switch (choice) {
            case 1: 
                addTask(tasks); 
                break;
            case 2: 
                viewTasks(tasks); 
                break;
            case 3: 
                completeTask(tasks); 
                break;
            case 4:
                std::cout << "Exiting the program." << std::endl;
                return 0;
            default:
                std::cout << "Invalid choice! Please try again." << std::endl;
        }
    }
    return 0;
}