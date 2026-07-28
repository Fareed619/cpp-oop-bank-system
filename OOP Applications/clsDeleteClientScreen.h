#pragma once
#include "clsScreen.h";
#include "clsInputValidate.h";
#include "clsBankClient.h";
#include "clsUser.h";



class clsDeleteClientScreen: protected clsScreen {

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

public:

	static void ShowDeleteClientScreen() {

		if (!_CheckAccessRights(clsUser::enPermissions::pDeleteClient)) {
			return;
		}

		_DrawScreenHeader("\t\t Delete Client");

		// 1 -Get  account number & check existence
		string AccountNumber = "";
		cout << "Please enter The Account Number : ";
		AccountNumber = clsInputValidate::ReadString();

		while (!(clsBankClient::DoesClientExist(AccountNumber))) {
			cout << "Client doesn't exist, please enter a valid account number : ";
			AccountNumber = clsInputValidate::ReadString();
		}

		clsBankClient Client = clsBankClient::Find(AccountNumber);

		_PrintClient(Client);

		char Confirm = 'n';

		cout << "\nAre you sure that you wann delete this client ? [Y/N] ? ";
		cin >> Confirm;

		if (tolower(Confirm) == 'n') {
			cout << "\nError with deleting this client" << endl;
			return;
		}

		if (Client.Delete()) {
			cout << "\nClient has been deleted successfully" << endl;
		}

		_PrintClient(Client);
	}
};

