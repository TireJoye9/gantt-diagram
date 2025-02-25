#include "gantt.h"

// TODO: function that prints 1 single bar/line

/* 

0
Please enter the task name
Task_2
Start month (1-12):
5
End month (1-12):
8
Enter how many dependencies this task has
1
Enter dependent task
1
Please enter the task name
Task_3
Start month (1-12):
7
End month (1-12):
11
Enter how many dependencies this task has
2
Enter dependent task
1
Enter depende
*/

void userInput(char ganttCreationChoice[100], Task taskArray[MAX_TASKS]) {
    // Variable declarations
    int userTasks = 0;

    // Welcome message
    printf("Welcome to the Gantt Generator\n);
    Would you like to use the test example or create your on Gantt from scratch ? (yes or no)\n");
    fgets(ganttCreationChoice, sizeof(*ganttCreationChoice), stdin); // use fgets because i can specify how many characters to read int

    // If Yes
    if (strcmp(ganttCreationChoice, "yes") == 0) {
        // run function that creates template gantt display
        printf("You decided to create a template");
    }
    // else No
    else {
        // generate the clean display and promopt them for display
        
        // For now, let's pretend they didn't want a template
        // 
        printf("How many tasks would you like to add ? (1-10)\n");
        scanf("%d ", &userTasks);

        char taskName[100];

        // Validate the number of tasks.
        if (userTasks < 1 || userTasks > MAX_TASKS) {
            printf("User task amount is invalid, try again.\n");
            return 1;
        }

        else {
            // for loop creates the tasks, but sets their name to be "nothing", so we can modify it later
            for (int i = 0; i < userTasks; i++) {
                printf("Please enter the task name of %d\n", i + 1);
                if (fgets(taskName, sizeof(taskName), stdin) != NULL) {
                    strcpy(taskArray[i].taskName, taskName);
                    // TODO: might need to remove newline

                    // Ask about start-end month
                    printf("Start month (1-12):\n");
                    scanf("%d", &taskArray[i].startMonth);

                    // End month
                    printf("End month (1-12):\n");
                    scanf("%d", &taskArray[i].endMonth);

                    // Ask about dependency number
                    printf("Enter how many dependencies this task has\n");
                    scanf("%d", &taskArray[i].dependencies);
                }
                else {
                    printf("Invalid answer, try again");
                    return;
                }
            }
        }
    }
}

// make sure to ask user to edit tasks, probably do this in the function

// 