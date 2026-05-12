#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "task.h"
#include "list.h"
#include "cpu.h"
#include "schedulers.h"

#define QUANTUM 10
struct node *taskList = NULL;

int *origBurst = NULL;
int *respStart = NULL;
int totalTasks = 0;
int maxTasks = 100;

void add(char *name, int priority, int burst){
    if(origBurst == NULL){
        origBurst = malloc(sizeof(int) * maxTasks);
        respStart = malloc(sizeof(int) * maxTasks);
        for (int j = 0; j < maxTasks; j++){
        respStart[j] = -1;
    }
    }
Task *newTask = malloc(sizeof(Task));
newTask->name = strdup(name);
newTask->priority = priority;
newTask->burst = burst;
newTask->tid = totalTasks;

origBurst[totalTasks] = burst;
totalTasks++;
if (taskList == NULL){
    insert(&taskList, newTask);
} else {
    struct node *temp = taskList;
    while (temp->next != NULL){
        temp = temp->next;
    }
    insert(&(temp->next), newTask);
}
}

void schedule(){
    int totalWait = 0;
    int totalTurn = 0;
    int totalResp = 0;
    int currentTime = 0;
    int done = 0;

    struct node *temp = taskList;
    while (taskList != NULL){
        if (temp == NULL){
            temp = taskList;
        }
        Task *curr = temp->task;
        int runFor = (curr->burst > QUANTUM) ? QUANTUM : curr->burst;

        if (respStart[curr->tid] == -1){
            respStart[curr->tid] = currentTime;
        }
        run(curr, runFor);
        currentTime += runFor;
        curr->burst -= runFor;

        if (curr->burst <= 0){
            int turnTime = currentTime;
            int waitTime = turnTime - origBurst[curr->tid];
            int respTime = respStart[curr->tid];

            totalWait += waitTime;
            totalTurn += turnTime;
            totalResp += respTime;
            done++;

            struct node *nextNode = temp->next;
            delete(&taskList, curr);
            free(curr->name);
            free(curr);
            temp = nextNode;
        } else{
            temp = temp->next;
        }
    }
    double avgWait = (double) totalWait / done;
    double avgTurn = (double) totalTurn / done;
    double avgResp = (double) totalResp / done;

    printf("\nAverage waiting time = %.2f\n", avgWait);
    printf("Average turnaround time = %.2f\n", avgTurn);
    printf("Average response time = %.2f\n", avgResp);

    free(origBurst);
    free(respStart);
}
