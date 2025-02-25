#include "ganttDisplay.c"
#include "gantt.h"

int main(void) {
    char ganttCreationChoice[100] = {0};
    Task taskArray[MAX_TASKS];

    userInput(ganttCreationChoice, taskArray);
    return 0;
}
