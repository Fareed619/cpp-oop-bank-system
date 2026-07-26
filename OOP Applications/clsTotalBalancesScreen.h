#pragma once
#include "clsScreen.h";


class clsTotalBalancesScreen: protected clsScreen {

    static void _PrintClientBalanceLine(clsBankClient C) {
        cout << "\t\t\t| "<< left << setw(27) << C.AccountNumber();
        cout << "| " << left << setw(25) << C.FullName()  ;
        cout << "| " << left << setw(20) << C.AccountBalance ;
        cout << "\n";

    }


public:

	static void ShowTotalBalancesScreen() {

		vector <clsBankClient> vClients = clsBankClient::GetClientsList();
		string SubTitle = "\t\t  (" + to_string(vClients.size()) + ") Clients";

		_DrawScreenHeader("\t\tTotal Balances Screen", SubTitle);

        cout << "\t\t\t-----------------------------------------------------------------------\n";
        cout << "\t\t\t| " << left << setw(27) << "Account Number" ;
        cout << "| " << left << setw(25) << "Client Name" ;
        cout << "| " << left << setw(20) << "Balance" <<  endl;
        cout << "\t\t\t------------------------------------------------------------------------\n";

        if (vClients.size() == 0) {
            cout << "\t\t\t\t No Clients avaliable in the system." << endl;
        }

        for (clsBankClient C : vClients) {
            _PrintClientBalanceLine(C);
        }

        cout << "\t\t\t-------------------------------------------------------------------------\n";


        double TotalBalances = clsBankClient::GetTotalBalances();
        cout << "\n\t\t\tTotal Balances are " << TotalBalances << endl;
        cout << "\t\t\t" << clsUtil::NumberToText(TotalBalances) << endl;
	}
};

