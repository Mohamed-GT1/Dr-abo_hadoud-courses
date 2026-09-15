#include<iostream>
#include"QueueLine.h"

using namespace std;
int main() {

	QueueLine queue1("A0",10);


	queue1.IssueTicket();
	queue1.IssueTicket();
	queue1.IssueTicket();

	queue1.PrintQueueInfo();

	cout << "\n\n";

	queue1.PrintQueueTicketsLTR();
	cout << endl;
	queue1.PrintQueueTicketsRTL();

	queue1.PrintQueueTicketsDetails();
	cout << endl;

	cout << "\nafter serving a client\n";
	queue1.ServeClient();

	queue1.PrintQueueInfo();
	queue1.PrintQueueTicketsLTR();
	queue1.PrintQueueTicketsDetails();


	cout << "\nafter issueing 2 client tickets\n";
	queue1.IssueTicket();
	queue1.IssueTicket();

	queue1.PrintQueueInfo();
	queue1.PrintQueueTicketsLTR();
	queue1.PrintQueueTicketsDetails();




	return 0;
}