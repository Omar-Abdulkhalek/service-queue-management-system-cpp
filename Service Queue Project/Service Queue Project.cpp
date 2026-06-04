#include <iostream>
#include "clsQueueLine.h"
using namespace std;
int main()
{
	clsQueueLine PayBillsQueue("A0", 10);
	PayBillsQueue.IssueTicket();
	PayBillsQueue.IssueTicket();
	PayBillsQueue.IssueTicket();
	PayBillsQueue.IssueTicket();
	PayBillsQueue.IssueTicket();


	cout << "\n\nPayBills Queue Info:";
	PayBillsQueue.PrintInfo();
	PayBillsQueue.PrintTicketsLineRTL();
	PayBillsQueue.PrintTicketsLineLTR();

	PayBillsQueue.PrintAllTickets();
	PayBillsQueue.ServeNextClient();

	cout << "\n\nPayBills Queue Info After Serving One Client:";
	PayBillsQueue.PrintInfo();

	cout << "\n\nPayBills Queue Info After Serving three Client:";
	PayBillsQueue.ServeNextClient();
	PayBillsQueue.ServeNextClient();
	PayBillsQueue.PrintInfo();
	PayBillsQueue.PrintAllTickets();


	//PayBillsQueue.IssueTicket();

	PayBillsQueue.ServeNextClient();
	PayBillsQueue.PrintInfo();
	PayBillsQueue.PrintAllTickets();


	//PayBillsQueue.PrintSystemTicketsHistory();

	system("pause>0");
}

