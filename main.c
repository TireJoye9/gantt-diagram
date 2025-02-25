#include "ganttDisplay.c"
#include "gantt.h"

int main(void) {
    char ganttCreationChoice[100] = {0};
    Task taskArray[MAX_TASKS];
    
    //created enum so we can refer to months as integers from 1 - 12.
    enum Months = {January = 1, Febuary, March,April,May,July, August,September,October,November, December};

    userInput(ganttCreationChoice, taskArray);
    return 0;
}
