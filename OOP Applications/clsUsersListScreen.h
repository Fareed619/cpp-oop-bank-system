#pragma once
#include "clsScreen.h";
#include "clsUser.h";

#include <iostream>
#include <iomanip> 
#include <string>

using namespace std;

class clsUsersListScreen : protected clsScreen {


private:

    static void  _PrintUserRecordLine(clsUser U) {

        cout << "\t| " << left << setw(16) << U.Username;
        cout << "| " << left << setw(25) << U.FullName();
        cout << "| " << left << setw(13) << U.PhoneNumber;
        cout << "| " << left << setw(20) << U.Email;
        cout << "| " << left << setw(13) << U.Password;
        cout << "| " << left << setw(18) << U.Permissions;
        cout << "\n";

    }

public:

    static void ShowUsersList() {
        vector <clsUser> vUsers = clsUser::GetUsersList();

        string SubTitle = "\t\t  (" + to_string(vUsers.size()) + ") Users.";

        _DrawScreenHeader("\t\t Users List Screen", SubTitle);


        cout << "\t-------------------------------------------------------------------------------------------------------------\n";
        cout << "\t| " << left << setw(16) << "User Name";
        cout << "| " << left << setw(25) << "Full Name" ;
        cout << "| " << left << setw(13) << "Phone";
        cout << "| " << left << setw(20) << "Email";
        cout << "| " << left << setw(13) << "Password";
        cout << "| " << left << setw(18) << "Permissions";
        cout << "\t-------------------------------------------------------------------------------------------------------------\n";

        if (vUsers.size() == 0) {
            cout << "\t\t\t\t No Users avaliable in the system." << endl;
        }

        for (clsUser U : vUsers) {
            _PrintUserRecordLine(U);
        }


        cout << "\t-------------------------------------------------------------------------------------------------------------\n";



    }

};

