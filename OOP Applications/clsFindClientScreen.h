#pragma once
#include "clsScreen.h";
#include "clsBankClient.h";
#include "clsInputValidate.h";
#include "clsUser.h";

class clsFindClientScreen : protected clsScreen {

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
	static void ShowFindClientScreen() {

		if (!_CheckAccessRights(clsUser::enPermissions::pFindClient)) {
			return;
		}

		_DrawScreenHeader("\t\t Find Client Screen");

		string AccountNumber = "";

		cout << "Please Enter Account Number : " ;
		AccountNumber = clsInputValidate::ReadString();

		while (!clsBankClient::DoesClientExist(AccountNumber)) {
			cout << "Account Number is not found, Please Enter a valid one: ";
			AccountNumber = clsInputValidate::ReadString();
		}

		clsBankClient Client = clsBankClient::Find(AccountNumber);

		if (!Client.IsEmpty()) {
			cout << "\nClient Found :-)\n" << endl;
		}
		else {
			cout << "\nClient is not Found :-(\n" << endl;
		}

		_PrintClient(Client);

	}
};

