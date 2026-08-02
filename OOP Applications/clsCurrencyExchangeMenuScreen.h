#pragma once
#include "clsScreen.h";
#include "clsCurrencyExchangeScreen.h"
#include "clsFindCurrencyScreen.h";
#include "clsUpdateRateScreen.h";
#include "clsCurruncyCalculator.h";

class clsCurrencyExchangeMenuScreen: protected clsScreen {


    enum enCurrencyMenuOptions { eListCurrencies = 1, eFindCurrency = 2, eUpdateRate = 3, eCurrencyCalculator = 4, eMainMenu = 5 };

    static void _GoBackToCurrencyMenu() {
        cout << "Please Press any key to go back to the Currency Menu Screen" << endl;
        system("pause>0");
        ShowCurrencyExchangeMenuScreen();
    }

    static void _ShowAllCurrenciesScreen() {
        clsCurrencyExchangeScreen::ShowCurrencyExchangeScreen();
    }

    static void _ShowFindCurrencyScreen() {

        clsFindCurrencyScreen::ShowFindCurrencyScreen();
    }

    static void _ShowUpdateRateScreen() {

        clsUpdateRateScreen::ShowUpdateRateScreen();
    }

    static void _ShowCurrencyCalculatorScreen() {
        //cout << "Currency Calculator";
        clsCurruncyCalculator::ShowCurrencyCalculatorScreen();

    }

    static void _PerformCurrencyMenuOption(enCurrencyMenuOptions CurrencyMenuOption) {

        switch (CurrencyMenuOption) {

        case enCurrencyMenuOptions::eListCurrencies:
            system("cls");
            _ShowAllCurrenciesScreen();
            _GoBackToCurrencyMenu();
            break;

        case enCurrencyMenuOptions::eFindCurrency:
            system("cls");
            _ShowFindCurrencyScreen();
            _GoBackToCurrencyMenu();
            break;

        case enCurrencyMenuOptions::eUpdateRate:
            system("cls");
            _ShowUpdateRateScreen();
            _GoBackToCurrencyMenu();
            break;

        case enCurrencyMenuOptions::eCurrencyCalculator:
            system("cls");
            _ShowCurrencyCalculatorScreen();
            _GoBackToCurrencyMenu();
            break;

        case enCurrencyMenuOptions::eMainMenu:
            break;

        }
       
        

    }

    static short _ReadCurrencyMenuOption() {
        short Option = 1;
        cout << "\t\t\t Please choose a number between [1] to [5] : ";
        Option = clsInputValidate::ReadShortNumberBetween(1, 5, "\t\t\t Please Enter a number between 1 to 5");
        return Option;
    }

public:

	static void ShowCurrencyExchangeMenuScreen() {
		system("cls");

		_DrawScreenHeader("\t  Currency Exchange Main Menu");

		cout << "\t\t\t ==================================================\n";
		cout << "\t\t\t              Currency Exchange Menu               \n";
		cout << "\t\t\t ==================================================\n";
		cout << "\t\t\t   [1] List Currencies.                 \n";
		cout << "\t\t\t   [2] Find Currency.                 \n";
		cout << "\t\t\t   [3] Update Rate.                 \n";
		cout << "\t\t\t   [4] Currency Calculator.                 \n";
		cout << "\t\t\t   [5] Main Menu.                 \n";
		cout << "\t\t\t ==================================================\n";

		_PerformCurrencyMenuOption((enCurrencyMenuOptions)_ReadCurrencyMenuOption());

	}
};

