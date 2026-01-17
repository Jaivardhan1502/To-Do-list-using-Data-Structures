#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define Subtask Node
struct Subtask {
    char title[100];
    int isCompleted;
    struct Subtask* next;
};

// Define Main Task Node
struct Task {
    char title[100];
    int isCompleted;
    struct Subtask* subtasks;
    struct Task* next;
};

// Function declarations
void addTask(struct Task** head, const char* title);
void addSubtask(struct Task* mainTask, const char* subtaskTitle);
void displayTasks(struct Task* head);
void markTaskComplete(struct Task* head, const char* taskTitle);
void markSubtaskComplete(struct Task* head, const char* taskTitle, const char* subtaskTitle);
void deleteTask(struct Task** head, const char* title);
void deleteSubtask(struct Task* head, const char* taskTitle, const char* subtaskTitle);
void getTaskInput(struct Task** head);

int main() {
    struct Task* taskList = NULL;
    
    // Main Menu for task operations
    int choice;
    while (1) {
        printf("\nMenu:\n");
        printf("1. Add Task\n");
        printf("2. Add Subtask\n");
        printf("3. Display Tasks\n");
        printf("4. Mark Task Complete\n");
        printf("5. Mark Subtask Complete\n");
        printf("6. Delete Task\n");
        printf("7. Delete Subtask\n");
        printf("8. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        getchar();  // to consume newline character from the buffer
        
        switch (choice) {
            case 1:
                getTaskInput(&taskList);
                break;
            case 2:
                {
                    char taskTitle[100];
                    printf("Enter the task title to add a subtask: ");
                    fgets(taskTitle, 100, stdin);
                    taskTitle[strcspn(taskTitle, "\n")] = 0;  // remove newline character
                    struct Task* temp = taskList;
                    while (temp != NULL) {
                        if (strcmp(temp->title, taskTitle) == 0) {
                            char subtaskTitle[100];
                            printf("Enter subtask title for task '%s': ", taskTitle);
                            fgets(subtaskTitle, 100, stdin);
                            subtaskTitle[strcspn(subtaskTitle, "\n")] = 0;  // remove newline character
                            addSubtask(temp, subtaskTitle);
                            break;
                        }
                        temp = temp->next;
                    }
                    if (temp == NULL) {
                        printf("Task not found.\n");
                    }
                }
                break;
            case 3:
                displayTasks(taskList);
                break;
            case 4:
                {
                    char taskTitle[100];
                    printf("Enter task title to mark as complete: ");
                    fgets(taskTitle, 100, stdin);
                    taskTitle[strcspn(taskTitle, "\n")] = 0;  // remove newline character
                    markTaskComplete(taskList, taskTitle);
                }
                break;
            case 5:
                {
                    char taskTitle[100], subtaskTitle[100];
                    printf("Enter task title to mark subtask as complete: ");
                    fgets(taskTitle, 100, stdin);
                    taskTitle[strcspn(taskTitle, "\n")] = 0;  // remove newline character
                    printf("Enter subtask title to mark as complete: ");
                    fgets(subtaskTitle, 100, stdin);
                    subtaskTitle[strcspn(subtaskTitle, "\n")] = 0;  // remove newline character
                    markSubtaskComplete(taskList, taskTitle, subtaskTitle);
                }
                break;
            case 6:
                {
                    char taskTitle[100];
                    printf("Enter task title to delete: ");
                    fgets(taskTitle, 100, stdin);
                    taskTitle[strcspn(taskTitle, "\n")] = 0;  // remove newline character
                    deleteTask(&taskList, taskTitle);
                }
                break;
            case 7:
                {
                    char taskTitle[100], subtaskTitle[100];
                    printf("Enter task title to delete subtask from: ");
                    fgets(taskTitle, 100, stdin);
                    taskTitle[strcspn(taskTitle, "\n")] = 0;  // remove newline character
                    printf("Enter subtask title to delete: ");
                    fgets(subtaskTitle, 100, stdin);
                    subtaskTitle[strcspn(subtaskTitle, "\n")] = 0;  // remove newline character
                    deleteSubtask(taskList, taskTitle, subtaskTitle);
                }
                break;
            case 8:
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}

// Function to add a new main task
void addTask(struct Task** head, const char* title) {
    struct Task* newTask = (struct Task*)malloc(sizeof(struct Task));
    strcpy(newTask->title, title);
    newTask->isCompleted = 0;
    newTask->subtasks = NULL;
    newTask->next = NULL;

    if (*head == NULL) {
        *head = newTask;
    } else {
        struct Task* temp = *head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newTask;
    }
}

// Function to add a subtask to a given main task
void addSubtask(struct Task* mainTask, const char* subtaskTitle) {
    struct Subtask* newSubtask = (struct Subtask*)malloc(sizeof(struct Subtask));
    strcpy(newSubtask->title, subtaskTitle);
    newSubtask->isCompleted = 0;
    newSubtask->next = NULL;

    if (mainTask->subtasks == NULL) {
        mainTask->subtasks = newSubtask;
    } else {
        struct Subtask* temp = mainTask->subtasks;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newSubtask;
    }
}

// Function to display tasks and their subtasks
void displayTasks(struct Task* head) {
    struct Task* temp = head;
    int taskCount = 1;
    while (temp != NULL) {
        printf("%d. %s [Status: %s]\n", taskCount, temp->title, temp->isCompleted ? "Completed" : "Pending");

        struct Subtask* sub = temp->subtasks;
        int subCount = 1;
        while (sub != NULL) {
            printf("   - %d. %s [Status: %s]\n", subCount, sub->title, sub->isCompleted ? "Completed" : "Pending");
            sub = sub->next;
            subCount++;
        }

        temp = temp->next;
        taskCount++;
    }
}

// Function to mark a main task as completed
void markTaskComplete(struct Task* head, const char* taskTitle) {
    struct Task* temp = head;
    while (temp != NULL) {
        if (strcmp(temp->title, taskTitle) == 0) {
            temp->isCompleted = 1;
            printf("Task '%s' marked as completed.\n", taskTitle);
            return;
        }
        temp = temp->next;
    }
    printf("Task '%s' not found.\n", taskTitle);
}

// Function to mark a subtask as completed
void markSubtaskComplete(struct Task* head, const char* taskTitle, const char* subtaskTitle) {
    struct Task* temp = head;
    while (temp != NULL) {
        if (strcmp(temp->title, taskTitle) == 0) {
            struct Subtask* sub = temp->subtasks;
            while (sub != NULL) {
                if (strcmp(sub->title, subtaskTitle) == 0) {
                    sub->isCompleted = 1;
                    printf("Subtask '%s' under task '%s' marked as completed.\n", subtaskTitle, taskTitle);
                    return;
                }
                sub = sub->next;
            }
            printf("Subtask '%s' not found under task '%s'.\n", subtaskTitle, taskTitle);
            return;
        }
        temp = temp->next;
    }
    printf("Task '%s' not found.\n", taskTitle);
}

// Function to delete a main task
void deleteTask(struct Task** head, const char* title) {
    struct Task* temp = *head;
    struct Task* prev = NULL;

    if (temp != NULL && strcmp(temp->title, title) == 0) {
        *head = temp->next;
        free(temp);
        printf("Task '%s' deleted.\n", title);
        return;
    }

    while (temp != NULL && strcmp(temp->title, title) != 0) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Task '%s' not found.\n", title);
        return;
    }

    prev->next = temp->next;
    free(temp);
    printf("Task '%s' deleted.\n", title);
}

// Function to delete a subtask from a main task
void deleteSubtask(struct Task* head, const char* taskTitle, const char* subtaskTitle) {
    struct Task* temp = head;
    while (temp != NULL) {
        if (strcmp(temp->title, taskTitle) == 0) {
            struct Subtask* sub = temp->subtasks;
            struct Subtask* prev = NULL;
            while (sub != NULL) {
                if (strcmp(sub->title, subtaskTitle) == 0) {
                    if (prev == NULL) {
                        temp->subtasks = sub->next;
                    } else {
                        prev->next = sub->next;
                    }
                    free(sub);
                    printf("Subtask '%s' under task '%s' deleted.\n", subtaskTitle, taskTitle);
                    return;
                }
                prev = sub;
                sub = sub->next;
            }
            printf("Subtask '%s' not found under task '%s'.\n", subtaskTitle, taskTitle);
            return;
        }
        temp = temp->next;
    }
    printf("Task '%s' not found.\n", taskTitle);
}

// Function to get task input from user
void getTaskInput(struct Task** head) {
    char taskTitle[100];
    printf("Enter the task title: ");
    fgets(taskTitle, 100, stdin);
    taskTitle[strcspn(taskTitle, "\n")] = 0;  // remove newline character
    addTask(head, taskTitle);
}
