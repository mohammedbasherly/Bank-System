#pragma once

#include <iostream>
#include <iomanip>
#include "clsInputValidate.h"
#include "clsScreen.h"
#include "clsDepositScreen.h"
#include "clsWithdrawScreen.h"
#include "clsTotalBalancesScreen.h"
#include "clsTransferScreen.h"
#include "clsTransferLogListScreen.h"

using namespace std;

class clsTransactionsScreen : protected clsScreen
{
private:
    enum enTransactionsOptions { Deposit = 1, Withdraw = 2, TotalBalance = 3, Transfer = 4, TransferLogList = 5, MainMenu = 6 };

    static short _ReadTransactionsOption()
    {
        cout << setw(37) << left << "" << "Choose an Option? [1-6]: ";
        short Choice = clsInputValidate::ReadIntNumberBetween(1, 6, "Choose an Option? [1-6]: ");
        return Choice;
    }

    static void _GoBackToTransactionsMenu()
    {
        cout << setw(37) << left << "" << "\n\tPress any key to go back to Transactions Menue...\n";
        system("pause>0");
        ShowTransactionsMenu();
    }

    static void _ShowDepositScreen()
    {
        // cout << "\nDeposit Screen will be here.\n";
        clsDepositScreen::ShowDepositScreen();
    }

    static void _ShowWithdrawScreen()
    {
        // cout << "\nWithdraw Screen will be here.\n";
        clsWithdrawScreen::ShowWithdrawScreen();
    }

    static void _ShowTotalBalanceScreen()
    {
        // cout << "\nTotal Balance Screen will be here.\n";
        clsTotalBalancesScreen::ShowTotalBalancesScreen();
    }

    static void _ShowTransferScreen()
    {
        // cout << "\nTransfer screen will be here.\n";
        clsTransferScreen::ShowTransferScreen();
    }

    static void _ShowTransferLogListScreen()
    {
        // cout << "\nTransfer Log Screen will be here.\n";
        clsTransferLogListScreen::ShowTransferLogListScreen();
    }

    static void _PerformTransactionsOption(enTransactionsOptions Option)
    {
        switch (Option)
        {
        case enTransactionsOptions::Deposit:
        {
            system("cls");
            _ShowDepositScreen();
            _GoBackToTransactionsMenu();
            break;
        }
        case enTransactionsOptions::Withdraw:
        {
            system("cls");
            _ShowWithdrawScreen();
            _GoBackToTransactionsMenu();
            break;
        }
        case enTransactionsOptions::TotalBalance:
        {
            system("cls");
            _ShowTotalBalanceScreen();
            _GoBackToTransactionsMenu();
            break;
        }
        case enTransactionsOptions::Transfer:
        {
            system("cls");
            _ShowTransferScreen();
            _GoBackToTransactionsMenu();
            break;
        }
        case enTransactionsOptions::TransferLogList:
        {
            system("cls");
            _ShowTransferLogListScreen();
            _GoBackToTransactionsMenu();
            break;
        }
        case enTransactionsOptions::MainMenu:
        {
            // do nothing here, 'cause it will directly go back to main menu
        }
        }
    }

public:
	static void ShowTransactionsMenu()
	{
        if (!_CheckAccessRights(clsUser::enPermissions::Transactions))
        {
            return;
        }

		system("cls");

		_DrawScreenHeader("\t    Transactions Screen");

        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t\tTransactions Menu\n";
        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t[1] Deposit.\n";
        cout << setw(37) << left << "" << "\t[2] Withdraw.\n";
        cout << setw(37) << left << "" << "\t[3] Total Balance.\n";
        cout << setw(37) << left << "" << "\t[4] Transfer.\n";
        cout << setw(37) << left << "" << "\t[5] Transfer Log List.\n";
        cout << setw(37) << left << "" << "\t[6] Main Menu.\n";
        cout << setw(37) << left << "" << "===========================================\n";

        
        _PerformTransactionsOption((enTransactionsOptions)_ReadTransactionsOption());

	}


};

