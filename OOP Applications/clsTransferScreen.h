#pragma once
#include "clsScreen.h";
#include "clsInputValidate.h";


class clsTransferScreen: protected clsScreen {


private:

	static void _PrintShortClientCard(clsBankClient Client, string ClientType) {

		cout << "\nClient Card \"" << ClientType <<  "\" :  " << endl;
		cout << "-------------------------------------------\n";
		cout << "Full Name      : " << Client.FullName() << endl;
		cout << "Acc.Number     : " << Client.FirstName << endl;
		cout << "Balance        : " << Client.AccountBalance << endl;
		cout << "-------------------------------------------\n\n";
	}
	
	static string _ReadAccountNumber(string Target) {

		string AccountNumber = "";
		cout << "Please enter The " << Target <<  "'s Account Number : ";
		AccountNumber = clsInputValidate::ReadString();

		while (!(clsBankClient::DoesClientExist(AccountNumber))) {
			cout << "Client doesn't exist, please enter a valid account number : ";
			AccountNumber = clsInputValidate::ReadString();
		}

		return AccountNumber;
	}


public:

	static void ShowTransferScreen() {

		_DrawScreenHeader("\t\t Transfer Screen");

		cout << "\n";

		string SenderAccountNumber, RecipientAccountNumber;
		double TransferdBalanceAmount = 0;


		// 1 - Get Sender Account Number.
		SenderAccountNumber = _ReadAccountNumber("Sender");
		clsBankClient Sender = clsBankClient::Find(SenderAccountNumber);
		_PrintShortClientCard(Sender, "Sender");
		cout << "\n";


		// 2 - Get Recipient Account Number.
		RecipientAccountNumber = _ReadAccountNumber("Recipient");
		clsBankClient Recipient = clsBankClient::Find(RecipientAccountNumber);
		_PrintShortClientCard(Recipient, "Recipient");
		cout << "\n";


		// 3 - Get The Balance.
		string ErrorMessage = "The Amount Excceds the available balance, Please enter a number less than " + to_string(Sender.AccountBalance) + " : ";

		cout << "Please Enter The Transfer Amount ? ";
		TransferdBalanceAmount = clsInputValidate::ReadDblNumberBetween(0, Sender.AccountBalance, ErrorMessage);


		char Confirmation = 'n';
		cout << "\nAre you sure that you wanna perform this operation ? [Y/N] ? ";
		cin >> Confirmation;

		if (tolower(Confirmation) == 'n') {
			cout << "\nTransfer procces has been canceld." << endl;
			return;
		}

		// Perform transfer process.

		if (Sender.Transfer(TransferdBalanceAmount, Recipient)) {

			cout << "\nTransfer has been done successfully" << endl;

			_PrintShortClientCard(Sender, "Sender");
			_PrintShortClientCard(Recipient, "Recipient");
		}
		else {
			cout << "\nTransfer has been canceld" << endl;
		}

		
	}
};

