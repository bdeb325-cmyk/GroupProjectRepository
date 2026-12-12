#include <iostream>
#include <string>
#include <iomanip>
#include <vector>
#include <queue>
using namespace std;

class Process
{
public:
	int processID;
	//ID of the process//
	int priority;
	//Priority of the process//
	int arrivalTime;
	//Time at which the process arrives in the ready queue//
	int burstTime;
	//Time required by the process to complete its execution//



	int startTime = 0;
	//Time at which the process starts its execution//
	int completionTime = 0;
	//Time at which the process completes its execution//
	int currentTime = 0;
	//The current time the process is within its execution//
	bool inQueue = false;
	//checks if the process is in the queue//
	


	int turnaroundTime = 0;
	//Time taken by the process to complete its execution from the time of arrival//
	int waitingTime = 0;
	//Time spent by the process in the ready queue before it starts its execution//

	Process(int ID, int arrival, int rank, int burst) 
	{
		processID = ID;
		arrivalTime = arrival;
		priority = rank;
		burstTime = burst;
	}
};
void createProcesses(vector<Process>& processList)
{
	int processes = 0;
	int arrival = 0;
	int priority = 0;

	int burst = 0;
	cout << "How many Processes are there?" << endl;
	cin >> processes;
	for (int i = 0; i < processes; i++) 
	{
		cout << "Process: " << i + 1 << endl;
		cout << "What is the arrival time value?";
		cin >> arrival;
		cout << "What is the priotity value?";
		cin >> priority;
		cout << "What is the burst time value?";
		cin >> burst;

		processList.emplace_back(Process((i + 1), arrival, priority, burst));
	}
}
void endProcess(Process& process, double& TAT) 
{
	process.waitingTime = process.startTime - process.arrivalTime;
	process.turnaroundTime = process.completionTime - process.arrivalTime;

	TAT += process.turnaroundTime;
}
void FCFS(vector<Process> processList)
{
	double totalTime = 0;
	auto processes = processList.size();
	int completed = 0;
	bool isRunning = false;
	double totalTAT = 0;

	queue<Process> processQueue;

	/* Table Header Goes Here */
	cout << endl;
	cout << "First come, First Serve(in order of execution):" << endl;
	cout << endl;

	while (completed != processes)
	{
		for (Process& process : processList) 
		{
			if (totalTime == process.arrivalTime && !process.inQueue) 
			{
				processQueue.push(process);
				process.inQueue = true;
			}
		}
		if (!isRunning && !processQueue.empty()) 
		{
			processQueue.front().startTime = totalTime;
			isRunning = true;
		}

		if (isRunning && !processQueue.empty())
		{
			processQueue.front().currentTime++;
			if (processQueue.front().currentTime == processQueue.front().burstTime)
			{
				processQueue.front().completionTime = totalTime + 1;

				endProcess(processQueue.front(), totalTAT);

				
				

				cout << setw(15) << "Process: " << processQueue.front().processID <<
					setw(15) << " Start: " << processQueue.front().startTime << setw(15) << " End: " <<
					 processQueue.front().completionTime << setw(15) << " TAT: " <<
					 processQueue.front().turnaroundTime << endl << endl;
				
				

				processQueue.pop();

				completed++;
				isRunning = false;

			}
		}
		totalTime++;
	}
	double AverageTAT = totalTAT / processes;
	
	cout << "Average TAT: " << AverageTAT << endl;
	cout << "Total Time: " << totalTime << "Time units" << endl;
}
int main()
{
	vector<Process> processList;
	FCFS(processList);
}
