#pragma once
#include "clsScreen.h";
#include "clsInputValidate.h";
#include "clsClientListScreen.h";
#include "clsAddNewClient.h";
#include "clsDeleteClientScreen.h";
#include "clsUpdateClientScreen.h";
#include "clsFindClientScreen.h";
#include "clsTransactionsScreen.h";
#include "clsManageUsersScreen.h";
#include "clsRegisterLoginScreen.h";
#include "clsCurrencyExchangeMenuScreen.h";
#include "Global.h";
#include "clsUser.h";

class clsMainScreen : protected clsScreen {

private:

	enum enMainMenuOptions { eListClients = 1, eAddNewClient = 2, eDeleteClient = 3, eUpdateClient = 4, eFindClient = 5, eShowTransactionsMenue = 6, eManageUsers = 7,eCurrencyExchange = 8, eRegisterLogin = 9, eExit = 10};

	static void _GoBackToMainMenu() {
		cout << "Please Press any key to go back to the main screen" << endl;
		system("pause>0");
		ShowMainScreen();
	}

    static void _ShowAllClientsScreen()
    {
        clsClientListScreen::ShowClientsList();

    }

    static void _ShowAddNewClientsScreen()
    {
        clsAddNewClient::AddNewClient();

    }

    static void _ShowDeleteClientScreen()
    {
        //cout << "\nDelete Client Screen Will be here...\n";
        clsDeleteClientScreen::ShowDeleteClientScreen();
    }

    static void _ShowUpdateClientScreen()
    {
        //cout << "\nUpdate Client Screen Will be here...\n";
        clsUpdateClientScreen::ShowUpdateClientScreen();

    }

    static void _ShowFindClientScreen()
    {
        //cout << "\nFind Client Screen Will be here...\n";
        clsFindClientScreen::ShowFindClientScreen();

    }

    static void _ShowTransactionsMenu()
    {
        //cout << "\nTransactions Menue Will be here...\n";
        clsTransactionsScreen::ShowTransactionsMenuScreen();

    }

    static void _ShowManageUsersMenu()
    {
        //cout << "\nUsers Menue Will be here...\n";
        clsManageUsersScreen::ShowManageUsersScreen();

    }

    static void _ShowRegisterLoginScreen() {
        clsRegisterLoginScreen::ShowRegisterLoginScreen();
    }

    static void _ShowCurrencyExchangeMenuScreen() {
        clsCurrencyExchangeMenuScreen::ShowCurrencyExchangeMenuScreen();
    }

    static void _Logout() {
        CurrentUser = clsUser::Find("", "");
    }

    static void _PerformMainMenuOption(enMainMenuOptions MainMenueOption)
    {
        switch (MainMenueOption)
        {
        case enMainMenuOptions::eListClients:
        {
            system("cls");
            _ShowAllClientsScreen();
            _GoBackToMainMenu();
            break;
        }
        case enMainMenuOptions::eAddNewClient:
            system("cls");
            _ShowAddNewClientsScreen();
            _GoBackToMainMenu();
            break;

        case enMainMenuOptions::eDeleteClient:
            system("cls");
            _ShowDeleteClientScreen();
            _GoBackToMainMenu();
            break;

        case enMainMenuOptions::eUpdateClient:
            system("cls");
            _ShowUpdateClientScreen();
            _GoBackToMainMenu();
            break;

        case enMainMenuOptions::eFindClient:
            system("cls");
            _ShowFindClientScreen();
            _GoBackToMainMenu();
            break;

        case enMainMenuOptions::eShowTransactionsMenue:
            system("cls");
            _ShowTransactionsMenu();
            _GoBackToMainMenu();
            break;

        case enMainMenuOptions::eManageUsers:
            system("cls");
            _ShowManageUsersMenu();
            _GoBackToMainMenu();
            break;

        case enMainMenuOptions::eRegisterLogin:
            system("cls");
            _ShowRegisterLoginScreen();
            _GoBackToMainMenu();
            break;

        case enMainMenuOptions::eCurrencyExchange:
            system("cls");
            _ShowCurrencyExchangeMenuScreen();
            _GoBackToMainMenu();
            break;

        case enMainMenuOptions::eExit:
            system("cls");
            _Logout();
            break;
        }

    }

	static short _ReadMainMenuOption() {
		short Option = 1;
		cout << "\t\t\t Please choose a number between [1] to [10] : ";
		Option = clsInputValidate::ReadShortNumberBetween(1, 10, "\t\t\t Please Enter a number between 1 to 10");
		return Option;
	}

public:

	static void ShowMainScreen() {
		system("cls");

		_DrawScreenHeader("\t\t Main Menu Screen");

		cout << "\t\t\t ==================================================\n";
		cout << "\t\t\t                     Main Menu                  \n";
		cout << "\t\t\t ==================================================\n";
		cout << "\t\t\t   [1] Show Clients List.                 \n";
		cout << "\t\t\t   [2] Add New Client.                 \n";
		cout << "\t\t\t   [3] Delete Client.                 \n";
		cout << "\t\t\t   [4] Update Client Info.                 \n";
		cout << "\t\t\t   [5] Find Client.                 \n";
		cout << "\t\t\t   [6] Transactions.                 \n";
		cout << "\t\t\t   [7] Manage Users.                 \n";
		cout << "\t\t\t   [8] Currency Exchage.                \n";
		cout << "\t\t\t   [9] Show Register Login.                 \n";
		cout << "\t\t\t   [10] Logout.                 \n";
		cout << "\t\t\t ==================================================\n";

		_PerformMainMenuOption((enMainMenuOptions)_ReadMainMenuOption());


	}


};

