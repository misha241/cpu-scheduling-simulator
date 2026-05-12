#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "task.h"
#include "list.h"
#include "cpu.h"
#include "schedulers.h"

struct node *taskList = NULL;

void add(char *name, int priority, int burst){
    Task *newTask = malloc(sizeof(Task));
    newTask->name = strdup(name);
    newTask->priority = priority;
    newTask->burst = burst;

    if (taskList == NULL) {
        insert(&taskList, newTask);
    } else{
        struct node *temp = taskList;
        while (temp->next != NULL){
            temp = temp->next;
        }
        insert(&(temp->next), newTask);
    }
}

Task *pickNextTask(){
    if (taskList == NULL){
        return NULL;
    }
    struct node *temp = taskList;
    struct node *shortest = temp;

    while (temp != NULL){
        if (temp->task->burst < shortest->task->burst){
            shortest = temp;
        }
        temp = temp->next;
    }
    return shortest->task;
}

void schedule() {
    int totalWait = 0;
    int totalTurn = 0;
    int totalResp = 0;
    int currentTime = 0;
    int done = 0;

    while (taskList != NULL){
        Task *next = pickNextTask();

        run(next, next->burst);

        int waitTime = currentTime;
        int turnTime = waitTime + next->burst;
        int respTime = waitTime;
        totalWait += waitTime;
        totalTurn += turnTime;
        totalResp += respTime;

        currentTime += next->burst;
        done++;
        delete(&taskList, next);
    }
    double avgWait = (double) totalWait / done;
    double avgTurn = (double) totalTurn / done;
    double avgResp = (double) totalResp / done;

    printf("\nAverage waiting time = %.2f\n", avgWait);
    printf("Average turnaround time = %.2f\n", avgTurn);
    printf("Average response time = %.2f\n", avgResp);
}