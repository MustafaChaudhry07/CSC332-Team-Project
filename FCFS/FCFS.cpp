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

int main() {

    // Open the input file.
    ifstream input("input.txt");

    // Create a queue to store incoming processes.
    queue<Process> arrivals;

    // Check if the processes were loaded successfully.
    if (!loadProcesses(input, arrivals)) {
        cerr << "Could not read input.txt." << endl;

        return 1;
    }

    // Display the number of processes loaded.
    cout << "Loaded " << arrivals.size() << " processes." << endl;

    // Display each process in its arrival order.
    while (!arrivals.empty()) {
        // Get the first process from the arrival queue.
        Process process = arrivals.front();

        cout << process.number << " " << process.arrivalTime << " " << process.cpuTime << endl;

        // Remove the displayed process from the queue.
        arrivals.pop();
    }

    return 0;
}