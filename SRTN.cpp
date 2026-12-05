#include <iostream>
#include <fstream>
#include <iomanip>

using namespace std;

struct Process {
    int id;
    int arrival;
    int service;
    int remaining;
    int completion;
};

int main() {
    ifstream inFile("input.txt");

    int n;
    inFile >> n;

    Process p[100];
    int total_exec_time = 0;

    //Use loop to store process information into array and sum CPU execution time
    for (int i = 0; i < n; i++) {
        inFile >> p[i].id >> p[i].arrival >> p[i].service;
        p[i].remaining = p[i].service;
        p[i].completion = 0;
        total_exec_time += p[i].service;
    }
    inFile.close();

    //Initial time keeping variables
    int clock = 0;
    int completed = 0;
    int total_switch_time = 0;
    int last_pid = -1;

    while (completed < n) {
        int shortest = -1;
        int min_rem = 999999;

        //Find process with shortest remaining time
        for (int i = 0; i < n; i++) {
            if (p[i].arrival <= clock && p[i].remaining > 0) {
                if (p[i].remaining < min_rem) {
                    min_rem = p[i].remaining;
                    shortest = i;
                }
            }
        }
        
        //If no current process add 1 unit of time to clock
        if (shortest == -1) {
            clock++;
            continue;
        }

        //Switching to different process add 2 units of time to clock and switch time
        if (last_pid != -1 && last_pid != p[shortest].id) {
            clock += 2;
            total_switch_time += 2;
            last_pid = -1;
            continue;
        }

        //Run shortest process for 1 unit of time
        last_pid = p[shortest].id;
        p[shortest].remaining--;
        clock++;

        //Record completion time if process is finished
        if (p[shortest].remaining == 0) {
            p[shortest].completion = clock;
            completed++;
        }
    }

    int total_time = clock;
    double total_wait_time = 0.0;

    for (int i = 0; i < n; i++) {
        int tat = p[i].completion - p[i].arrival;
        total_wait_time += (tat - p[i].service);
    }

    double avg_wait = total_wait_time / n;
    double cpu_eff = (total_exec_time * 100.0) / (total_exec_time + total_switch_time);

    cout << "Shortest Remaining Time Next (SRTN) (preemptive):" << endl;
    cout << "Total Time: " << total_time << " time units" << endl;
    cout << fixed << setprecision(2);
    cout << "Average Waiting Time: " << avg_wait << " time units" << endl;
    cout << "CPU Efficiency: " << cpu_eff << "%" << endl;

    for (int i = 0; i < n; i++) {
        int tat = p[i].completion - p[i].arrival;
        cout << "Process: " << p[i].id << endl;
        cout << "Service time = " << p[i].service << endl;
        cout << "Turnaround time = " << tat << endl;
    }

    return 0;
}