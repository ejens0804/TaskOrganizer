#include <iostream>
#include <vector>
#include <string>
#include <limits>

using namespace std;

class Task
{
private:
    string description;
    bool completed;
    int priority; // 1 = High, 2 = Medium, 3 = Low

public:
    // Constructor
    Task(string desc, int prio = 2) : description(desc), completed(false), priority(prio) {}

    // Getters
    string getDescription() const { return description; }
    bool isCompleted() const { return completed; }
    int getPriority() const { return priority; }

    // Setters
    void setCompleted(bool status) { completed = status; }
    void setPriority(int prio)
    {
        if (prio >= 1 && prio <= 3)
        {
            priority = prio;
        }
    }

    // Display task information
    void display() const
    {
        string status = completed ? "[X]" : "[ ]";
        string prioStr;

        // Conditional for setting priority
        if (priority == 1)
        {
            prioStr = "HIGH";
        }
        else if (priority == 2)
        {
            prioStr = "MED";
        }
        else
        {
            prioStr = "LOW";
        }

        cout << status << " [" << prioStr << "] " << description << endl;
    }
};

class ToDoList
{
private:
    vector<Task> tasks; // STL vector data structure

public:
    // Add a new task
    void addTask(const string &description, int priority = 2)
    {
        Task newTask(description, priority);
        tasks.push_back(newTask);
        cout << "\nTask added successfully!" << endl;
    }

    // Remove a task by index
    bool removeTask(int index)
    {
        // Check valid index
        if (index >= 0 && index < tasks.size())
        {
            tasks.erase(tasks.begin() + index);
            cout << "\nTask removed successfully!" << endl;
            return true;
        }
        cout << "\nInvalid task number!" << endl;
        return false;
    }

    // Mark task as complete
    bool toggleComplete(int index)
    {
        if (index >= 0 && index < tasks.size())
        {
            tasks[index].setCompleted(!tasks[index].isCompleted());
            cout << "\nTask status updated!" << endl;
            return true;
        }
        cout << "\nInvalid task number!" << endl;
        return false;
    }

    // Display all tasks using a loop
    void displayTasks() const
    {
        if (tasks.empty())
        {
            cout << "\nNo tasks in the list!" << endl;
            return;
        }

        cout << "\n========== TO-DO LIST ==========" << endl;
        // Loop through all tasks
        for (size_t i = 0; i < tasks.size(); i++)
        {
            cout << i + 1 << ". ";
            tasks[i].display();
        }
        cout << "================================" << endl;
    }

    // Get number of tasks
    int getTaskCount() const
    {
        return tasks.size();
    }

    // Display statistics
    void displayStats() const
    {
        int total = tasks.size();
        int completed = 0;

        // Loop to count completed tasks
        for (const Task &task : tasks)
        {
            if (task.isCompleted())
            {
                completed++;
            }
        }

        cout << "\n--- Statistics ---" << endl;
        cout << "Total tasks: " << total << endl;
        cout << "Completed: " << completed << endl;
        cout << "Pending: " << (total - completed) << endl;
    }
};

class ToDoApp
{
private:
    ToDoList todoList;

    void displayMenu() const
    {
        cout << "\n===== TO-DO LIST MANAGER =====" << endl;
        cout << "1. Add Task" << endl;
        cout << "2. View Tasks" << endl;
        cout << "3. Mark Task Complete/Incomplete" << endl;
        cout << "4. Remove Task" << endl;
        cout << "5. View Statistics" << endl;
        cout << "6. Exit" << endl;
        cout << "==============================" << endl;
        cout << "Enter your choice: ";
    }

    void clearInputBuffer()
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    // Error handling for input
    int getValidInteger()
    {
        int value;
        while (!(cin >> value))
        {
            cout << "Invalid input! Please enter a number: ";
            clearInputBuffer();
        }
        return value;
    }

    // Add a task
    void handleAddTask()
    {
        clearInputBuffer();
        string description;
        cout << "\nEnter task description: ";
        getline(cin, description);

        // Check if description is empty
        if (description.empty())
        {
            cout << "Task description cannot be empty!" << endl;
            return;
        }

        cout << "Enter priority (1=High, 2=Medium, 3=Low): ";
        int priority = getValidInteger();

        todoList.addTask(description, priority);
    }

    // Mark task complete
    void handleToggleComplete()
    {
        todoList.displayTasks();

        // Check if list is empty
        if (todoList.getTaskCount() == 0)
        {
            return;
        }

        cout << "\nEnter task number to toggle: ";
        int taskNum = getValidInteger();
        todoList.toggleComplete(taskNum - 1);
    }

    // Remove a task
    void handleRemoveTask()
    {
        todoList.displayTasks();

        if (todoList.getTaskCount() == 0)
        {
            return;
        }

        cout << "\nEnter task number to remove: ";
        int taskNum = getValidInteger();
        todoList.removeTask(taskNum - 1);
    }

public:
    // Main application loop
    void run()
    {
        bool running = true;

        cout << "Welcome to To-Do List Manager!" << endl;

        // Main loop
        while (running)
        {
            displayMenu();
            int choice = getValidInteger();

            // Conditional switch for menu choices
            switch (choice)
            {
            case 1:
                handleAddTask();
                break;
            case 2:
                todoList.displayTasks();
                break;
            case 3:
                handleToggleComplete();
                break;
            case 4:
                handleRemoveTask();
                break;
            case 5:
                todoList.displayStats();
                break;
            case 6:
                cout << "\nThank you for using To-Do List Manager. Goodbye!" << endl;
                running = false;
                break;
            default:
                cout << "\nInvalid choice! Please try again." << endl;
            }
        }
    }
};

// Main function
int main()
{
    ToDoApp app;
    app.run();
    return 0;
}
