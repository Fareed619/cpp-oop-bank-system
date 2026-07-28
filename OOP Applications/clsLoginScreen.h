#pragma once
#include "clsScreen.h";
#include "clsUser.h";
#include "Global.h";
#include "clsMainScreen.h";

class clsLoginScreen: protected clsScreen {

	static void _Login() {
		bool LoginFailed = false;
		string Username, Password;

		do {

			if (LoginFailed) {
				cout << "\nInvalid Username/Password" << endl;
			}

			cout << "\nPlease Enter Username ? ";
			cin >> Username;

			cout << "\nPlease Enter Password ? ";
			cin >> Password;

			CurrentUser = clsUser::Find(Username, Password);
			LoginFailed = CurrentUser.IsEmpty();

		} while (LoginFailed);

		clsMainScreen::ShowMainScreen();
	}

public:

	static void ShowLoginScreen() {
		system("cls");
		_DrawScreenHeader("\t\t   Login Screen");
		_Login();
	}
};

