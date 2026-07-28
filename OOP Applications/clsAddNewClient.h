#pragma once
#include "clsScreen.h";
#include "clsBankClient.h";
#include "clsInputValidate.h";
#include "clsUser.h";




class clsAddNewClient : protected clsScreen {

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

	static void AddNewClient() {

		if (!_CheckAccessRights(clsUser::enPermissions::pAddNewClient)) {
			return;
		}

		_DrawScreenHeader("\t\t Add New Client");

		// 1 - Read The client Info

		string AccountNumber = "";
		cout << "Please enter The Account Number :  ";
		AccountNumber = clsInputValidate::ReadString();

		while (clsBankClient::DoesClientExist(AccountNumber)) {
			cout << "Client already exists, add anohter account number : ";
			AccountNumber = clsInputValidate::ReadString();
		}

		clsBankClient Client = clsBankClient::GetAddNewClientObject(AccountNumber);

		_ReadClientInfo(Client);

		clsBankClient::enSaveResults SaveResult;

		SaveResult = Client.Save();

		switch (SaveResult) {
		case clsBankClient::enSaveResults::svSucceeded:
			cout << "\nAccount has been added successfully." << endl;
			_PrintClient(Client);
			break;

		case clsBankClient::enSaveResults::svFaildAccountNumberExists:
			cout << "\nAdding New Account Faild, Client already exists. " << endl;
			break;

		case clsBankClient::enSaveResults::svFailEmptyObject:
			cout << "\nError account hasn't saved on file. It's Empty" << endl;
			break;
		}

	}

};

