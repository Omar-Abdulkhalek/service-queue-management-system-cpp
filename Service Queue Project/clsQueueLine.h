#pragma once
#include"clsDate.h"
#include <queue>
class clsQueueLine
{

private:
	class clsTicket {
	private:
		string _Prefix;
		short _AverageWaitingTime;
		clsDate _SystemDatetime;
		int _WaitingClients;
		
	public:

		clsTicket(string Perfix, short AverageServiceTime, int WaitingClients) {
			_Prefix = Perfix;
			_AverageWaitingTime = AverageServiceTime * WaitingClients;
			_WaitingClients = WaitingClients;
			
		}

		void PrintTicketDetails(int TicketNumber) {
			cout << "\n\n--------------------------\n";
			cout << "\n\t  " << _Prefix << TicketNumber;
			cout << endl << endl;
			cout << "  " << _SystemDatetime.GetSystemDateandTime();
			cout << endl;
			cout << "  Waiting Clients = " << _WaitingClients;
			cout << endl;
			cout << "    Service Time In\n";
			cout << "     " << _AverageWaitingTime << " minutes";
			cout << "\n--------------------------\n\n";
		}

		void UpdateTicketWaitingClients(int NewWaitingClients) {
			_WaitingClients = NewWaitingClients;
		}

		void UpdateTicketWaitingTime(short NewWaitingTime) {
			_AverageWaitingTime = NewWaitingTime;
		}

		void UpdateTicketInfo(int NewWaitingClients, short NewWaitingTime) {
			UpdateTicketWaitingClients(NewWaitingClients);
			UpdateTicketWaitingTime(NewWaitingTime);
		}

	
	};

	queue <clsTicket> _QueueLine;
	queue <clsTicket> _SystemTicketsHistory;
	string _LinePrefix;
	short _AverageServiceTime;
	int _WaitingClients;
	short _ServedClients;
	short _TotalTickets;
public:

	clsQueueLine(string Prefix, short AverageTime) {
		_LinePrefix = Prefix;
		_AverageServiceTime = AverageTime;
		_WaitingClients = _QueueLine.size();
		_ServedClients = 0;
		_TotalTickets = 0;
	}

	void IssueTicket() {

		clsTicket GetTicket(_LinePrefix, _AverageServiceTime, _WaitingClients);
		_QueueLine.push(GetTicket);
		_SystemTicketsHistory.push(GetTicket);
		_TotalTickets++;
		_WaitingClients++;

		
	}

	void PrintInfo() {
		cout << "\n\n\n--------------------------\n";
		cout << "\n\tQueue Info\n";
		cout << "\n--------------------------\n";
		cout << "\n  Prefix           = " << _LinePrefix;
		cout << "\n  Total Tickets    = " << _TotalTickets;
		cout << "\n  Served Clients   = " << _ServedClients;
		cout << "\n  Waiting Clients  = " << _WaitingClients;
		cout << "\n\n--------------------------\n\n";
	}

	void PrintTicketsLineRTL() {
		if (_QueueLine.empty()) {
			cout << "\nNo Tickets\n";
			return;
		}
		cout << "\nTickets:  ";
		for (short i = 1; i <= _TotalTickets; i++) {
			cout << _LinePrefix << i << " <--  ";
		}
		cout << "\n";

	}

	void PrintTicketsLineLTR() {
		if (_QueueLine.empty()) {
			cout << "\nNo Tickets\n";
			return;
		}

		cout << "\nTickets:  ";
		for (short i = _TotalTickets; i >= 1; i--) {
			cout << _LinePrefix << i << " -->  ";
		}
		cout << "\n";
	}

	void PrintAllTickets() {
		if (_QueueLine.empty()) {
			cout << "\nNo Tickets\n";
			return;
		}
		queue <clsTicket> TempQueue = _QueueLine;
		cout << "\n\n\n       ---Tickets---";
		int TicketNumber = _TotalTickets - _WaitingClients + 1;
		while (!TempQueue.empty()) {
			TempQueue.front().PrintTicketDetails(TicketNumber);
			TempQueue.pop();
			TicketNumber++;
		}
	}

	void ServeNextClient() {
		if (_QueueLine.empty()) {
			return;
		}

		_QueueLine.pop();
		_WaitingClients--;
		_ServedClients++;

		queue <clsTicket> TempQueue = _QueueLine;
		queue <clsTicket> TempQueueAfterNewWaitingClients;
		int NewWaitingClientsForEveryTicket = 0;
		while (!TempQueue.empty()) {
			TempQueue.front().UpdateTicketInfo(NewWaitingClientsForEveryTicket, (NewWaitingClientsForEveryTicket * _AverageServiceTime));
			NewWaitingClientsForEveryTicket++;
			TempQueueAfterNewWaitingClients.push(TempQueue.front());
			TempQueue.pop();
		}
		_QueueLine = TempQueueAfterNewWaitingClients;
	}

	void PrintSystemTicketsHistory() {
		queue <clsTicket> TempQueue = _SystemTicketsHistory;
		int TicketNumber = 1;
		while (!TempQueue.empty()) {
			TempQueue.front().PrintTicketDetails(TicketNumber);
			TempQueue.pop();
			TicketNumber++;
		}
	}
};


