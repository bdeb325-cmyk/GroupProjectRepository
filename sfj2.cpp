#include <iostream>
#include <fstream>
#include <vector>
#include <iomanip>

using namespace std;

struct Process
{
    int pid;
    int arrivalTime;
    int burstTime;

    int completionTime = 0;
    int turnaroundTime = 0;
    int waitingTime = 0;
};

vector<Process> loadProcesses(const string& filename);
void SJF(vector<Process> processes, int switchTime);
void printResults(const vector<Process>& processes,
                  int switchTime);

vector<Process> loadProcesses(const string& filename)
{
    ifstream fin(filename);

    if (!fin)
    {
        cerr << "Error opening file: "
             << filename << endl;
        exit(1);
    }

    int n;
    fin >> n;

    vector<Process> processes(n);

    for (int i = 0; i < n; i++)
    {
        fin >> processes[i].pid
            >> processes[i].arrivalTime
            >> processes[i].burstTime;
    }

    fin.close();

    return processes;
}

void SJF(vector<Process> processes, int switchTime)
{
    int n = processes.size();
    int completed = 0;
    int currentTime = 0;

    vector<bool> done(n, false);

    while (completed < n)
    {
        int shortest = -1;

        for (int i = 0; i < n; i++)
        {
            if (!done[i] &&
                processes[i].arrivalTime <= currentTime)
            {
                if (shortest == -1 ||
                    processes[i].burstTime <
                    processes[shortest].burstTime)
                {
                    shortest = i;
                }
            }
        }

        // CPU idle
        if (shortest == -1)
        {
            currentTime++;
            continue;
        }

        currentTime += processes[shortest].burstTime;

        processes[shortest].completionTime =
            currentTime;

        processes[shortest].turnaroundTime =
            processes[shortest].completionTime -
            processes[shortest].arrivalTime;

        processes[shortest].waitingTime =
            processes[shortest].turnaroundTime -
            processes[shortest].burstTime;

        done[shortest] = true;
        completed++;

        // Add context-switch time except after the last process
        if (completed < n)
        {
            currentTime += switchTime;
        }
    }

    printResults(processes, switchTime);
}

void printResults(const vector<Process>& processes,
                  int switchTime)
{
    int totalTime = 0;
    int totalExecutionTime = 0;

    double totalWaitingTime = 0;

    for (const auto& p : processes)
    {
        totalExecutionTime += p.burstTime;
        totalWaitingTime += p.waitingTime;

        if (p.completionTime > totalTime)
        {
            totalTime = p.completionTime;
        }
    }

    int contextSwitches =
        static_cast<int>(processes.size()) - 1;

    int totalSwitchTime =
        contextSwitches * switchTime;

    double averageWaitingTime =
        totalWaitingTime / processes.size();

    double cpuEfficiency =
        (double)totalExecutionTime /
        (totalExecutionTime + totalSwitchTime)
        * 100.0;

    cout << fixed << setprecision(2);

    cout << "Shortest Job First (SJF) (non-preemptive):\n";

    cout << "  Total Time: "
         << totalTime
         << " time units\n";

    cout << "  Average Waiting Time: "
         << averageWaitingTime
         << " time units\n";

    cout << "  CPU Efficiency: "
         << cpuEfficiency
         << "%\n";

    for (const auto& p : processes)
    {
        cout << "  Process "
             << p.pid
             << ":\n";

        cout << "    Service time = "
             << p.burstTime
             << '\n';

        cout << "    Turnaround time = "
             << p.turnaroundTime
             << '\n';
    }
}

int main()
{
    vector<Process> processes =
        loadProcesses("input.txt");

    const int SWITCH_TIME = 2;

    SJF(processes, SWITCH_TIME);

    return 0;
}
