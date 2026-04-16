#pragma once

#include <iostream>
#include <iomanip>
#include "clsInputValidate.h"
#include "clsScreen.h"
#include "clsListUsersScreen.h"
#include "clsAddNewUserScreen.h"
#include "clsDeleteUserScreen.h"
#include "clsUpdateUserScreen.h"
#include "clsFindUserScreen.h"

using namespace std;

class clsManageUsersScreen : protected clsScreen
{
private:
	enum enManageUsersOptions { UsersList = 1, AddNewUser = 2, UpdateUser = 3,
								DeleteUser = 4, FindUser = 5, MainMenu = 6 };

	static short _ReadManageUsersOption()
	{
		cout << endl << setw(37) << left << "" << "Choose an Option? [1-6]: ";
		short Choice = clsInputValidate::ReadShortNumberBetween(1, 6, "\t\t\t\tChoose an Option? [1-6]: ");
		return Choice;
	}

	static void _GoBackToManageUsersMenu()
	{
		cout << "\nPress any key to go back to Manage Users Menu...";
		system("pause>0");
		ShowManageUsersMenu();
	}

	static void _ShowUsersListScreen()
	{
		// cout << "\nUsers List Screen will be here.\n";
		clsListUsersScreen::ShowUsersList();
	}

	static void _ShowAddNewUserScreen()
	{
		// cout << "\nAdd New User Screen will be here.\n";
		clsAddNewUserScreen::ShowAddNewUserScreen();
	}

	static void _ShowUpdateUserScreen()
	{
		// cout << "\nUpdate User Screen will be here.\n";
		clsUpdateUserScreen::ShowUpdateUserScreen();
	}

	static void _ShowDeleteUserScreen()
	{
		// cout << "\nDelete User Screen will be here.\n";
		clsDeleteUserScreen::ShowDeleteUserScreen();
	}

	static void _ShowFindUserScreen()
	{
		// cout << "\nFind User Screen will be here.\n";
		clsFindUserScreen::ShowFindUserScreen();
	}

	static void _PerformManageUsersOption(enManageUsersOptions Option)
	{
		switch (Option)
		{
		case enManageUsersOptions::UsersList:
		{
			system("cls");
			_ShowUsersListScreen();
			_GoBackToManageUsersMenu();
			break;
		}
		case enManageUsersOptions::AddNewUser:
		{
			system("cls");
			_ShowAddNewUserScreen();
			_GoBackToManageUsersMenu();
			break;
		}
		case enManageUsersOptions::UpdateUser:
		{
			system("cls");
			_ShowUpdateUserScreen();
			_GoBackToManageUsersMenu();
			break;
		}
		case enManageUsersOptions::DeleteUser:
		{
			system("cls");
			_ShowDeleteUserScreen();
			_GoBackToManageUsersMenu();
			break;
		}
		case enManageUsersOptions::FindUser:
		{
			system("cls");
			_ShowFindUserScreen();
			_GoBackToManageUsersMenu();
			break;
		}
		case enManageUsersOptions::MainMenu:
		{
			// do nothing here, 'cause it will directly go back to main menu
		}
		default:
		{
			//
		}
		}
	}


public:
	static void ShowManageUsersMenu()
	{
		if (!_CheckAccessRights(clsUser::enPermissions::ManageUsers))
		{
			return;
		}

		system("cls");

		_DrawScreenHeader("\tManage Users Screen");

		cout << endl << setw(37) << left << "" << "=========================================";
		cout << endl << setw(37) << left << "" << "\t\tManage Users Menu";
		cout << endl << setw(37) << left << "" << "=========================================";
		cout << endl << setw(37) << left << "" << "\t[1] Users List.";
		cout << endl << setw(37) << left << "" << "\t[2] Add New User.";
		cout << endl << setw(37) << left << "" << "\t[3] Update User.";
		cout << endl << setw(37) << left << "" << "\t[4] Delete User.";
		cout << endl << setw(37) << left << "" << "\t[5] Find User.";
		cout << endl << setw(37) << left << "" << "\t[6] Main Menu.";
		cout << endl << setw(37) << left << "" << "=========================================";

		_PerformManageUsersOption((enManageUsersOptions)_ReadManageUsersOption());
	}


};

