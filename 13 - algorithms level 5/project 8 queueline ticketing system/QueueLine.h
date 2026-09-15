#pragma once
#include<iostream>
#include"Date.h"
#include<queue>
#include<stack>

using namespace std;

class QueueLine
{
public:
	class Ticket {
	public:
		int index;
		string prefix;
		string DateAndTime;
		int TimeToServe;
		int waitingClients;
		string ticketNumber;
	
		Ticket(int index_ , string prefix_ , string dateAndTime_ ,int waitingClients_ ,int timeToServe_) {
			index = index_;
			prefix = prefix_;
			DateAndTime = dateAndTime_;
			TimeToServe = timeToServe_;
			waitingClients = waitingClients_;

			ticketNumber = prefix + to_string(index);
		}

		void PrintTicket() {
			cout << "\n=========================\n";
			cout << "\t ticket info\n";
			cout << "=========================\n";
			cout << "\t"<<ticketNumber << endl;
			cout << "\t" << DateAndTime << endl;
			cout << "\twaiting Clients : " << waitingClients << endl;
			cout << "\tserve in  : " << TimeToServe << endl;
			cout << "=========================\n";
		}
	};
	
	string prefix;
	int timeToServe;
	int ticketCounter;
	queue<Ticket> myQueue;
	int waitingClients;
	int servedClients;

	QueueLine(string prefix,int servTime) {
		this->prefix = prefix;
		this->timeToServe = servTime;
		ticketCounter = 0;
		waitingClients = 0;
		servedClients = 0;
	}

	void IssueTicket() {
		ticketCounter++;
		string DateAndTime = Date::GetCurrentDateAndTimeString();

		Ticket ticket(ticketCounter, prefix, DateAndTime, waitingClients, timeToServe * waitingClients);
		myQueue.push(ticket);
		waitingClients++;
		
	}

	void ServeClient() {
		if (waitingClients == 0)
		{
			cout << "\nthere are no clients waiting to be served \n";
			return;
		}
		myQueue.pop();
		waitingClients--;
		servedClients++;
		
		
	}

	void PrintQueueInfo() {
		cout << "\n=============================\n";
		cout << "\t Queue info\n";
		cout << "=============================\n";
		cout << "prefix          : " << prefix<<endl;
		cout << "total tickets   : " << ticketCounter<<endl;
		cout << "served clients  : " << servedClients << endl;
		cout << "waiting Clients : " << waitingClients << endl;
		cout << "=============================\n";
	}

	void PrintQueueTicketsDetails() {
		queue<Ticket> temp = myQueue;
		while (!temp.empty()) {
			temp.front().PrintTicket();
			temp.pop();
		}
	}
	void PrintQueueTicketsRTL() {

		cout << "the tickets from right to left : ";
		queue<Ticket> temp = myQueue;
		while (!temp.empty()) {
			cout<<temp.front().ticketNumber<<"<-";
			temp.pop();
		}
		cout << "\b\b  \b\b";
	}
	
	void PrintQueueTicketsLTR() {

		cout << "the tickets from left to right : ";
		stack<Ticket>  tempStack;
		queue<Ticket> tempQueue = myQueue;

		while (!tempQueue.empty()) {
			tempStack.push(tempQueue.front());
			tempQueue.pop();
		}

		while (!tempStack.empty()) {
			cout << tempStack.top().ticketNumber << "->";
			tempStack.pop();
		}
		cout << "\b\b  \b\b";
		
	}

	


};

