#include <iostream>
#include <fstream>
#include <queue>
#include <iomanip>

using namespace std;

// Store all the information related to one process.
struct Process {
    int number;
    int arrivalTime;
    int cpuTime;
    int turnaroundTime;
};

// Read processes from the input file and store them in the arrival queue in the order they appear.
bool loadProcesses(istream& input, queue<Process>& arrivals) {

    // The first number tells us how many processes to read.
    int count;

    // Check if the number of processes is valid.
    if (!(input >> count) || count <= 0) {
        return false;
    }

    // Read one process during each iteration.
    for (int i = 0; i < count; i++) {

        // Create a process to store the current row.
        Process process{};

        // Read the process ID, arrival time and CPU time.
        if (!(input >> process.number >> process.arrivalTime >> process.cpuTime)) {
            return false;
        }

        // Add the process to the back of the arrival queue.
        arrivals.push(process);
    }

    // All processes have been successfully loaded.
    return true;
}

// First Come First Served scheduling.
void runFCFS(queue<Process>& arrivals) {

    // Store processes that are waiting for the CPU.
    queue<Process> ready;

    // Store completed processes for the final analysis.
    queue<Process> finished;

    // Keep track of the current time.
    int currentTime = 0;

    // Keep track of the total time spent executing processes.
    int executionTime = 0;

    // Keep track of the total time spent switching processes.
    int switchingTime = 0;

    // Store the combined waiting time of all processes.
    double totalWaitingTime = 0;

    // Each context switch takes two time units.
    const int switchCost = 2;

    // Continue until both the arrival and ready queues are empty.
    while (!arrivals.empty() || !ready.empty()) {

        // If nobody is waiting, the CPU is idle.
        if (ready.empty()) {

            // Move the current time to the next process's arrival.
            currentTime = arrivals.front().arrivalTime;

            // Add the next arriving process to the ready queue.
            ready.push(arrivals.front());

            // Remove that process from the arrival queue.
            arrivals.pop();
        }
        else {

            // Add the context switching cost to the current time.
            currentTime = currentTime + switchCost;

            // Keep track of the total context switching time.
            switchingTime = switchingTime + switchCost;
        }

        // Select the first process from the ready queue.
        Process process = ready.front();

        // Remove the selected process from the ready queue.
        ready.pop();

        // Run the process until it finishes.
        currentTime = currentTime + process.cpuTime;

        // Add its CPU time to the total execution time.
        executionTime = executionTime + process.cpuTime;

        // Turnaround time is the (difference between completion time and arrival time).
        process.turnaroundTime = currentTime - process.arrivalTime;

        // Waiting time is the (turnaround time minus the time the process spent using the CPU).
        int waitingTime = process.turnaroundTime - process.cpuTime;

        // Add this process's waiting time to the total.
        totalWaitingTime = totalWaitingTime + waitingTime;

        // Store the completed process in the finished queue.
        finished.push(process);

        // Display the completion time to verify FCFS scheduling.
        cout << "Process " << process.number << " finished at " << currentTime << endl;

        // Move all processes that have arrived by the current time from the arrival queue into the ready queue.
        while (!arrivals.empty() && arrivals.front().arrivalTime <= currentTime) {
            ready.push(arrivals.front());
            arrivals.pop();
        }
    }
}
int main() {

    // Open the input file containing the process information.
    ifstream input("input.txt");

    // Create an arrival queue to store all incoming processes.
    queue<Process> arrivals;

    // Stop the program if the file cannot be opened or the process information cannot be read.
    if (!loadProcesses(input, arrivals)) {
        cerr << "Could not read input.txt." << endl;
        return 1;
    }

    // Call the function to perform FCFS scheduling.
    runFCFS(arrivals);

    return 0;
}