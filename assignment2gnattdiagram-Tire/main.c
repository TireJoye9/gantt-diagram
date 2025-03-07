#include "gantt.h"
#include <stdio.h>
#include <strings.h>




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
    int userTasks = userInput(taskArray);

    // 2) Print the Gantt header
    ganttTemplate();

    // 3) Print each task row
    for (int i = 0; i < userTasks; i++)
    {
        // pass 0 as pipeCount to stay consistent with your function signature
        taskRow(taskArray[i]);
    }



    // 4) Optionally let user edit tasks
    char choice[10]; //so we can determine if user enters edit, if they do we will print out gantt again at the end
    editTask_test_quit(taskArray, userTasks, choice);

    if (strcasecmp(choice, "edit") == 0) {

        for (int i = 0; i < 100; i++) {
            printf("\n"); //acts a psedudo clear screen
        }


        ganttTemplate();

        for (int i = 0; i < userTasks; i++)
        {
            // pass 0 as pipeCount to stay consistent with your function signature
            taskRow(taskArray[i]);
        }

    }
    else if (strcasecmp(choice, "test") == 0) {
        int circDep = 0; // means we don't have circular dependency
        circDep = checkCircularDependencies(taskArray, userTasks);
        printf("Value of circDep is %d\n", circDep);
    }

    else  {
        printf("Unrecognized choice\n");
    }





    return 0;
}
