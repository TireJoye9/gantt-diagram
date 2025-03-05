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
    int dependencies;
} Task;

// Function prototypes
void dottedLineHorizontal(void);
void lineHorizontal(void);
void topColumn(char *month);
void ganttTemplate(void);
int userInput(char ganttCreationChoice[100], Task taskArray[MAX_TASKS]);
void editTask(Task taskArray[], int taskCount); //updated prototype to take task array and task count (user tasks)
void taskRow(Task task, int pipeCount);
void printCenteredString(const char *text, int width);

#endif
