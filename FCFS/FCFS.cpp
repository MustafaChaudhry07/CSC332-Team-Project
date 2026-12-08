// FCFS.cpp : This file contains the 'main' function. Program execution begins and ends there.

#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

// In order to keep ID, arrival time, and CPU time for one process together.
struct Process {
    int number;
    int arrivalTime;
    int cpuTime;
};

// Read all the processes in the order they appear in the input file.
bool loadProcesses(istream& input, vector<Process>& processes) {

    // The first line tells us how many process rows to read.
    int processCount;

    if (!(input >> processCount) || processCount <= 0) {
        return false;
    }

    // Read one row per loop and add it to the list.
    for (int i = 0; i < processCount; i++) {
        Process process{};

        // Read the three values in the same orderas the input file.
        if (!(input >> process.number >> process.arrivalTime >> process.cpuTime)) {
            return false;
        }
        // Add this process to the end of the list.
        processes.push_back(process);
    }
    return true;
}

int main()
{
	// Open the input file and create a list for the processes.
	ifstream input("input.txt");
	vector<Process> processes;

	// Read the file and stop if file cannot be read.
	if (!loadProcesses(input, processes)) {
		cerr << "Could not read input.txt.\n";
		return 1;
	}

	// Print the count and each row to check that the file loaded correctly.
	cout << "Loaded " << processes.size() << " processes.\n";
	for (const Process& process : processes) {
		cout << process.number << " " << process.arrivalTime << " " << process.cpuTime << "\n";
	}

	return 0;
}

