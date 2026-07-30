#pragma once
#include "clsScreen.h";
#include "clsUser.h";

class clsRegisterLoginScreen: protected clsScreen {

private:

    static void  _PrintRegisterLoginLine(clsUser::stRegisterLogin C) {

        cout << "\t| " << left << setw(25) << C.DateAndTime;
        cout << "| " << left << setw(18) << C.Username;
        cout << "| " << left << setw(13) << C.Password;
        cout << "| " << left << setw(18) << C.Permissions;
        cout << "\n";

    }

public:

    static void ShowRegisterLoginScreen() {

        if (!_CheckAccessRights(clsUser::enPermissions::pRegisterLogin)) {
            return;
        }

        vector <clsUser::stRegisterLogin> vRegisterLogin = clsUser::GetRegisterLoginList();

        string SubTitle = "\t\t  (" + to_string(vRegisterLogin.size()) + ") Login(s).";

        _DrawScreenHeader("\t\t  Login Register List", SubTitle);

        cout << "\t----------------------------------------------------------------------------\n";
        cout << "\t| " << left << setw(25) << "Data / Time";
        cout << "| " << left << setw(18) << "User Name";
        cout << "| " << left << setw(13) << "Password";
        cout << "| " << left << setw(18) << "Permissions\n";
        cout << "\t----------------------------------------------------------------------------\n";

        if (vRegisterLogin.size() == 0) {
            cout << "\t\t\t\t No Logins avaliable in the system." << endl;
        }

        for (clsUser::stRegisterLogin C : vRegisterLogin) {
            _PrintRegisterLoginLine(C);
        }

        cout << "\t----------------------------------------------------------------------------\n\n";



    }

};

