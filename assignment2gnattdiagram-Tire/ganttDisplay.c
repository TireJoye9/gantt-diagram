// gantt.c
#include <stdbool.h>

#include "gantt.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Creates dotted line (horizontal) for chart
void dottedLineHorizontal() 
{
    for (int i = 0; i < 106; i++)
    {
        printf("--");
    }
}

// Creates solid line (horizontal) for chart
void lineHorizontal()
{
    for (int i = 0; i < 106; i++)
    {
        printf("__");
    }
}

/*
 * Prints a "top column" cell with the given month name.
 * This is used in ganttTemplate() to display the months across the top.
 */
void topColumn(char *month)
{
    // Keep spacing as you had it
    printf("|");
    printCenteredString(month, MONTH_COL_WIDTH - 1);
}

#include <stdio.h>
#include <string.h>

/*
 * printCenteredString:
 *   Prints `text` in a field of `width` characters,
 *   centered with spaces on left and right.
 *   If text is longer than width, we truncate it.
 */

// This function is responsible for printing the task name and adding "equal" spacing
// depending on the name of the task
void printCenteredString(const char *text, int width)
{
    int len = strlen(text); // Grab length of string

    // If text is bigger than (or exactly) the column width, just print it without maths
    if (len >= width) {
        printf("%.*s", width, text); // print up to 'width' chars
        return;
    }

    // Calculate total spaces we have left
    int totalSpace = width - len; // Ex. 9 (blank spaces) - 3 (length of string) = 6 total spaces
    // Half goes on the left (floor division)
    int leftSpace = totalSpace / 2; // we want xxx in the middle, and this provides that
    // Remainder on the right
    int rightSpace = totalSpace - leftSpace;

    // Print left spaces
    for (int i = 0; i < leftSpace; i++) {
        putchar(' ');
    }

    // Print the text
    printf("%s", text);

    // Print right spaces
    for (int i = 0; i < rightSpace; i++) {
        putchar(' ');
    }
}

/*
 * taskRow() prints one row of the Gantt chart for a single Task.
 * We are ignoring 'pipeCount' in this fixed version, but keep it
 * in the function signature to stay close to your original code.
 */
void taskRow(Task task, int pipeCount)
{
    // Print the task name on the left (width 20 for alignment)
    printf("| %-*s", TASK_COL_WIDTH, task.taskName);

    // Print each month from 1..12
    for (int i = 1; i <= 12; i++)
    {
        printf("|");
        if (i >= task.startMonth && i <= task.endMonth)
        {
            printCenteredString("XXX", MONTH_COL_WIDTH - 1); // call function to calculate xxx placement
        }
        else
        {
            // Just fill with spaces
            printf("%-*s", MONTH_COL_WIDTH - 1, "");
        }
    }
    // Print the dependencies count on the far right
    printf("|  %d\n", task.dependencies);

    // Print a dotted line below each row
    dottedLineHorizontal();
    printf("\n");
}

/*
 * userInput() returns the number of tasks that were created. 
 * We fix the lines that remove the newline in the user's taskName.
 */
