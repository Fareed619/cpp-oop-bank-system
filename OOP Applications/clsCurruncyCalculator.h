#pragma once
#include "clsScreen.h";
#include "clsInputValidate.h"
#include "clsString.h"
#include "clsCurrency.h";


class clsCurruncyCalculator :protected clsScreen {

	static void _PrintCurrecnyData(clsCurrency Currency, string Title) {

		cout << "\n" << Title << endl;
		cout << "---------------------------\n";
		cout << "Country     : " << Currency.Country() << endl;
		cout << "Code        : " << Currency.CurrencyCode() << endl;
		cout << "Name        : " << Currency.CurrencyName() << endl;
		cout << "Rate(1$)    : " << Currency.Rate() << endl;
		cout << "---------------------------\n";
		cout << "\n";
	}


	static string _ReadCurrencyCode(string Message) {

		string CurrencyCode = "";

		cout << "\n" << Message;
		CurrencyCode = clsInputValidate::ReadString();

		while (!clsCurrency::DoesCurrencyExist(CurrencyCode)) {
			cout << "\nCurrency doesn't exist, " << Message;
			CurrencyCode = clsInputValidate::ReadString();
		}
		return CurrencyCode;
	}



public:
	static void ShowCurrencyCalculatorScreen() {

		_DrawScreenHeader("\t\tCurrency Calculator Screen");

		string CurrencyCodeFrom, CurrencyCodeTo;
		float Amount = 0;

		CurrencyCodeFrom = _ReadCurrencyCode("Enter Currency Code to transfer From ? ");
		CurrencyCodeTo   = _ReadCurrencyCode("Enter Currency Code to transfer To ? ");

		cout << "\nEnter the Amount ? ";
		cin >> Amount;

		clsCurrency C1 = clsCurrency::FindByCode(CurrencyCodeFrom);
		clsCurrency C2 = clsCurrency::FindByCode(CurrencyCodeTo);

		float FromC1ToUSD = C1.ConvertCurrencyToDollar(Amount);
		float FromUSDToC2 = C2.ConvertDollarToThisCurrency(FromC1ToUSD);

		_PrintCurrecnyData(C1, "Convert From : ");
		cout << Amount << " " << C1.CurrencyCode() << " = " << FromC1ToUSD << " USD" << endl;

		if (clsString::WordToLowerCase(CurrencyCodeTo) != "usd") {
			_PrintCurrecnyData(C2, "Convert From USD to  : ");
			cout << Amount << " " << C1.CurrencyCode() << " = " << FromUSDToC2 << " " << C2.CurrencyCode() << endl;

		}
		cout << "\n";
	
	}
};

