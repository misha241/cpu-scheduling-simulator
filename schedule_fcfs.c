#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "task.h"
#include "list.h"
#include "cpu.h"
#include "schedulers.h"

struct node *taskList = NULL;

void add(char *name, int priority, int burst) {
    Task *newTask = malloc(sizeof(Task));
    newTask->name = strdup(name);
    newTask->priority = priority;
    newTask->burst = burst;
    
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
    struct node *temp = taskList;
    int totalWait = 0;
    int totalTurn = 0;
    int totalResp = 0;
    int currentTime = 0;
    int done = 0;
    while (temp != NULL){
        int waitTime = currentTime;
        int turnTime = waitTime + temp->task->burst;
        int respTime = waitTime;

        run(temp->task, temp->task->burst);

        totalWait += waitTime;
        totalTurn += turnTime;
        totalResp += respTime;

        currentTime += temp->task->burst;
        temp = temp->next;
        done++;
    }
    double avgWait = (double) totalWait / done;
    double avgTurn = (double) totalTurn / done;
    double avgResp = (double) totalResp / done;

    printf("\nAverage waiting time = %.2f\n", avgWait);
    printf("Average turnaround time = %.2f\n", avgTurn);
    printf("Average response time = %.2f\n", avgResp);
}