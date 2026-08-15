#pragma once
#include <string>
#include <iostream>
#include <stack>
#include <queue>
#include "clsDate.h"



using namespace std;


class Ticket {

	string _DateTime;
	short _TimeTobeServed;
	short  _WaitingClients;

public:

	string _Id;

	Ticket(string Id, short WaitingClients, short TimeTobeServed) {
		_Id = Id;
		_DateTime = clsDate::GetCurrentDateAndTime();
		_WaitingClients = WaitingClients;
		_TimeTobeServed = TimeTobeServed;
	}


	void Print() {
		cout << "\n\t\t\t-----------------------------\n";
		cout << "\n\t\t\t          " << _Id << endl;
		cout << "\n\t\t\t " << _DateTime << endl;
		cout << "\n\t\t\t Waiting Clients = " << _WaitingClients << endl;
		cout << "\n\t\t\t Served Time in Minuts = " << _TimeTobeServed << endl;
		cout << "\n\t\t\t-----------------------------\n";

	}

};



class clsQueueLine {

private:
	string _Prefix;
	queue <Ticket> _Tickets;
	
	int _TotalTickets;
	short _TimeToServeAClient;



public:
	clsQueueLine(string Prefix, short TimeToServeAClient) {
		_Prefix = Prefix;
		_TimeToServeAClient = TimeToServeAClient;
		_TotalTickets = 0;

	}

	int WaitingClients() {
		return _Tickets.size();
	}

	int ServedClients() {
		return _TotalTickets - WaitingClients();
	}

	void IssueTicket() {

		string TicketId = _Prefix + to_string(++_TotalTickets);
		int TimeToATicketBeServed = _TimeToServeAClient * WaitingClients();

		Ticket Ticket1(TicketId, WaitingClients(), TimeToATicketBeServed);

		_Tickets.push(Ticket1);

	}

	void ServeNextClient() {

		_Tickets.pop();
	}

	void PrintInfo() {
		cout << "\n\t\t\t-------------------------- " << endl;
		cout << "\t\t\t        Queue Info " << endl;
		cout << "\t\t\t-------------------------- " << endl;
		cout << "\t\t\t Prefix           = "<< _Prefix << endl;
		cout << "\t\t\t Total Ticktes    = "<< _TotalTickets << endl;
		cout << "\t\t\t Served Clients   = "<< ServedClients() << endl;
		cout << "\t\t\t Waiting Clients  = "<< WaitingClients() << endl;

	}

	void PrintAllTickets() {
		cout << "\n\n\t\t\t-------- Tickets ----------\n" << endl;
		queue <Ticket> TempTickets = _Tickets;

		while (!TempTickets.empty()) {
			TempTickets.front().Print();
			TempTickets.pop();
		}

	}


	void PrintTicketsLineRTL() {
		queue <Ticket> TempTickets = _Tickets;

		cout << "\n\n\t\t Tikets: ";

		while (!TempTickets.empty()) {
			cout << TempTickets.front()._Id << "  <--  ";
			TempTickets.pop();
		}
		cout << endl;

	}

	void PrintTicketsLineLTR() {

		// Reverse 
		queue <Ticket> TempTickets = _Tickets;
		stack <Ticket> StackTickets;

		while (!TempTickets.empty()) {
			StackTickets.push(TempTickets.front());
			TempTickets.pop();
		}



		cout << "\n\n\t\t Tikets: ";

		while (!StackTickets.empty()) {
			cout << StackTickets.top()._Id << "  -->  ";
			StackTickets.pop();
		}
		cout << endl;

	

	}
};

