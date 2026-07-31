#pragma once
#include "clsScreen.h";
#include "clsUtil.h";
#include "clsInputValidate.h";
#include "clsMainScreen.h";
#include "clsDepositeScreen.h";
#include "clsWithdrawScreen.h";
#include "clsTotalBalancesScreen.h";
#include "clsTransferScreen.h";
#include "clsTransferLogScreen.h";
#include "clsUser.h";

class clsTransactionsScreen : protected clsScreen {

private:
	enum enTransactionOptions { eDeposite = 1, eWithdraw = 2, eTotalBalances = 3,eTransfer = 4, eTransferLog = 5, eMainMenu = 6};

	static short _ReadTransactionOption() {

		short Option = 1;
		cout << "\t\t\tPlease choose what do you want to do ? [1] to [6] :  ";
		Option = clsInputValidate::ReadShortNumberBetween(1, 6, "\t\t\tNumber is not Valid, Please Enter a number between [1] to [6] : ");

		return Option;
	}

	static void _ShowDepositeScreen() {
		//cout << "Deposite screen will be here soon...." << endl;
		clsDepositeScreen::ShowDepositeScreen();
	}

	static void _ShowWithdrawScreen() {
		//cout << "WithDraw screen will be here soon...." << endl;
		clsWithdrawScreen::ShowWithdrawScreen();
	}

	static void _ShowTotalBalancesScreen() {
		//cout << "WithDraw screen will be here soon...." << endl;
		clsTotalBalancesScreen::ShowTotalBalancesScreen();
	}

	static void _ShowTransferScreen() {
		clsTransferScreen::ShowTransferScreen();
	}

	static void _ShowTransferLogScreen() {
		clsTransferLogScreen::ShowTransferLogScreen();
	}

	static void _GoBackToTransactionMenu() {
		cout << "\nPress any key to go back to the transaction menu screen " << endl;
		system("pause>0");
		ShowTransactionsMenuScreen();

	}

	static void _PerformTransactionOption(enTransactionOptions Option) {

		switch (Option) {

		case enTransactionOptions::eDeposite:
			system("cls");
			_ShowDepositeScreen();
			_GoBackToTransactionMenu();
			break;

		case enTransactionOptions::eWithdraw:
			system("cls");
			_ShowWithdrawScreen();
			_GoBackToTransactionMenu();
			break;

		case enTransactionOptions::eTotalBalances:
			system("cls");
			_ShowTotalBalancesScreen();
			_GoBackToTransactionMenu();
			break;

		case enTransactionOptions::eTransfer:
			system("cls");
			_ShowTransferScreen();
			_GoBackToTransactionMenu();
			break;

		case enTransactionOptions::eTransferLog:
			system("cls");
			_ShowTransferLogScreen();
			_GoBackToTransactionMenu();
			break;

		case enTransactionOptions::eMainMenu:
			break;

		}
	}

public:

	static void ShowTransactionsMenuScreen() {

		system("cls");

		if (!_CheckAccessRights(clsUser::enPermissions::pTransactions)) {
			return;
		}
		
		_DrawScreenHeader("\t\t Transactions Screen");

		cout << "\t\t\t ==================================================\n";
		cout << "\t\t\t                  Transactions Menu                \n";
		cout << "\t\t\t ==================================================\n";
		cout << "\t\t\t   [1] Deposite.                 \n";
		cout << "\t\t\t   [2] Withdraw.                 \n";
		cout << "\t\t\t   [3] Total Balances.            \n";
		cout << "\t\t\t   [4] Transfer.            \n";
		cout << "\t\t\t   [5] Transfer Log.            \n";
		cout << "\t\t\t   [6] Main Menu.            \n";
		cout << "\t\t\t ==================================================\n";

		_PerformTransactionOption((enTransactionOptions)_ReadTransactionOption());
	}
};

