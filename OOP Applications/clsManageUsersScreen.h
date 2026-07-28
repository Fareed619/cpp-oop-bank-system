#pragma once
#include "clsScreen.h";
#include "clsInputValidate.h";
#include "clsUser.h";
#include "clsUsersListScreen.h";
#include "clsAddNewUser.h";
#include "clsDeleteUserScreen.h";
#include "clsUpdateUserScreen.h";
#include "clsFindUserScreen.h";

class clsManageUsersScreen : protected clsScreen {

	enum enManageUsersMenuOptions { eListUsers = 1, eAddNewUser = 2, eDeleteUser = 3, eUpdateUser = 4, eFindUser = 5, eMainMenu = 6};

	static short _ReadManageUsersMenuOption () {
		short Option = 1;
		cout << "\t\t\t Please choose a number between [1 to 6] : ";
		Option = clsInputValidate::ReadShortNumberBetween(1, 6, "\t\t\t Please Enter a number between [1 to 6]: ");
		return Option;
	}

    static void _GoBackToManageUsersMenu() {
        cout << "Please Press any key to go back to the manage users screen" << endl;
        system("pause>0");
        ShowManageUsersScreen();
    }

    static void _ShowAllUsersScreen() {
        //cout << "\nShow All Users will be here......" << endl;
        clsUsersListScreen::ShowUsersList();
    }

    static void _ShowAddNewUserScreen() {
        //cout << "\nShow All Users will be here......" << endl;

        clsAddNewUser::ShowAddNewUserScreen();
    }

    static void _ShowDeleteUserScreen() {
        //cout << "\nShow All Users will be here......" << endl;

        clsDeleteUserScreen::ShowDeleteUserScreen();
    }

    static void _ShowUpdateUserScreen() {
        //cout << "\nShow All Users will be here......" << endl;
        clsUpdateUserScreen::ShowUpdateUserScreen();
    }

    static void _ShowFindUserScreen() {
        //cout << "\nShow All Users will be here......" << endl;

        clsFindUserScreen::ShowFindUserScreen();
    }

    static void _PerformManageUsersMenuOption(enManageUsersMenuOptions Choice)
    {
        switch (Choice)
        {
        case enManageUsersMenuOptions::eListUsers:
        {
            system("cls");
            _ShowAllUsersScreen();
            _GoBackToManageUsersMenu();
            break;
        }
        case enManageUsersMenuOptions::eAddNewUser:
            system("cls");
            _ShowAddNewUserScreen();
            _GoBackToManageUsersMenu();
            break;

        case enManageUsersMenuOptions::eDeleteUser:
            system("cls");
            _ShowDeleteUserScreen();
            _GoBackToManageUsersMenu();
            break;

        case enManageUsersMenuOptions::eUpdateUser:
            system("cls");
            _ShowUpdateUserScreen();
            _GoBackToManageUsersMenu();
            break;

        case enManageUsersMenuOptions::eFindUser:
            system("cls");
            _ShowFindUserScreen();
            _GoBackToManageUsersMenu();
            break;

        case enManageUsersMenuOptions::eMainMenu:
            break;
     
        }

    }


public:
	static void ShowManageUsersScreen() {
        system("cls");

        if (!_CheckAccessRights(clsUser::enPermissions::pManageUsers)) {
            return;
        }

		_DrawScreenHeader("\t\t Manage Users Screen");

		cout << "\t\t\t ==================================================\n";
		cout << "\t\t\t                Manage Users Menu                  \n";
		cout << "\t\t\t ==================================================\n";
		cout << "\t\t\t   [1] List Users.                 \n";
		cout << "\t\t\t   [2] Add New User.                 \n";
		cout << "\t\t\t   [3] Delete User.                 \n";
		cout << "\t\t\t   [4] Update User.                 \n";
		cout << "\t\t\t   [5] Find User.                 \n";
		cout << "\t\t\t   [6] Main Manu.                 \n";
		cout << "\t\t\t ==================================================\n";

        _PerformManageUsersMenuOption((enManageUsersMenuOptions)_ReadManageUsersMenuOption());
	}
};

