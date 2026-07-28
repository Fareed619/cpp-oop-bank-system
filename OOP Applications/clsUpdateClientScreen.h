#pragma once
#include "clsScreen.h";
#include "clsBankClient.h";
#include "clsInputValidate.h";
#include "clsUser.h";


class clsUpdateClientScreen: protected clsScreen {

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

	static void _ReadClientInfo(clsBankClient& Client) {
		cout << "Please Enter First Name : ";
		Client.FirstName = clsInputValidate::ReadString();

		cout << "\nPlease Enter Last Name : ";
		Client.LastName = clsInputValidate::ReadString();

		cout << "\nPlease Enter Email : ";
		Client.Email = clsInputValidate::ReadString();

		cout << "\nPlease Enter Phone Number : ";
		Client.PhoneNumber = clsInputValidate::ReadString();

		cout << "\nPlease Enter Pin Code : ";
		Client.PinCode = clsInputValidate::ReadString();

		cout << "\nPlease Enter Balance : ";
		Client.AccountBalance = clsInputValidate::ReadDblNumber("Not Valid, Enter a Number. ");

	}


public:
	static  void ShowUpdateClientScreen() {

		if (!_CheckAccessRights(clsUser::enPermissions::pUpdateClient)) {
			return;
		}

		_DrawScreenHeader("\t\t Update Client");

		//  1 - Ask user to enter account number
		string AccountNumber = "";

		cout << "Please Enter Account Number : " << endl;
		AccountNumber = clsInputValidate::ReadString();

		while (!clsBankClient::DoesClientExist(AccountNumber)) {
			cout << "Wrong Account Number, Please Enter a valid one: " << endl;
			AccountNumber = clsInputValidate::ReadString();
		}

		clsBankClient Client = clsBankClient::Find(AccountNumber);
		_PrintClient(Client);

		// 2 - Read new info to update.
		cout << "\nUpdate Info " << endl;
		cout << "-------------------------" << endl;
		_ReadClientInfo(Client);

		switch (Client.Save()) {

		case clsBankClient::enSaveResults::svSucceeded:
			cout << "\nClient has been updated successfully" << endl;
			_PrintClient(Client);
			break;

		case clsBankClient::enSaveResults::svFailEmptyObject:
			cout << "Error account hasn't saved on file. It's Empty" << endl;
			break;
		}



}
};

