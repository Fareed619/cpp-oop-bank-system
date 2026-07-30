#pragma once
#include "clsScreen.h";
#include "clsUser.h";
#include "Global.h";
#include "clsMainScreen.h";

class clsLoginScreen: protected clsScreen {

	static bool _Login() {

		bool LoginFailed = false;
		string Username, Password;
		short LoginTrials = 0;

		do {

			if (LoginFailed) {
				LoginTrials++;
				cout << "\nInvalid Username/Password" << endl;
				cout << "You have " << (3 - LoginTrials) << " Trials to login." << endl;
			}

			if (LoginTrials == 3) {
				cout << "\n\nYou are Locked after 3 faild Trials" << endl;
				return false;
			};

			cout << "\nPlease Enter Username ? ";
			cin >> Username;

			cout << "Please Enter Password ? ";
			cin >> Password;

			CurrentUser = clsUser::Find(Username, Password);
			LoginFailed = CurrentUser.IsEmpty();

		} while (LoginFailed);

		// Login Here becomes Sueccessful
		CurrentUser.RegisterLogin();
			
		clsMainScreen::ShowMainScreen();
		return true;
	}

public:

	static bool ShowLoginScreen() {
		system("cls");
		_DrawScreenHeader("\t\t   Login Screen");
		return _Login();
	}
};

