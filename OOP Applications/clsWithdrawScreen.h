#pragma once
#include "clsScreen.h";
#include "clsInputValidate.h";
#include "clsBankClient.h";

class clsWithdrawScreen : protected clsScreen {


	static void _PrintClient(clsBankClient Client) {
		cout << "Client Card " << endl;
		cout << "-------------------------------------------";
		cout << "\nFirst Name     : " << Client.FirstName << endl;
		cout << "Last Name      : " << Client.LastName << endl;
		cout << "Full Name      : " << Client.FullName() << endl;
		cout << "Email          : " << Client.Email << endl;
		cout << "Phone Number   : " << Client.PhoneNumber << endl;
		cout << "Account Number : " << Client.AccountNumber() << endl;
		cout << "Pin Code       : " << Client.PinCode << endl;
		cout << "Balance        : " << Client.AccountBalance << endl;

		cout << "-------------------------------------------\n\n";

	}

	static string _ReadAccountNumber() {

		string AccountNumber = "";
		cout << "Please enter The Account Number : ";
		AccountNumber = clsInputValidate::ReadString();

		while (!(clsBankClient::DoesClientExist(AccountNumber))) {
			cout << "Client with a [" << AccountNumber << "] doesn't exist, please enter a valid account number : ";
			AccountNumber = clsInputValidate::ReadString();
		}

		return AccountNumber;
	}


public:

	static void ShowWithdrawScreen() {

		_DrawScreenHeader("\t\t Withdraw Screen");

		string AccountNumber = _ReadAccountNumber();
		clsBankClient Client = clsBankClient::Find(AccountNumber);

		_PrintClient(Client);

		cout << "\nHow much money would you like to withdraw ? ";
		double WithdrawAmount = clsInputValidate::ReadDblNumber();

		if (WithdrawAmount > Client.AccountBalance) {
			cout << "\nThe withdraw amount excceds the account balance." << endl;
			return;
		}

		char confirmation = 'n';
		cout << "\nAre you sure that you wanna perform this action ? [Y/N] ? ";
		cin >> confirmation;

		if (tolower(confirmation) == 'n') {
			cout << "\nWithdraw Process has been canceld." << endl;
			return;
		}

		Client.Withdraw(WithdrawAmount);

		cout << "\nAmount Withdrew sucessfully :-)" << endl;
		cout << "\nThe new Balance is:  " << Client.AccountBalance << "$" << endl;



	}
};
