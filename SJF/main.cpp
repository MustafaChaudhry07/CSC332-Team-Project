//
//  main.cpp
//  csc332_final_project
//
//  Created by Bilin on 12/9/26.
//
#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
using namespace std;

const int SWITCH_TIME = 2;   // switch time unit = 2
const int ARRIVAL = 0;       // arrival
const int COMPLETION = 1;    // completion


int pid[100];   // ID
int at[100];    // Arrival time
int st[100];    // Serves time
int ct[100];    // Completion time
int tat[100];   // TAT
int wt[100];    // Waiting time


int eTime[100]; // event time
int eType[100];
int eProc[100];
int eventCount = 0;

int ready[100];   // ready queue
int readyCount = 0;

bool cpuBusy = false;     // CPU busy or not
int currentTime = 0;
int totalSwitch = 0;

// add process in to event, after finish, we can delete event
void addEvent(int time, int type, int proc) {
    eTime[eventCount] = time;
    eType[eventCount] = type;
    eProc[eventCount] = proc;
    eventCount++;
}

// find the earlies event
int findEarliest() {
    int best = 0;
    for (int i = 1; i < eventCount; i++) {
        if (eTime[i] < eTime[best]) {
            best = i;
        } else if (eTime[i] == eTime[best]) {
            if (eType[i] < eType[best]) {
                best = i;
            } else if (eType[i] == eType[best] && eProc[i] < eProc[best]) {
                best = i;
            }
        }
    }
    return best;
}

// remove the finished event
void removeEvent(int idx) {
    eventCount--;
    eTime[idx] = eTime[eventCount];
    eType[idx] = eType[eventCount];
    eProc[idx] = eProc[eventCount];
}

// find the shortes serves time in the ready queue
void dispatch() {
    // if serves time is the same, depands on their arrival time
    int best = 0;
    for (int i = 1; i < readyCount; i++) {
        if (st[ready[i]] < st[ready[best]]) {
            best = i;
        }
    }
    
    // the next process in queue
    int p = ready[best];

    // 把它从就绪队列删掉（后面的元素往前挪一格，保持顺序）
    for (int i = best; i < readyCount - 1; i++) {
        ready[i] = ready[i + 1];
    }
    readyCount--;
    
    totalSwitch++;
    cpuBusy = true;    // CPU busy
    // current time + 2(swithch time) + st
    addEvent(currentTime + SWITCH_TIME + st[p], COMPLETION, p);
}

int main(int argc, char* argv[]) {
    // open file
    string filename = "input.txt";

    ifstream file(filename);
    
    //error message
    if (!file.is_open()) {
        cout << "Cannot open file: " << filename<< endl;
        return 1;
    }
    //check nums of process is less than 100
    int n;
    file >> n;
    if (!file || n <= 0 || n > 100) {
        cout << "Invalid number of processes in file (must be 1-100)." << endl;
        return 1;
    }

    // Read id, arrival, serves time
    for (int i = 0; i < n; i++) {
        file >> pid[i] >> at[i] >> st[i];
        if (!file) {
            cout << "Error reading process number " << i + 1 << " from file." << endl;
            return 1;
        }
        // arrival and serves time has to larger 0
        if (at[i] < 0 || st[i] <= 0) {
            cout << "Invalid data for P" << pid[i]
                 << ": arrival time must be >= 0 and service time must be > 0." << endl;
            return 1;
        }
    }
    file.close();

    // put every process into event function
    for (int i = 0; i < n; i++) {
        addEvent(at[i], ARRIVAL, i);
    }

    int finished = 0;   //
    int totalService = 0;

    // loop when finished less than total process
    while (finished < n) {
        currentTime = eTime[findEarliest()];

        // process current event
        while (eventCount > 0 && eTime[findEarliest()] == currentTime) {
            int idx = findEarliest();
            int type = eType[idx];
            int p = eProc[idx];
            removeEvent(idx);

            if (type == ARRIVAL) {
                // process arrive，ready queue incress
                ready[readyCount] = p;
                readyCount++;
            } else {
                // calculate time
                ct[p] = currentTime;
                tat[p] = ct[p] - at[p];
                wt[p] = tat[p] - st[p];
                totalService += st[p];
                finished++;
                cpuBusy = false;
            }
        }

        // If cpu is idle
        if (cpuBusy == false && readyCount > 0) {
            dispatch();
        }
    }

    //Result Formatting
    cout << "\nPID\tArrival\tService\tCompletion\tTurnaround\tWaiting\n";
    double totalWT = 0;
    for (int i = 0; i < n; i++) {
        cout << "P" << pid[i] << setw(8) << at[i] << setw(8) << st[i] << setw(10)
             << ct[i] << setw(12) << tat[i] << setw(10) << wt[i] << endl;
        totalWT += wt[i];
    }

    int totalSwithtime = totalSwitch *2;
    
    double efficiency = (double)totalService / (totalService + totalSwithtime);

    cout << "\nTotal time = " << currentTime << endl;
    cout << "Average waiting time = " << totalWT / n << endl;
    cout << "CPU efficiency = " << efficiency * 100 << "%" << endl;
    
    return 0;
}



