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

	Process(int ID, int arrival, int burst) 
	{
		processID = ID;
		arrivalTime = arrival;
		//priority = rank;
		burstTime = burst;
	}
};
void createProcesses(vector<Process>& processList)
{
	int processID = 0;
	int arrivaltime = 0;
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
void endProcess(Process& process, double& TAT, double& totalWT) 
{
	process.waitingTime = process.turnaroundTime - process.burstTime;
	process.turnaroundTime = process.completionTime - process.arrivalTime;

	TAT += process.turnaroundTime;
	totalWT += process.waitingTime;
}
void FCFS(vector<Process> processList)
{
	double totalTime = 0;
	auto processes = processList.size();
	int completed = 0;
	bool isRunning = false;
	double totalTAT = 0;
	double totalWT = 0;
	double totalExecutiontime = 0;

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

				endProcess(processQueue.front(), totalTAT, totalWT);

				
				

				processQueue.pop();

				completed++;
				isRunning = false;

			}
		}
		totalTime++;
		totalExecutionTime++
	}
	double AverageTAT = totalTAT / processes;
cout << "Total Time: " << totalTime << " Time units" << endl;
cout << "Average Waiting Time: " << (totalWT) / processes << " Time units" << endl;
cout << "CPU Efficiency: " << (totalExecutiontime / totalTime)*100 << "%" << endl;
for (Process& process : processList)
{
	cout << "Process: " << process.processID << endl;
	cout << "Service Time: " << process.burstTime << endl;
	cout << "Turnaround Time: " << process.turnaroundTime << endl;
}
}
int main()
{
	vector<Process> processList;
	FCFS(processList);
}
