#pragma once
#include <iostream>
#include <iomanip> 
#include <string>
#include "clsBankClient.h";
#include "clsScreen.h";
#include "Global.h";
#include "clsUser.h";

using namespace std;

class clsClientListScreen :protected clsScreen {

private:

    static void  _PrintClientRecordLine(clsBankClient C) {

        cout << "\t| " << left << setw(18) << C.AccountNumber();
        cout << "| " << left << setw(19) << C.FullName();
        cout << "| " << left << setw(13) << C.PhoneNumber;
        cout << "| " << left << setw(20) << C.Email;
        cout << "| " << left << setw(13) << C.PinCode;
        cout << "| " << left << setw(18) << C.AccountBalance;
        cout << "\n";

    }

public:

    static void ShowClientsList() {

        if (!_CheckAccessRights(clsUser::enPermissions::pShowAllClients)) {
            return;
        }

        vector <clsBankClient> vClients = clsBankClient::GetClientsList();

        string SubTitle = "\t\t  (" + to_string(vClients.size()) + ") Clients.";

        _DrawScreenHeader("\t\t  Clients List", SubTitle);


        cout << "\t---------------------------------------------------------------------------------------------------------\n";
        cout << "\t| " << "Account Number" << setw(6);
        cout << "| " << "Client Name" << setw(10);
        cout << "| " << "Phone" << setw(10);
        cout << "| " << "Email" << setw(17);
        cout << "| " << "Pin Code" << setw(7);
        cout << "| " << "Balance" << setw(10) << endl;
        cout << "\t---------------------------------------------------------------------------------------------------------\n";

        if (vClients.size() == 0) {
            cout << "\t\t\t\t No Clients avaliable in the system." << endl;
        }

        for (clsBankClient C : vClients) {
            _PrintClientRecordLine(C);
        }


        cout << "\t---------------------------------------------------------------------------------------------------------\n";



    }

};

