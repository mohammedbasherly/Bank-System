#pragma once

#include <iostream>
#include "clsScreen.h"
#include <iomanip>
#include "clsInputValidate.h"
#include "clsClientsListScreen.h"
#include "clsAddNewClientScreen.h"
#include "clsDeleteClientScreen.h"
#include "clsUpdateClientScreen.h"
#include "clsFindClientScreen.h"
#include "clsTransactionsScreen.h"
#include "clsManageUsersScreen.h"
#include "Global.h"
#include "clsUser.h"
#include "clsLogInRegisterListScreen.h"
#include "clsCurrencyExchangeScreen.h"

using namespace std;

class clsMainMenuScreen : protected clsScreen
{
private:
    enum enMainMenuOption {
        ShowClientsList = 1,  AddNewClient = 2, DeleteClient = 3,
        UpdateClient = 4, FindClient = 5, Transactions = 6,
        ManageUsers = 7, LogInRegisterList = 8, CurrencyExchange = 9, Logout = 10
    };

    static short _ReadMainMenuOption()
    {
        short Choice = 0;
        cout << setw(37) << left << "" << "Choose what you want to do? [1 - 10]: ";
        Choice = clsInputValidate::ReadIntNumberBetween(1, 10, "\t\t\t\tChoose what you want to do? [1 - 10]: ");
        return Choice;
    }

    static void _GoBackToMainMenu()
    {
        cout << setw(37) << left << "" << "\n\tPress any key to go back to Main Menue...\n";
        system("pause>0");
        ShowMainMenu();
    }

    static void _ShowClientsListScreen()
    {
        clsClientsListScreen::ShowClientsList();
    }

    static void _ShowAddNewClientScreen()
    {
        clsAddNewClientScreen::ShowAddNewClientScreen();
    }

    static void _ShowUpdateClientScreen()
    {
        // cout << "\nUpdate Client Screen will be here...\n";
        clsUpdateClientScreen::ShowUpdateClientScreen();
    }

    static void _ShowDeleteClientScreen()
    {
        // cout << "\nDelete Client Screen will be here\n";
        clsDeleteClientScreen::ShowDeleteClientScreen();
    }

    static void _ShowFindClientScreen()
    {
        // cout << "\nFind Client Screen will be here.\n";
        clsFindClientScreen::ShowFindClientScreen();
    }

    static void _ShowTransactionsScreen()
    {
        // cout << "\nTransactions Screen will be here.\n";
        clsTransactionsScreen::ShowTransactionsMenu();
    }

    static void _ShowManageUsersScreen()
    {
        // cout << "\nManage Users Screen will be here.\n";
        clsManageUsersScreen::ShowManageUsersMenu();
    }

    static void _ShowLogInRegisterListScreen()
    {
        // cout << "\nLogin Register Screen\n";
        clsLogInRegisterListScreen::ShowLogInRegisterListScreen();
    }

    static void _ShowCurrencyExchangeScreen()
    {
        // cout << "\nCurrency Exchange Main Screen will be here\n";
        clsCurrencyExchangeScreen::ShowCurrencyExchangeMenu();
    }

    static void _ShowLogoutScreen()
    {
        // cout << "\nLogout Screen will be here.\n";
        CurrentUser = clsUser::Find("", "");
    }

    static void _PerformMainMenuOption(enMainMenuOption Option)
    {
        switch (Option)
        {
        case enMainMenuOption::ShowClientsList:
        {
            system("cls");
            _ShowClientsListScreen();
            _GoBackToMainMenu();
            break;
        }
        case enMainMenuOption::AddNewClient:
        {
            system("cls");
            _ShowAddNewClientScreen();
            _GoBackToMainMenu();
            break;
        }
        case enMainMenuOption::DeleteClient:
        {
            system("cls");
            _ShowDeleteClientScreen();
            _GoBackToMainMenu();
            break;
        }
        case enMainMenuOption::UpdateClient:
        {
            system("cls");
            _ShowUpdateClientScreen();
            _GoBackToMainMenu();
            break;
        }
        case enMainMenuOption::FindClient:
        {
            system("cls");
            _ShowFindClientScreen();
            _GoBackToMainMenu();
            break;
        }
        case enMainMenuOption::Transactions:
        {
            system("cls");
            _ShowTransactionsScreen();
            _GoBackToMainMenu();
            break;
        }
        case enMainMenuOption::ManageUsers:
        {
            system("cls");
            _ShowManageUsersScreen();
            _GoBackToMainMenu();
            break;
        }
        case enMainMenuOption::LogInRegisterList:
        {
            system("cls");
            _ShowLogInRegisterListScreen();
            _GoBackToMainMenu();
            break;
        }
        case enMainMenuOption::CurrencyExchange:
        {
            system("cls");
            _ShowCurrencyExchangeScreen();
            _GoBackToMainMenu();
            break;
        }
        case enMainMenuOption::Logout:
        {
            system("cls");
            _ShowLogoutScreen();
            // _GoBackToMainMenu();
            break;
        }
        default:
            system("cls");
            _ShowLogoutScreen();
            // _GoBackToMainMenu();
            break;
        }
    }

public:
	static void ShowMainMenu()
	{
        system("cls");
		_DrawScreenHeader("\t    Main Screen");

        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t\t\tMain Menu\n";
        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t[1] Show Client List.\n";
        cout << setw(37) << left << "" << "\t[2] Add New Client.\n";
        cout << setw(37) << left << "" << "\t[3] Delete Client.\n";
        cout << setw(37) << left << "" << "\t[4] Update Client Info.\n";
        cout << setw(37) << left << "" << "\t[5] Find Client.\n";
        cout << setw(37) << left << "" << "\t[6] Transactions.\n";
        cout << setw(37) << left << "" << "\t[7] Manage Users.\n";
        cout << setw(37) << left << "" << "\t[8] LogIn Register.\n";
        cout << setw(37) << left << "" << "\t[9] Currency Exchange.\n";
        cout << setw(37) << left << "" << "\t[10] Logout.\n";
        cout << setw(37) << left << "" << "===========================================\n";

        _PerformMainMenuOption((enMainMenuOption)_ReadMainMenuOption());
	}

};