int userInput(char ganttCreationChoice[100], Task taskArray[MAX_TASKS]) 
{
    int userTasks = 0;

    // Welcome message
    printf("Welcome to the Gantt Generator\n");
    printf("Would you like to use the test example or create your own Gantt from scratch? (yes or no)\n");
    scanf("%s", ganttCreationChoice);

    // Strip trailing newline if any (though scanf usually won't leave one)
    ganttCreationChoice[strcspn(ganttCreationChoice, "\n")] = '\0';

    // If "yes" -> single test row
    if (strcmp(ganttCreationChoice, "yes") == 0) 
    {
        printf("You decided to create a template.\n");

        // Example test task
        strcpy(taskArray[0].taskName, "Test Task");
        taskArray[0].taskName[strcspn(taskArray[0].taskName, "\n")] = '\0';

        taskArray[0].startMonth = 3;
        taskArray[0].endMonth   = 4;
        taskArray[0].dependencies = 2;

        strcpy(taskArray[1].taskName, "Test Task 2");
        taskArray[1].taskName[strcspn(taskArray[1].taskName, "\n")] = '\0';

        taskArray[1].startMonth = 4;
        taskArray[1].endMonth   = 5;
        taskArray[1].dependencies = 6;

        strcpy(taskArray[2].taskName, "Test Task 3");
        taskArray[2].taskName[strcspn(taskArray[2].taskName, "\n")] = '\0';

        taskArray[2].startMonth = 7;
        taskArray[2].endMonth   = 2;
        taskArray[2].dependencies = 3;

        userTasks = 3;  // We only created one test task
    }
    // If "no" -> let user add tasks
    else if (strcmp(ganttCreationChoice, "no") == 0) 
    {
        printf("How many tasks would you like to add? (1-%d)\n", MAX_TASKS);
        scanf("%d", &userTasks);

        // Validate the number of tasks.
        if (userTasks < 1 || userTasks > MAX_TASKS) 
        {
            printf("User task amount is invalid, try again.\n");
            return 0; // no tasks
        }

        // Clear out leftover newline after scanf
        getchar();

        // Now read each task
        for (int i = 0; i < userTasks; i++) 
        {
            char taskName[100];

            printf("Please enter the name of task %d:\n", i + 1);
            if (fgets(taskName, sizeof(taskName), stdin) != NULL) 
            {
                // Remove trailing newline from the name
                taskName[strcspn(taskName, "\n")] = '\0';
                strcpy(taskArray[i].taskName, taskName);

                printf("Start month (1-12):\n");
                scanf("%d", &taskArray[i].startMonth);

                printf("End month (1-12):\n");
                scanf("%d", &taskArray[i].endMonth);

                printf("Enter how many dependencies this task has:\n");
                scanf("%d", &taskArray[i].dependencies);

                // Clear out leftover newline
                getchar();
            }
            else 
            {
                printf("Invalid answer, try again.\n");
                return 0;
            }
        }
    }
    else 
    {
        printf("Invalid choice. Exiting.\n");
    }

    return userTasks;
}

/*
 * ganttTemplate() prints the top horizontal line, 
 * then prints the header row of months, and a dotted line below.
 */
void ganttTemplate() 
{
    // Make sure we have all 12 months, including May
    char *month[12] = {
        "January", "February", "March",  "April",   "May", 
        "June",    "July",     "August", "September",
        "October", "November", "December"
    };

    int monthSize = sizeof(month) / sizeof(month[0]); 

    // Top line
    lineHorizontal(); 
    printf("\n");

    printf("| %-*s", TASK_COL_WIDTH, "Task Name"); // Constant defined in gantt.h

    // Print each month in the top row
    for (int i = 0; i < monthSize; i++) 
    {
        topColumn(month[i]);
    }
    printf("|  Dependencies\n");

    // Dotted line after the top header
    dottedLineHorizontal(); 
    printf("\n");
}

/*
 * editTask() is just a placeholder for your future editing logic.
 */
void editTask(Task taskArray[], int taskCount)
{
    char choice[10];
    char task_i_want_to_edit[100];
    char new_task[100];
    bool TaskFound = false; //check if word is found with tasks, if not we will keep asking user to input task until they exit or task is found

    printf("If you wish to edit the Gantt please type 'edit'.\n");
    printf("If you wish to run a test, type 'test'.\n");
    printf("To exit, type 'quit' and press enter.\n");

    scanf("%s", choice); //99 used to prevent potential buffer overflows


    // Example logic
    while (true) {
        if (strcasecmp(choice, "edit") == 0)
        {
            printf("Please enter the task name you wish to change exactly:\n");
            scanf("%99s", task_i_want_to_edit); //sticking with scanf for taking the input as there is no need for fgets as we dont have to inlcude whitespace
            //Use for loop to iterate over tasks to find the one thats the same, then overwrite.
            for (int i = 0; i < taskCount; i++)
            {
                if (strcasecmp(task_i_want_to_edit, taskArray[i].taskName) == 0)
                {
                    TaskFound = true;

                    printf("Please enter the new task name or write its old one:\n");
                    scanf("%99s", new_task); //stores new name for array or same
                    strcpy(taskArray[i].taskName, new_task); // overwrites taskname in array to our new task name

                    //exact same asa your previous code above, just asks again questions
                    printf("Start month (1-12):\n");
                    scanf("%d", &taskArray[i].startMonth);

                    printf("End month (1-12):\n");
                    scanf("%d", &taskArray[i].endMonth);

                    printf("Enter how many dependencies this task has:\n");
                    scanf("%d", &taskArray[i].dependencies);

                    printf("Task updated successfully!\n");
                    return;

                }
            }

            if (TaskFound == false)
            {
                printf("Task does not exist.\n");
            }
        }
        else if (strcasecmp(choice, "test") == 0)
        {
            // ...
        }
        else if (strcasecmp(choice, "quit") == 0)
        {
            printf("Quitting...\n");
            return;
        }
        else
        {
            printf("Unrecognized choice.\n");
        }
    }
}
