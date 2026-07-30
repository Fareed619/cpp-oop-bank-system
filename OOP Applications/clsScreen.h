#pragma once

#include <iostream>
#include "clsUser.h"
#include "Global.h";
#include "clsDate.h";

using namespace std;


class clsScreen
{

	static void DrawDateAndCurrentUser() {
		cout << "\t\t\t\tUser: " << CurrentUser.Username << endl;
		cout << "\t\t\t\tDate: " << clsDate::DateToString(clsDate()) << "\t\t" << clsDate::GetCurrentTime() << "\n" << endl;
	}

protected:
	static void _DrawScreenHeader(string Title, string SubTitle = "") {
		cout << "\t\t\t\t----------------------------------\n";
		cout << "\t\t           " << Title << endl;
		if (SubTitle != "") {
			cout << "\t\t           " << SubTitle << endl;
		}
		cout << "\t\t\t\t----------------------------------\n\n";

		DrawDateAndCurrentUser();

	}

	static bool _CheckAccessRights(clsUser::enPermissions Permission) {

		if (!CurrentUser.CheckPermissions(Permission)) {

			cout << "\t\t\t\t----------------------------------\n";
			cout << "\t\t\t\tAccess Denied! Contact Your Admin" << endl;
			cout << "\t\t\t\t----------------------------------\n\n";

			return false;
		}
		else {
			return true;
		}
		
	}
};

