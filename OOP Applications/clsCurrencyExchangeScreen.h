#pragma once
#include "clsScreen.h";
#include "clsCurrency.h"
#include <vector>

using namespace std;


class clsCurrencyExchangeScreen: protected clsScreen {

	static void _PrintCurrencyData(clsCurrency C) {

        cout << "\t| " << left << setw(30) << C.Country();
        cout << "| " << left << setw(20) << C.CurrencyCode();
        cout << "| " << left << setw(30) << C.CurrencyName();
        cout << "| " << left << setw(15) << C.Rate();
     
        cout << "\n";
	}

public:

	static void ShowCurrencyExchangeScreen() {

        if (!_CheckAccessRights(clsUser::enPermissions::pCurrencyExchange)) {
            return;
        }

        vector <clsCurrency> vCurrencies = clsCurrency::GetCurrenciesList();

        string SubTitle = "\t\t  (" + to_string(vCurrencies.size()) + ") Currencies.";

        _DrawScreenHeader("\t\t Currency List Screen", SubTitle);


        cout << "\t-------------------------------------------------------------------------------------------------------------\n";
        cout << "\t| " << left << setw(30) << "Country";
        cout << "| " << left << setw(20) << "Currency Code";
        cout << "| " << left << setw(30) << "Currency Name";
        cout << "| " << left << setw(15) << "Rate" << endl; 
        cout << "\t-------------------------------------------------------------------------------------------------------------\n";

        if (vCurrencies.size() == 0) {
            cout << "\t\t\t\t No Users avaliable in the system." << endl;
        }

        for (clsCurrency C : vCurrencies) {
            _PrintCurrencyData(C);
        }


        cout << "\t-------------------------------------------------------------------------------------------------------------\n";



	}
};

