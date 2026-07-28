#pragma once

#include <iostream>
#include "clsUser.h"
#include "Global.h";

using namespace std;


class clsScreen
{


protected:
	static void _DrawScreenHeader(string Title, string SubTitle = "") {
		cout << "\t\t\t\t----------------------------------\n";
		cout << "\t\t           " << Title << endl;
		if (SubTitle != "") {
			cout << "\t\t           " << SubTitle << endl;
		}
		cout << "\t\t\t\t----------------------------------\n\n";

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

