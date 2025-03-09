// gantt.c
#include <stdbool.h>

#include "gantt.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_LINE_LENGTH 110 // Called in for loop
                            // Easier to change than loop iterations

typedef enum {
    JANUARY = 1,
    FEBRUARY,
    MARCH,
    APRIL,
    MAY,
    JUNE,
    JULY,
    AUGUST,
    SEPTEMBER,
    OCTOBER,
    NOVEMBER,
    DECEMBER
} Month;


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
void printCenteredString(const char *text, int width)
{
    int len = strlen(text); // Grab length of string

    // If text is bigger than (or exactly) the column width, just print it
    if (len >= width) {
        printf("%.*s", width, text); // print up to 'width' chars
                                    // Star notation takes total characters to print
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
    if (task.dependenciesCount > 0) {
        for (int i = 0; i < task.dependenciesCount; i++) {
            printf("%d ", task.dependencies[i]);
        }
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


/*
 * taskArray - collection of tasks
 * taskIndex - what task we're currently looking at in the taskArray
 * visited - our array of tasks we've seen/haven't seen
 */
int checkCycle(Task taskArray[MAX_TASKS], int taskIndex , int visited[]) {
    /*
     * DEPENDENCY LEGEND
     * 0 = haven't seen this task
     * 1 = we've seen this task before (DEPENDENCY!)
     * 2 = task processed
     */


    // Set current task to 1, currently looking at it
    visited[taskIndex] = 1;
    printf("%d -> ", taskArray[taskIndex].taskID);

    // Loop through all dependencies for the current task.
    for (int j = 0; j < taskArray[taskIndex].dependenciesCount; j++) {
        // convert dependencies to 0-index because of for loop
        int depIndex = taskArray[taskIndex].dependencies[j] - 1;
        // if we haven't seen this dependency before
        if (visited[depIndex] == 0) {
            // if we have a dependency
            checkCycle(taskArray, depIndex, visited);
        }
        // if we've seen this task before, we have a dependency
        else {
            printf("\nCycle detected at task %d\n", taskArray[depIndex].taskID);
            ASCIIArt();
            return 1;
        }
    }

    // Mark the task as fully processed
    visited[taskIndex] = 2;
    return 0;
}
/*
 * taskArray - collection of tasks
 * taskSize - how many tasks user created
 */
void printCircularDependencies(Task taskArray[MAX_TASKS], int taskSize) {
    int visited[MAX_TASKS] = {0};

    // Check each task for cycles.
    for (int i = taskSize - 1; i >= 0; i--) {
        if (visited[i] == 0) {
            // If a cycle is detected, the recursive function prints the correct task
            if (checkCycle(taskArray, i, visited)) {
                return;
            }
        }
    }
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

        // Task 1
        strcpy(taskArray[0].taskName, "Unload_Dishwasher");
        taskArray[0].startMonth = JANUARY;
        taskArray[0].endMonth   = FEBRUARY;
        taskArray[0].taskID     = 1;
        taskArray[0].dependenciesCount = 0;

        // Task 2
        strcpy(taskArray[1].taskName, "Fold_Laundry");
        taskArray[1].startMonth = FEBRUARY;
        taskArray[1].endMonth   = MARCH;
        taskArray[1].taskID     = 2;
        taskArray[1].dependenciesCount = 1;
        taskArray[1].dependencies[0] = 1;

        // Task 3
        strcpy(taskArray[2].taskName, "Take_Out_Trash");
        taskArray[2].startMonth = MARCH;
        taskArray[2].endMonth   = MAY;
        taskArray[2].taskID     = 3;
        taskArray[2].dependenciesCount = 2;
        taskArray[2].dependencies[0] = 1;
        taskArray[2].dependencies[1] = 2;

        // Task 4
        strcpy(taskArray[3].taskName, "Read_15_Minutes");
        taskArray[3].startMonth = MAY;
        taskArray[3].endMonth   = JUNE;
        taskArray[3].taskID     = 4;
        taskArray[3].dependenciesCount = 1;
        taskArray[3].dependencies[0] = 3;

        // Task 5
        strcpy(taskArray[4].taskName, "Homework");
        taskArray[4].startMonth = JUNE;
        taskArray[4].endMonth   = AUGUST;
        taskArray[4].taskID     = 5;
        taskArray[4].dependenciesCount = 0;

        // Task 6
        strcpy(taskArray[5].taskName, "Workout");
        taskArray[5].startMonth = AUGUST;
        taskArray[5].endMonth   = SEPTEMBER;
        taskArray[5].taskID     = 6;
        taskArray[5].dependenciesCount = 2;
        taskArray[5].dependencies[0] = 4;
        taskArray[5].dependencies[1] = 5;

        // Task 7
        strcpy(taskArray[6].taskName, "Feed_Dog");
        taskArray[6].startMonth = SEPTEMBER;
        taskArray[6].endMonth   = OCTOBER;
        taskArray[6].taskID     = 7;
        taskArray[6].dependenciesCount = 1;
        taskArray[6].dependencies[0] = 6;

        // Task 8
        strcpy(taskArray[7].taskName, "Make_Bed");
        taskArray[7].startMonth = SEPTEMBER;
        taskArray[7].endMonth   = NOVEMBER;
        taskArray[7].taskID     = 8;
        taskArray[7].dependenciesCount = 1;
        taskArray[7].dependencies[0] = 7;

        // Task 9
        strcpy(taskArray[8].taskName, "Brush_Teeth");
        taskArray[8].startMonth = NOVEMBER;
        taskArray[8].endMonth   = DECEMBER;
        taskArray[8].taskID     = 9;
        taskArray[8].dependenciesCount = 1;
        taskArray[8].dependencies[0] = 5;

        // Task 10
        strcpy(taskArray[9].taskName, "Play_Video_Games");
        taskArray[9].startMonth = DECEMBER;
        taskArray[9].endMonth   = JANUARY;  // Wraps around to January
        taskArray[9].taskID     = 10;
        taskArray[9].dependenciesCount = 2;
        taskArray[9].dependencies[0] = 8;
        taskArray[9].dependencies[1] = 9;

        userTasks = 10;  // Number of tasks created
    }
    // If "no" -> let user add tasks
    else if (strcmp(ganttCreationChoice, "no") == 0)
    {
        printf("How many tasks would you like to add? (1-%d)\n", MAX_TASKS);
        scanf("%d", &userTasks);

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
void editTask_test_quit(Task taskArray[], int taskSize) {
    char task_i_want_to_edit[100];
    char new_task[100];
    char choice_to_continue_editing[10];

    char choice[10]; //so we can determine if user enters edit, if they do we will print out gantt again at the end

    //While loop that repeatedly ask user if they want to continue editing gantt
    while (true) {
        // Kept in while loop if you want to edit more tasks
        printf("\nIf you wish to edit the Gantt please type 'edit'.\n");
        printf("If you wish to run a test, type 'test'.\n");
        printf("To exit, type 'quit' and press enter.\n");
        scanf("%s", choice);

        if (strcmp(choice, "edit") == 0) {
            // Kept in this if condition so that its declared and used when user wants to edit
            bool task_found = false; //Flag to check if task typed in was found in our list of tasks

            printf("Please enter the task name you wish to change exactly:\n");
            scanf(" %99s", task_i_want_to_edit); //sticking with scanf for taking the input as there is no need for fgets as we dont have to inlcude whitespace

            //Use for loop to iterate over tasks to find the one thats the same, then overwrite.
            for (int i = 0; i < taskSize; i++)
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

                    // Now see if they want to check for dependencies with new task
                    printf("Task updated successfully! Would you like to check for circular dependencies? [yes] [no] \n");
                    scanf("%s", choice);
                    if (strcmp(choice, "yes") == 0) {
                        printCircularDependencies(taskArray, taskSize);
                    }
                    else if (strcmp(choice, "no") == 0) {
                        break;
                    }
                }
            }

            if (!task_found) {
                printf("Unrecognized choice. Exiting.\n");
            }

            // Put it outside for loop so it doesn't iterate over all tasks
            printf("Would you like to enter another task? [yes] [no] \n");
            scanf("%s", choice_to_continue_editing);

            if (strcmp(choice_to_continue_editing, "no") == 0) {
                printf("Quitting...\n");
                break;
            }
        }

        else if (strcmp(choice, "quit") == 0) {
            printf("quitting...\n");
            break;
        }

        // User wants to test if there's dependencies
        else if (strcmp(choice, "test") == 0) {
            printCircularDependencies(taskArray, taskSize);
        }

        else {
            printf("Invalid choice. Exiting.\n");
        }

    }
}

void ASCIIArt() {
    printf("        .\n");
    printf("     .;;............ ..\n");
    printf("   .;;;;::::::::::::..\n");
    printf("    ':;;:::::::::::: . .\n");
    printf("      ':\n");
}

