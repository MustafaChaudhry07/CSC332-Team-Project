#include <algorithm>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

const int SWITCH_TIME = 2;

struct Proc {
    int id = 0, arrival = 0, service = 0, remaining = 0, completion = -1;
};

int main(int argc, char** argv) {
    if (argc < 3) {
        cerr << "Usage: verify_all input.txt srtn|sjf|fcfs [output.txt] [--free-first] [--pick-at-end]\n";
        return 1;
    }
    string algo = argv[2];
    if (algo != "srtn" && algo != "sjf" && algo != "fcfs") {
        cerr << "Algorithm must be srtn, sjf or fcfs\n";
        return 1;
    }
    string outPath;
    bool freeFirst = false, pickAtEnd = false;
    for (int i = 3; i < argc; i++) {
        string a = argv[i];
        if (a == "--free-first") freeFirst = true;
        else if (a == "--pick-at-end") pickAtEnd = true;
        else outPath = a;
    }

    ifstream in(argv[1]);
    int n;
    if (!in || !(in >> n)) {
        cerr << "Cannot read input file\n";
        return 1;
    }
    vector<Proc> p(n);
    int done = 0;
    for (auto& x : p) {
        in >> x.id >> x.arrival >> x.service;
        x.remaining = x.service;
        if (x.service == 0) {
            x.completion = x.arrival;
            done++;
        }
    }

    int t = 0, running = -1, chosen = -1, switchLeft = 0, switches = 0;
    bool dispatched = false;
    enum { IDLE, SWITCHING, RUNNING } state = IDLE;

    auto better = [&](int a, int b) {
        if (algo == "srtn") {
            if (p[a].remaining != p[b].remaining) return p[a].remaining < p[b].remaining;
        } else if (algo == "sjf") {
            if (p[a].service != p[b].service) return p[a].service < p[b].service;
        }
        if (p[a].arrival != p[b].arrival && algo != "srtn") return p[a].arrival < p[b].arrival;
        return a < b;
    };
    auto pick = [&](bool skipRunning) {
        int best = -1;
        for (int i = 0; i < n; i++) {
            if (p[i].arrival > t || p[i].completion >= 0 || p[i].remaining <= 0) continue;
            if (skipRunning && i == running) continue;
            if (best < 0 || better(i, best)) best = i;
        }
        return best;
    };

    while (done < n) {
        if (state == RUNNING && algo == "srtn") {
            int best = pick(true);
            if (best >= 0 && p[best].remaining < p[running].remaining) {
                running = -1;
                state = IDLE;
            }
        }
        if (state == IDLE && pick(false) >= 0) {
            if (freeFirst && !dispatched) {
                running = pick(false);
                state = RUNNING;
            } else {
                state = SWITCHING;
                switchLeft = SWITCH_TIME;
                switches++;
                chosen = pick(false);
            }
            dispatched = true;
        }
        if (state == SWITCHING) {
            t++;
            if (--switchLeft == 0) {
                running = (algo == "srtn" || pickAtEnd) ? pick(false) : chosen;
                state = RUNNING;
            }
        } else if (state == RUNNING) {
            p[running].remaining--;
            t++;
            if (p[running].remaining == 0) {
                p[running].completion = t;
                done++;
                running = -1;
                state = IDLE;
            }
        } else {
            t++;
        }
    }

    long long exec = 0, totalTime = 0;
    double waitSum = 0;
    for (auto& x : p) {
        exec += x.service;
        totalTime = max<long long>(totalTime, x.completion);
        waitSum += (x.completion - x.arrival) - x.service;
    }
    double avgWait = n ? waitSum / n : 0.0;
    double eff = (exec + SWITCH_TIME * switches) ? 100.0 * exec / (exec + SWITCH_TIME * switches) : 100.0;

    cout << fixed << setprecision(2);
    cout << "Checker result for " << algo << ":\n";
    cout << "  Total Time: " << totalTime << "\n";
    cout << "  Average Waiting Time: " << avgWait << "\n";
    cout << "  CPU Efficiency: " << eff << "%\n";
    cout << "  Context switches: " << switches << "\n";

    if (outPath.empty()) return 0;

    ifstream out(outPath);
    if (!out) {
        cerr << "Cannot read " << outPath << "\n";
        return 1;
    }
    long long simTotal = -1;
    double simWait = -1, simEff = -1;
    vector<long long> turnaround;
    string line;
    while (getline(out, line)) {
        size_t eq = line.find(':');
        if (line.find("Total Time:") != string::npos && simTotal < 0) simTotal = stoll(line.substr(eq + 1));
        else if (line.find("Average Waiting Time:") != string::npos && simWait < 0) simWait = stod(line.substr(eq + 1));
        else if (line.find("CPU Efficiency:") != string::npos && simEff < 0) simEff = stod(line.substr(eq + 1));
        else if (line.find("Turnaround time =") != string::npos) turnaround.push_back(stoll(line.substr(line.find('=') + 1)));
    }

    int bad = 0;
    cout << "Comparison with " << outPath << ":\n";
    auto report = [&](const string& name, double sim, double chk, double tol) {
        bool ok = fabs(sim - chk) <= tol;
        cout << "  " << name << ": simulator " << sim << ", checker " << chk << (ok ? "  OK\n" : "  DIFFERENT\n");
        if (!ok) bad++;
    };
    report("Total Time", (double)simTotal, (double)totalTime, 0.0);
    report("Average Waiting Time", simWait, avgWait, 0.011);
    report("CPU Efficiency", simEff, eff, 0.011);
    if ((int)turnaround.size() != n) {
        cout << "  Process count: simulator " << turnaround.size() << ", expected " << n << "  DIFFERENT\n";
        bad++;
    } else {
        int wrong = 0;
        for (int i = 0; i < n; i++) {
            long long expected = p[i].completion - p[i].arrival;
            if (turnaround[i] != expected) {
                cout << "  Process " << p[i].id << " turnaround: simulator " << turnaround[i] << ", checker " << expected << "\n";
                wrong++;
            }
        }
        if (wrong == 0) cout << "  Turnaround times: all " << n << " match  OK\n";
        bad += wrong;
    }
    cout << (bad ? "  RESULT: FAIL\n" : "  RESULT: PASS\n");
    return bad ? 2 : 0;
}
