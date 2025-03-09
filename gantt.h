#ifndef GANTT_H
#define GANTT_H

#define MAX_TASKS 10
#define TASK_COL_WIDTH 20
#define MONTH_COL_WIDTH 15

// Sample Task struct (adjust if needed)
typedef struct {
    char taskName[100];
    int startMonth;
    int endMonth;
    int dependenciesCount; // Contains value of how many dependencies user entered
    int dependencies[MAX_TASKS]; // make arr of dependencies
    int taskID; // responsible for keeping track of what task we're looking at, helpful for circular dependencies
} Task;

// Function prototypes
void dottedLineHorizontal(void);
void lineHorizontal(void);
void topColumn(char *month);
void ganttTemplate(void);
int userInput( Task taskArray[MAX_TASKS]);
void editTask_test_quit(Task taskArray[], int taskSize); //updated prototype to take task array and task count (user tasks)
void taskRow(Task task);
void printCenteredString(const char *text, int width);
void ASCIIArt();
// Circular Dependency prototype
void printCircularDependencies(Task taskArray[MAX_TASKS], int taskSize);
int checkCycle(Task taskArray[MAX_TASKS], int taskIndex , int visited[]);



#endif
