// gantt.c
#include <stdbool.h>

#include "gantt.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_LINE_LENGTH 110 // Called in for loop
                            // Easier to change than loop iterations

// Creates dotted line (horizontal) for chart
void dottedLineHorizontal()
{
    for (int i = 0; i < MAX_LINE_LENGTH; i++)
    {
        printf("--");
    }
}

// Creates solid line (horizontal) for chart
void lineHorizontal()
{
    for (int i = 0; i < MAX_LINE_LENGTH; i++)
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
 *
 * CALLED: main.c
 */
void taskRow(Task task)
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
    printf("| ");
    for (int i = 0; i < task.dependenciesCount; i++) {
        printf("%d ", task.dependencies[i]);
    }
    printf("\n");

    // Print a dotted line below each row
    dottedLineHorizontal();
    printf("\n");
}

/*
 * createTask asks user for input so i can call this around the program
 * taskArray - list of all tasks
 * userTasks - how many tasks the user wants
 */
void createTask(Task taskArray[MAX_TASKS], int userTasks) {
    // Now read each task
    for (int i = 0; i < userTasks; i++)
    {
        char taskName[100];

        printf("Please enter the name of task %d (use _ as spaces):\n", i + 1);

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
            scanf("%d", &taskArray[i].dependenciesCount);

            // for loop that stores dependencies inside
            for (int j = 0; j < taskArray[i].dependenciesCount; j++) { // make it j because of outter loop
                int dependent;
                printf("Enter dependent task no. (%d), note, first task is represented by pressing 1\n", j + 1);
                scanf("%d", &dependent);

                // now put the dependent in the list
                taskArray[i].dependencies[j] = dependent;
            }

            // mark ID
            taskArray[i].taskID = i + 1; // +1 for shifting index

            // Clear out leftover newline
            getchar();
        }
        else {
            printf("Invalid answer, try again.\n");
            return;
        }
    }
}

// Helper function that performs DFS on the dependency graph starting from taskIndex.
// visited[] marks tasks that are fully processed.
// curr[] marks tasks in the current recursion stack.
int checkCycle(Task taskArray[MAX_TASKS], int taskID, int visitedTasks[]) {
    printf("%d -> ", taskArray[taskID].taskID);
    visitedTasks[taskID] = 1; // make it as 1

    // Loop through all dependencies for the current task.
    for (int j = 0; j < taskArray[taskID].dependenciesCount; j++) {
        // Correctly obtain the dependency index.
        // Assuming dependencies are stored as 1-indexed values, convert them to 0-index.
        int depIndex = taskArray[taskID].dependencies[j] - 1;

        // Validate the dependency index to avoid out-of-bound errors.
        if (depIndex < 0 || depIndex >= MAX_TASKS) {
            printf("Invalid dependency index for task %d\n", taskID);
            continue;
        }

        // Recursively check the dependency.
        if (checkCycle(taskArray, depIndex, visitedTasks)) {
            // Optionally, print the dependency chain information.
            printf("Cycle detected at task %d (dependency of task %d)\n", depIndex + 1, taskID);
            return 1;
        }
    }

    return 0;
}


/*
 * checkCircularDependencies()
 * This function is responsible for checking if we have a dependency when
 * the user wants to add dependencies
 * to work on this, we need to traverse through all the dependencies
 *
 * taskArray - collection of tasks
 * taskCount - how many tasks user created
*  NOTE: we print the task name and NOT the raw dependencies
// Also, I don't agree with representing the tasks on index 0, it isn't user friendly
// When we prompt them to choose an index, we assume that their first task is task 1
return type is int (simulating bool, so instead of bool we return int)
 */
int printCircularDependencies(Task taskArray[MAX_TASKS], int taskCount) {
    int visited[taskCount];

    // Initialize both arrays to 0.
    for (int i = 0; i < taskCount; i++) {
        visited[i] = 0;
    }

    // Check each task for cycles.
    for (int i = 0; i < taskCount; i++) {
        if (checkCycle(i, visited, taskArray)) {
            printf("Circular dependency found starting at task %d.\n", i + 1);
            return 1;
        }
    }

    printf("No circular dependencies detected.\n");
    return 0;
}


/*
 * userInput() returns the number of tasks that were created.
 * We fix the lines that remove the newline in the user's taskName.
 */
