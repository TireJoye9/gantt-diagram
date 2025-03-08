#include "gantt.h"
#include <stdio.h>
#include <strings.h>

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
    int userTasks = userInput(taskArray);

    // 2) Print the Gantt header
    ganttTemplate();

    // 3) Print each task row
    for (int i = 0; i < userTasks; i++)
    {
        taskRow(taskArray[i]);
    }


    // 4) Optionally let user edit tasks
    editTask_test_quit(taskArray, userTasks);

    // 5) reprint the display
    for (int i = 0; i < 50; i++) {
        printf("\n"); //acts a psedudo clear screen
    }

    ganttTemplate(); // Print the header w/ the months

    // Print the rows with the tasks
    for (int i = 0; i < userTasks; i++) {
        taskRow(taskArray[i]);
    }

    return 0;
}
