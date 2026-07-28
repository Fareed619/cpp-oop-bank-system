#pragma once
#include "clsScreen.h";
#include "clsInputValidate.h";
#include "clsUser.h";



class clsDeleteUserScreen : protected clsScreen {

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

public:

	static void ShowDeleteUserScreen() {


		_DrawScreenHeader("\t\tDelete User Screen");

		// 1 -Get  Username & check existence
		string Username = "";
		cout << "Please enter The Username:  ";
		Username = clsInputValidate::ReadString();

		while (!(clsUser::DoesUserExist(Username))) {
			cout << "User doesn't exist, please enter a valid Username : ";
			Username = clsInputValidate::ReadString();
		}

		clsUser User = clsUser::Find(Username);

		_PrintUser(User);

		char Confirm = 'n';

		cout << "\nAre you sure that you wann delete this User ? [Y/N] ? ";
		cin >> Confirm;

		if (tolower(Confirm) == 'n') {
			cout << "\nError with deleting this User" << endl;
			return;
		}

		if (User.Delete()) {
			cout << "\nUser has been deleted successfully" << endl;
		}

		_PrintUser(User);
	}
};
