// header file

// Make sure that we don't have duplicate header files
#ifndef GANTT_DISPLAY_H
#define GANTT_DISPLAY_H

#define MAX_TASKS 10 // Change how many songs each artist has
#define MAX_LENGTH 100 // Change how long each character can be

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Struct to store song-artist pairs
typedef struct {
    // If you change above constants then it will have an effect here
    char taskName[MAX_LENGTH];
    int startMonth;
    int endMonth;
    int dependencies;
    int taskID; // might want to use this for later
    // task (char (char/int), dependecy (int)
} Task;

// Function prototypes
void userInput(char ganttCreationChoice[100], Task taskArray[MAX_TASKS]);

#endif // SORT_AND_SHUFFLE_H
