#pragma once
#include "clsScreen.h";
#include "clsUser.h";
#include "clsInputValidate.h";

class clsUpdateUserScreen : protected clsScreen {

	static void _PrintUser(clsUser User) {
		cout << "User Card " << endl;
		cout << "-------------------------------------------";
		cout << "\nFirst Name         : " << User.FirstName << endl;
		cout << "Last Name          : " << User.LastName << endl;
		cout << "Full Name          : " << User.FullName() << endl;
		cout << "Email              : " << User.Email << endl;
		cout << "Phone Number       : " << User.PhoneNumber << endl;
		cout << "Username           : " << User.Username << endl;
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

	static  void ShowUpdateUserScreen() {
		_DrawScreenHeader("\t\tUpdate User Screen");

		string Username = "";
		cout << "Please enter The Username:  ";
		Username = clsInputValidate::ReadString();

		while (!(clsUser::DoesUserExist(Username))) {
			cout << "User doesn't exist, please enter a valid Username : ";
			Username = clsInputValidate::ReadString();
		}

		clsUser User = clsUser::Find(Username);

		_PrintUser(User);

		// 2 - Read new info to update.
		cout << "\nUpdate Info " << endl;
		cout << "-------------------------" << endl;
		_ReadUserInfo(User);

		switch (User.Save()) {

		case clsUser::enSaveResults::svSucceeded:
			cout << "\nUser has been updated successfully" << endl;
			_PrintUser(User);
			break;

		case clsUser::enSaveResults::svFailEmptyObject:
			cout << "Error User hasn't saved on file. It's Empty" << endl;
			break;
		}



	}
};

