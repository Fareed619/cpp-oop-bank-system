#pragma once
#include "clsScreen.h";
#include "clsInputValidate.h"
#include "clsCurrency.h";


class clsFindCurrencyScreen: protected clsScreen {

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


	static void _FindCurrencyByCode() {
		string CurrencyCode;

		cout << "\nPlease Enter Currency Code ? ";
		CurrencyCode = clsInputValidate::ReadString();

		clsCurrency Currency = clsCurrency::FindByCode(CurrencyCode);

		if (Currency.IsEmpty()) {
			cout << "\nCurrency was not found :-(\n" << endl;
			return;
		}

		cout << "\nCurrency found :-)" << endl;

		_PrintCurrecnyData(Currency);
	}

	static void _FindCurrencyByCountry() {
		string CurrencyCountry;

		cout << "\nPlease Enter Currency Country ? ";
		CurrencyCountry = clsInputValidate::ReadString();

		clsCurrency Currency = clsCurrency::FindByCountry(CurrencyCountry);

		if (Currency.IsEmpty()) {
			cout << "\nCurrency was not found :-(\n" << endl;
			return;
		}

		cout << "\nCurrency found :-)" << endl;

		_PrintCurrecnyData(Currency);
	}


public:

	static void ShowFindCurrencyScreen() {

		_DrawScreenHeader("\t\t Find Currency Screen");
		short Answer = 1;

		cout << "\nFind By: [1] Code or [2] Country ? ";
		Answer = clsInputValidate::ReadShortNumberBetween(1, 2);


		if (Answer == 1) {
			_FindCurrencyByCode();
		}
		else {
			_FindCurrencyByCountry();
		}
	}
};

