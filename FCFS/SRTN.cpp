#include <algorithm>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <iomanip>
#include <queue>
#include <string>
#include <vector>
using namespace std;

const int SWITCH_TIME = 2;

struct Process {
    int id = 0, arrival = 0, service = 0;
    int remaining = 0; 
    int completion = -1;
    int version = 0;  
};

enum EventType { COMPLETE = 0, ARRIVAL = 1, SWITCH_DONE = 2 };

struct Event {
    int time, type, proc, version;
    bool operator>(const Event& o) const {
        if (time != o.time) return time > o.time;
        if (type != o.type) return type > o.type;
        return proc > o.proc;
    }
};

enum State { IDLE, SWITCHING, RUNNING };

static bool readInput(const string& path, vector<Process>& procs) {
    ifstream in(path);
    if (!in) return false;
    int n;
    if (!(in >> n) || n < 0) return false;
    procs.resize(n);
    for (int i = 0; i < n; i++) {
        Process& p = procs[i];
        if (!(in >> p.id >> p.arrival >> p.service)) return false;
        p.remaining = p.service;
    }
    return true;
}

int main(int argc, char** argv) {
    string path = "input.txt";
    bool verbose = false;
    for (int i = 1; i < argc; i++) {
        string a = argv[i];
        if (a == "-v") verbose = true; else path = a;
    }

    vector<Process> procs;
    if (!readInput(path, procs)) {
        cerr << "Error: cannot read valid input from '" << path << "'\n";
        return 1;
    }
    const int n = (int)procs.size();

    priority_queue<Event, vector<Event>, greater<Event>> events;
    for (int i = 0; i < n; i++) events.push({procs[i].arrival, ARRIVAL, i, 0});

    vector<int> ready;         
    State state = IDLE;
    int running = -1, runStart = 0, remAtStart = 0;
    int done = 0, now = 0;
    long long totalExec = 0, totalSwitch = 0;

    auto log = [&](const string& s) { if (verbose) cerr << "t=" << setw(5) << now << "  " << s << "\n"; };

    while (done < n && !events.empty()) {
        now = events.top().time;                  
        while (!events.empty() && events.top().time == now) {
            Event e = events.top(); events.pop();
            Process& p = procs[e.proc];
            if (e.type == COMPLETE) {
                if (e.version != p.version) continue;    
                p.completion = now; p.remaining = 0; totalExec += p.service;
                state = IDLE; running = -1; done++;
                log("P" + to_string(p.id) + " completes");
            } else if (e.type == ARRIVAL) {
                if (p.service == 0) { p.completion = now; done++; log("P" + to_string(p.id) + " arrives (0 CPU, done)"); continue; }
                ready.push_back(e.proc);
                log("P" + to_string(p.id) + " arrives (cpu=" + to_string(p.service) + ")");
            } else { // SWITCH_DONE: dispatch the ready process with least remaining time
                int best = -1;
                for (int k = 0; k < (int)ready.size(); k++) {
                    const Process& a = procs[ready[k]];
                    if (best < 0) { best = k; continue; }
                    const Process& b = procs[ready[best]];
                    if (a.remaining < b.remaining ||
                        (a.remaining == b.remaining && ready[k] < ready[best])) best = k;
                }
                running = ready[best];
                ready.erase(ready.begin() + best);
                runStart = now; remAtStart = procs[running].remaining;
                state = RUNNING;
                events.push({now + remAtStart, COMPLETE, running, procs[running].version});
                log("P" + to_string(procs[running].id) + " runs (remaining=" + to_string(remAtStart) + ")");
            }
        }

        if (state == RUNNING && !ready.empty()) {
            int runRem = remAtStart - (now - runStart);
            int minRem = 1 << 30;
            for (int idx : ready) minRem = min(minRem, procs[idx].remaining);
            if (minRem < runRem) {              
                Process& p = procs[running];
                p.remaining = runRem; p.version++;       
                ready.push_back(running);
                log("P" + to_string(p.id) + " preempted (remaining=" + to_string(runRem) + ")");
                running = -1; state = IDLE;
            }
        }
        if (state == IDLE && !ready.empty()) {          
            state = SWITCHING;
            totalSwitch += SWITCH_TIME;
            events.push({now + SWITCH_TIME, SWITCH_DONE, -1, 0});
            log("context switch begins (" + to_string(SWITCH_TIME) + ")");
        }
    }

    int totalTime = 0;
    double sumWait = 0;
    for (const auto& p : procs) {
        totalTime = max(totalTime, p.completion);
        sumWait += (p.completion - p.arrival) - p.service;
    }
    double avgWait = n ? sumWait / n : 0.0;
    double eff = (totalExec + totalSwitch) ? 100.0 * totalExec / (double)(totalExec + totalSwitch) : 100.0;

    cout << fixed << setprecision(2);
    cout << "Shortest Remaining Time Next (SRTN) (preemptive):\n";
    cout << "  Total Time: " << totalTime << " time units\n";
    cout << "  Average Waiting Time: " << avgWait << " time units\n";
    cout << "  CPU Efficiency: " << eff << "%\n";
    for (const auto& p : procs) {
        cout << "  Process " << p.id << ":\n";
        cout << "    Service time = " << p.service << "\n";
        cout << "    Turnaround time = " << (p.completion - p.arrival) << "\n";
    }
    return 0;
}
