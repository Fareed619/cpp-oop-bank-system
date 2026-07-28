#pragma once
#include "clsScreen.h";
#include "clsUser.h";
#include "clsInputValidate.h";


class clsFindUserScreen : protected clsScreen {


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
	static void ShowFindUserScreen() {

		_DrawScreenHeader("\t\tFind User Screen");

		string Username = "";
		cout << "Please enter The Username:  ";
		Username = clsInputValidate::ReadString();

		while (!(clsUser::DoesUserExist(Username))) {
			cout << "User doesn't exist, please enter a valid Username : ";
			Username = clsInputValidate::ReadString();
		}

		clsUser User = clsUser::Find(Username);

		if (!User.IsEmpty()) {
			cout << "\nUser Found :-)\n" << endl;
		}
		else {
			cout << "\nUser is not Found :-(\n" << endl;
		}

		_PrintUser(User);

	}
};