int userInput(Task taskArray[MAX_TASKS])
{
    char ganttCreationChoice[100];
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
        // Set the dependencies arr
        taskArray[0].dependencies[0] = 1;
        taskArray[0].dependencies[2] = 2;

        strcpy(taskArray[1].taskName, "Test Task 2");
        taskArray[1].taskName[strcspn(taskArray[1].taskName, "\n")] = '\0';

        taskArray[1].startMonth = 4;
        taskArray[1].endMonth   = 5;
        taskArray[1].dependencies[0] = 2;
        taskArray[1].dependencies[2] = 3;

        strcpy(taskArray[2].taskName, "Test Task 3");
        taskArray[2].taskName[strcspn(taskArray[2].taskName, "\n")] = '\0';

        taskArray[2].startMonth = 7;
        taskArray[2].endMonth   = 2;
        // This test has no dependencies
        taskArray[2].dependencies[0] = 0;

        userTasks = 3;  // We only created one test task
    }
    // If "no" -> let user add tasks
    else if (strcmp(ganttCreationChoice, "no") == 0)
    {
        printf("How many tasks would you like to add? (1-%d)\n", MAX_TASKS);
        scanf("%d", &userTasks);

        // Validate the number of tasks.
        // if (userTasks < 1 || userTasks > MAX_TASKS)
        // {
        //     printf("User task amount is invalid, try again.\n");
        //     return 0; // no tasks
        // }

        // Clear out leftover newline after scanf
        getchar();

        createTask(taskArray, userTasks); // Function to get the tasks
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
void editTask_test_quit(Task taskArray[], int taskCount) {
    char task_i_want_to_edit[100];
    char new_task[100];
    char choice_to_continue_editing[10];

    char choice[10]; //so we can determine if user enters edit, if they do we will print out gantt again at the end

    //While loop that repeatedly ask user if they want to continue editing gantt
    while (true) {
        // Kept in while loop if you want to edit more tasks
        printf("If you wish to edit the Gantt please type 'edit'.\n");
        printf("If you wish to run a test, type 'test'.\n");
        printf("To exit, type 'quit' and press enter.\n");
        scanf("%s", choice);

        if (strcmp(choice, "edit") == 0) {
            // Kept in this if condition so that its declared and used when user wants to edit
            bool task_found = false; //Flag to check if task typed in was found in our list of tasks

            printf("Please enter the task name you wish to change exactly:\n");
            scanf(" %99s", task_i_want_to_edit); //sticking with scanf for taking the input as there is no need for fgets as we dont have to inlcude whitespace

            //Use for loop to iterate over tasks to find the one thats the same, then overwrite.
            for (int i = 0; i < taskCount; i++)
            {
                if (strcmp(task_i_want_to_edit, taskArray[i].taskName) == 0) // changed strcamp
                {
                    task_found = true;

                    printf("Please enter the new task name or write its old one:\n");
                    scanf("%99s", new_task); //stores new name for array or same
                    strcpy(taskArray[i].taskName, new_task); // overwrites taskname in array to our new task name

                    //exact same asa your previous code above, just asks again questions
                    printf("Start month (1-12):\n");
                    scanf("%d", &taskArray[i].startMonth);

                    printf("End month (1-12):\n");
                    scanf("%d", &taskArray[i].endMonth);

                    printf("Enter how many dependencies this task has:\n");
                    scanf("%d", &taskArray[i].dependenciesCount); // changed to dependencies count so its not reading into array

                    // Input new dependencies
                    for (int j = 0; j < taskArray[i].dependenciesCount; j++) { // make it j because of outter loop
                        int dependent;
                        printf("Enter dependent task no. (%d), note, first task is represented by pressing 1\n", j + 1);
                        scanf("%d", &dependent);
                        // now put the dependent in the list
                        taskArray[i].dependencies[j] = dependent;
                    }

                    printf("Task updated successfully!\n");
                    break;
                }
            }

            if (!task_found) {
                printf("Unrecognized choice. Exiting.\n");
            }

            // Put it outside for loop so it doesn't iterate over all tasks
            printf("Would you like to enter another task? Yes/No\n");
            scanf("%s", choice_to_continue_editing);

            if (strcmp(choice_to_continue_editing, "No") == 0) {
                printf("Quitting...\n");
                break;
            }


            else if (strcmp(choice, "quit") == 0) {
                printf("quitting...\n");
                break;
            }

            else {
                printf("Invalid choice. Exiting.\n");
            }
        }

        // User wants to test if there's dependencies
        else if (strcmp(choice, "test") == 0) {
            int circDep = 0; // means we don't have circular dependency
            circDep = checkCircularDependencies(taskArray, userTasks);
            printf("Value of circDep is %d\n", circDep);
        }
    }
}


