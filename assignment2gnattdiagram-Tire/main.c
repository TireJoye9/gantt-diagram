#include "gantt.h"
#include <stdio.h>


//created enum so we can refer to months as integers from 1 - 12.
enum Months {January = 1, February, March,April,May,July, August, September, October,November, December};

/*
 * A simple main() that uses all of the above.
 * It:
 *  1) Asks user if they want an example or a custom Gantt
 *  2) Gathers the tasks
 *  3) Prints the Gantt header via ganttTemplate()
 *  4) Prints each task row with taskRow()
 *  5) Invokes editTask() if needed
 */

int main(void)
{
    // We assume you have #define MAX_TASKS 10 in gantt.h
    Task taskArray[MAX_TASKS];
    char ganttCreationChoice[100];

    // 1) Gather user input
    int userTasks = userInput(ganttCreationChoice, taskArray);

    // 2) Print the Gantt header
    ganttTemplate();

    // 3) Print each task row
    for (int i = 0; i < userTasks; i++)
    {
        // pass 0 as pipeCount to stay consistent with your function signature
        taskRow(taskArray[i], 0);
    }

    // 4) Optionally let user edit tasks
    editTask(taskArray, userTasks);

    ganttTemplate();

    for (int i = 0; i < userTasks; i++)
    {
        // pass 0 as pipeCount to stay consistent with your function signature
        taskRow(taskArray[i], 0);
    }



    return 0;
}
