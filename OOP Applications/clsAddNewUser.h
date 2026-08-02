#pragma once
#include "clsScreen.h";
#include "clsBankClient.h";
#include "clsInputValidate.h";
#include "clsUser.h";
#include <iomanip> 


class clsAddNewUser : protected clsScreen {

	static void _PrintUser(clsUser User) {
		cout << "User Card " << endl;
		cout << "-------------------------------------------";
		cout << "\nFirst Name         : " << User.FirstName << endl;
		cout << "Last Name          : " << User.LastName << endl;
		cout << "Full Name          : " << User.FullName() << endl;
		cout << "Email              : " << User.Email << endl;
		cout << "Phone Number       : " << User.PhoneNumber << endl;
		cout << "Username           : " << User.Username<< endl;
		cout << "Password           : " << User.Password << endl;
		cout << "Permissions        : " << User.Permissions << endl;

		cout << "-------------------------------------------\n\n";

	}
	
	static int _ReadPermissions() {
		int Permissions = 0;
		char Choice = 'n';

		cout << "\nDo you want to give this user Full Access? [Y/N] ? ";
		cin >> Choice;

		if (tolower(Choice) == 'y') {
			return clsUser::enPermissions::pAll;
		}
		cout << "\nDo you want to give access to : " << endl;

		cout << "\nShow Client List [Y/N] ? ";
		cin >> Choice;
		if (tolower(Choice) == 'y') Permissions += clsUser::enPermissions::pShowAllClients;

		cout << "\nAdd New Client [Y/N] ? ";
		cin >> Choice;
		if (tolower(Choice) == 'y') Permissions += clsUser::enPermissions::pAddNewClient;

		cout << "\nDelete Client [Y/N] ? ";
		cin >> Choice;
		if (tolower(Choice) == 'y') Permissions += clsUser::enPermissions::pDeleteClient;

		cout << "\nUpdate Client [Y/N] ? ";
		cin >> Choice;
		if (tolower(Choice) == 'y') Permissions += clsUser::enPermissions::pUpdateClient;

		cout << "\nFind Client [Y/N] ? ";
		cin >> Choice;
		if (tolower(Choice) == 'y') Permissions += clsUser::enPermissions::pFindClient;

		cout << "\nTransactions [Y/N] ? ";
		cin >> Choice;
		if (tolower(Choice) == 'y') Permissions += clsUser::enPermissions::pTransactions;

		cout << "\nManage Users [Y/N] ? ";
		cin >> Choice;
		if (tolower(Choice) == 'y') Permissions += clsUser::enPermissions::pManageUsers;

		cout << "\nShow Currency Exchange [Y/N] ? ";
		cin >> Choice;
		if (tolower(Choice) == 'y') Permissions += clsUser::enPermissions::pCurrencyExchange;

		cout << "\nShow Login Register [Y/N] ? ";
		cin >> Choice;
		if (tolower(Choice) == 'y') Permissions += clsUser::enPermissions::pRegisterLogin;

		return Permissions;
	}

	static void _ReadUserInfo(clsUser& User) {
		cout << "Please Enter First Name : ";
		User.FirstName = clsInputValidate::ReadString();

		cout << "\nPlease Enter Last Name : ";
		User.LastName = clsInputValidate::ReadString();

		cout << "\nPlease Enter Email : ";
		User.Email = clsInputValidate::ReadString();

		cout << "\nPlease Enter Phone Number : ";
		User.PhoneNumber = clsInputValidate::ReadString();

		cout << "\nPlease Enter Password : ";
		User.Password = clsInputValidate::ReadString();

		User.Permissions = _ReadPermissions();
		
	}
 
public:

	static void ShowAddNewUserScreen() {


		_DrawScreenHeader("\t\tAdd New User Screen");

		// 1 - Read The client Info

		string Username = "";
		cout << "Please enter The Username:  ";
		Username = clsInputValidate::ReadString();

		while (clsUser::DoesUserExist(Username)) {
			cout << "User already exists, add anohter Username : ";
			Username = clsInputValidate::ReadString();
		}

		clsUser User = clsUser::GetAddNewUserObject(Username);

		_ReadUserInfo(User);

		clsUser::enSaveResults SaveResult;

		SaveResult = User.Save();

		switch (SaveResult) {
		case clsBankClient::enSaveResults::svSucceeded:
			cout << "\User has been added successfully." << endl;
			_PrintUser(User);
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

