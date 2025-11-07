// Complete schedsim.c
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include "process.h"
#include "util.h"

// -------------------- Round Robin --------------------
void findWaitingTimeRR(ProcessType plist[], int n,int quantum) 
{ 
    int rem_bt[n];
    for(int i=0;i<n;i++){
        rem_bt[i] = plist[i].bt;
        plist[i].wt = 0;
    }

    int t = 0, done;

    do {
        done = 1;
        for(int i=0;i<n;i++){
            if(rem_bt[i] > 0){
                done = 0;
                if(rem_bt[i] > quantum){
                    t += quantum;
                    rem_bt[i] -= quantum;
                } else {
                    t += rem_bt[i];
                    plist[i].wt = t - plist[i].bt;
                    rem_bt[i] = 0;
                }
            }
        }
    } while(!done);
}

// -------------------- Shortest Job First --------------------
void findWaitingTimeSJF(ProcessType plist[], int n)
{ 
    int wt[n], bt_remaining[n];
    for(int i=0;i<n;i++) bt_remaining[i] = plist[i].bt;

    int completed = 0, t = 0;
    while(completed != n) {
        int idx = -1;
        int min_bt = INT_MAX;
        for(int i=0;i<n;i++){
            if(bt_remaining[i] > 0 && bt_remaining[i] < min_bt){
                min_bt = bt_remaining[i];
                idx = i;
            }
        }
        if(idx == -1) break;
        t += bt_remaining[idx];
        wt[idx] = t - plist[idx].bt;
        bt_remaining[idx] = 0;
        completed++;
    }

    for(int i=0;i<n;i++) plist[i].wt = wt[i];
    for(int i=0;i<n;i++) plist[i].tat = plist[i].bt + wt[i];
}

// -------------------- FCFS --------------------
void findWaitingTime(ProcessType plist[], int n)
{ 
    plist[0].wt = 0 + plist[0].art; 
    for (int i = 1; i < n ; i++) 
        plist[i].wt = plist[i-1].bt + plist[i-1].wt; 
}

void findTurnAroundTime(ProcessType plist[], int n)
{ 
    for (int i = 0; i < n; i++) 
        plist[i].tat = plist[i].bt + plist[i].wt; 
}

// -------------------- Priority Scheduling --------------------
int my_comparer(const void *this, const void *that)
{ 
    ProcessType *p1 = (ProcessType *)this;
    ProcessType *p2 = (ProcessType *)that;
    return p1->pri - p2->pri;
}

void findavgTimePriority(ProcessType plist[], int n) 
{ 
    qsort(plist, n, sizeof(ProcessType), my_comparer);
    findWaitingTime(plist, n);
    findTurnAroundTime(plist, n);
    printf("\n*********\nPriority Scheduling\n");
}

// -------------------- Average Time Calculations --------------------
void findavgTimeFCFS(ProcessType plist[], int n) 
{ 
    findWaitingTime(plist, n); 
    findTurnAroundTime(plist, n); 
    printf("\n*********\nFCFS Scheduling\n");
}

void findavgTimeSJF(ProcessType plist[], int n) 
{ 
    findWaitingTimeSJF(plist, n); 
    findTurnAroundTime(plist, n); 
    printf("\n*********\nSJF Scheduling\n");
}

void findavgTimeRR(ProcessType plist[], int n, int quantum) 
{ 
    findWaitingTimeRR(plist, n, quantum); 
    findTurnAroundTime(plist, n); 
    printf("\n*********\nRound Robin (Quantum=%d)\n", quantum);
}

// -------------------- Print Metrics --------------------
void printMetrics(ProcessType plist[], int n)
{
    int total_wt = 0, total_tat = 0; 
    float awt, att;
    
    printf("\tProcesses\tBurst time\tWaiting time\tTurn around time\n"); 
  
    for (int  i=0; i<n; i++) 
    { 
        total_wt += plist[i].wt; 
        total_tat += plist[i].tat; 
        printf("\t%d\t\t%d\t\t%d\t\t%d\n", plist[i].pid, plist[i].bt, plist[i].wt, plist[i].tat); 
    } 
  
    awt = ((float)total_wt / (float)n);
    att = ((float)total_tat / (float)n);
    
    printf("\nAverage waiting time = %.2f", awt); 
    printf("\nAverage turn around time = %.2f\n", att); 
}

// -------------------- Initialize Processes from File --------------------
ProcessType * initProc(char *filename, int *n) 
{
    FILE *input_file = fopen(filename, "r");
    if (!input_file) {
        fprintf(stderr, "Error: Invalid filepath\n");
        fflush(stdout);
        exit(0);
    }

    ProcessType *plist = parse_file(input_file, n);
    fclose(input_file);
    return plist;
}

// -------------------- Main --------------------
int main(int argc, char *argv[]) 
{ 
    if (argc < 2) {
        fprintf(stderr, "Usage: ./schedsim <input-file-path>\n");
        fflush(stdout);
        return 1;
    }

    int n;
    int quantum = 2;  // for RR

    ProcessType *proc_list;

    // FCFS
    n = 0;
    proc_list = initProc(argv[1], &n);
    findavgTimeFCFS(proc_list, n);
    printMetrics(proc_list, n);

    // SJF
    n = 0;
    proc_list = initProc(argv[1], &n);
    findavgTimeSJF(proc_list, n); 
    printMetrics(proc_list, n);

    // Priority
    n = 0; 
    proc_list = initProc(argv[1], &n);
    findavgTimePriority(proc_list, n); 
    printMetrics(proc_list, n);

    // Round Robin
    n = 0;
    proc_list = initProc(argv[1], &n);
    findavgTimeRR(proc_list, n, quantum); 
    printMetrics(proc_list, n);

    return 0; 
}
