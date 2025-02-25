#include "gantt.h"

// TODO: function that prints 1 single bar/line

void DottedLineHorizontal(void)//same as function below but prints dotted line
{
    for (int i = 0; i < 20; i++)5 dashes 20 times
    {
    printf("-----");
    }
}


//Creates horizontal line for chart,can be changed easily by altering loop,
void LineHorizontal(void) //total amount depends on how long we make gant chart.
{
    for (int i = 0; i < 20; i++)//5 underscores 20 times
    {
    printf("_____");
    }
}

//Just prints out 3 X's indicator that there is a task on that month
void Task(void)
{
	for (int i = 0; i < 3; i++)
	{
		printf("X");
	}

}

//function just for white space (5 characters long)
void NoTask();
{
    printf("     ")
}

/*what i was thinking we could set up a conditional loop like
printf("Clean Car")
for (int i = 1; i < 12; i++)   The months we have we will create an enum variable  
 if (task_1 == i)               e.g enum Months = {january = 1, Febuary, March, April etc}
    {
        task();
    }
    else()
    Notask();
*/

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
Enter dependent task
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
                    remove_newline_ch(taskarray[i]);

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

//Created function to remove newline, if you think its uncessary just copy, and delete function.
void remove_newline_ch(char *line)
{
    int new_line = strlen(line) -1;
    if (line[new_line] == '\n')
        line[new_line] = '\0';
}


// make sure to ask user to edit tasks, probably do this in the function
//Function regarding user requesting an edit, can change argument if needed.
//Finish Off TODO:
void EditTask(void)
{
    //to store users choice to edit or not
    char choice[10];
    	//Prompt
    printf("If you wish to edit the Gantt please type ''edit''  /  If you wish to run a test, type ''test'' or to 
    exit, type ''quit'' and then press enter to execute your option.");

    scanf("%s", choice); //change to fgets

    if (strcasecmp(choice, "edit")) //ignores case so we dont need to change to lower or upper
    {
        //Code regarding editing tasks will be in here
        printf("Please enter the task name you wish to change exactly");
        scanf();//change to fgets

        printf("Please enter the new task name or write its old one");
        scanf(); //change to fgets
    }
    else
    {
        //Exits the function
        return 0;
    }


}
// 


