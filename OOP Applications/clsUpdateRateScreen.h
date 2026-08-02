#pragma once

#include "clsScreen.h";
#include "clsInputValidate.h";
#include "clsCurrency.h";


class clsUpdateRateScreen: protected clsScreen {

	static void _PrintCurrecnyData(clsCurrency Currency) {

		cout << "\nCurrency Card: " << endl;
		cout << "---------------------------\n";
		cout << "Country     : " << Currency.Country() << endl;
		cout << "Code        : " << Currency.CurrencyCode() << endl;
		cout << "Name        : " << Currency.CurrencyName() << endl;
		cout << "Rate(1$)    : " << Currency.Rate() << endl;
		cout << "---------------------------\n";
		cout << "\n";
	}

public:

	static void ShowUpdateRateScreen() {

		_DrawScreenHeader("\t\t Update Rate Screen");

		string CurrencyCode;

		cout << "\nEnter Currency Code ? ";
		CurrencyCode = clsInputValidate::ReadString();

		clsCurrency Currency = clsCurrency::FindByCode(CurrencyCode);

		if (Currency.IsEmpty()) {
			cout << "\nCurrencey Code is not Found :-(\n" << endl;
			return;
		}

		_PrintCurrecnyData(Currency);

		char Confirmation = 'n';

		cout << "\nAre you sure that you want to update the rate of this currency [Y/N] ? ";
		cin >> Confirmation;

		if (tolower(Confirmation) == 'n') return;

		cout << "\nUpdate Currency Rate: " << endl;
		cout << "--------------------------" << endl;

		float NewRate = 0;

		cout << "Enter New Rate ? ";
		NewRate =  clsInputValidate::ReadFloatNumber();

		Currency.UpdateRate(NewRate);

		cout << "\nCurrency Rate Updated Successfully :-)" << endl;

		_PrintCurrecnyData(Currency);
	}
};

