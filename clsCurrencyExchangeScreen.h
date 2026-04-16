#pragma once

#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsCurrenciesListScreen.h"
#include "clsFindCurrencyScreen.h"
#include "clsUpdateCurrencyRateScreen.h"
#include "clsCurrencyCalculatorScreen.h"

using namespace std;

class clsCurrencyExchangeScreen : protected clsScreen
{
private:
    enum enCurrencyExchangeOptions { CurrenciesList = 1, FindCurrency = 2, UpdateRate = 3,
                                     CurrencyCalculator = 4, MainMenu = 5 };

    static short _ReadCurrencyExchangeOption()
    {
        cout << setw(37) << left << "" << "Choose what you want to do? [1-5]: ";
        short Choice = clsInputValidate::ReadShortNumberBetween(1, 5, "\t\t\t\tChoose what you want to do? [1-5]: ");
        return Choice;
    }

    static void _GoBackToCurrencyExchangeMenu()
    {
        cout << setw(37) << left << "" << "\n\tPress any key to go back to Currency Exchange Menu...\n";
        system("pause>0");
        ShowCurrencyExchangeMenu();
    }

    static void _ShowCurrencyListScreen()
    {
        // cout << "\nCurrency List Screen will be here\n";
        clsCurrenciesListScreen::ShowCurrenciesListScreen();
    }

    static void _ShowFindCurrencyScreen()
    {
        // cout << "\nFind Currency Screen will be here.\n";
        clsFindCurrencyScreen::ShowFindCurrencyScreen();
    }

    static void _ShowUpdateRateScreen()
    {
        // cout << "\nUpdate Rate Screen will be here.\n";
        clsUpdateCurrencyRateScreen::ShowUpdateCurrencyRateScreen();
    }

    static void _ShowCurrencyCalculatorScreen()
    {
        // cout << "\nCurrency Calculator Screen will be here.\n";
        clsCurrencyCalculatorScreen::ShowCurrencyCalculatorScreen();
    }

    static void _PerformCurrencyExchangeOption(enCurrencyExchangeOptions Option)
    {
        switch (Option)
        {
        case enCurrencyExchangeOptions::CurrenciesList:
        {
            system("cls");
            _ShowCurrencyListScreen();
            _GoBackToCurrencyExchangeMenu();
            break;
        }
        case enCurrencyExchangeOptions::FindCurrency:
        {
            system("cls");
            _ShowFindCurrencyScreen();
            _GoBackToCurrencyExchangeMenu();
            break;
        }
        case enCurrencyExchangeOptions::UpdateRate:
        {
            system("cls");
            _ShowUpdateRateScreen();
            _GoBackToCurrencyExchangeMenu();
            break;
        }
        case enCurrencyExchangeOptions::CurrencyCalculator:
        {
            system("cls");
            _ShowCurrencyCalculatorScreen();
            _GoBackToCurrencyExchangeMenu();
            break;
        }
        case enCurrencyExchangeOptions::MainMenu:
        {
            // Nothing
        }
        default:
        {
            // Nothing
        }
        }
    }

public:
	static void ShowCurrencyExchangeMenu()
	{
        if (!_CheckAccessRights(clsUser::enPermissions::CurrencyExchange))
        {
            return;
        }

		system("cls");

		_DrawScreenHeader("\t\tCurrency Exchange Screen");

        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t\tCurrency Exchange Menu\n";
        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t[1] Currencies List.\n";
        cout << setw(37) << left << "" << "\t[2] Find Currency.\n";
        cout << setw(37) << left << "" << "\t[3] Update Rate.\n";
        cout << setw(37) << left << "" << "\t[4] Currency Calculator.\n";
        cout << setw(37) << left << "" << "\t[5] Main Menu.\n";
        cout << setw(37) << left << "" << "===========================================\n";

        _PerformCurrencyExchangeOption((enCurrencyExchangeOptions)_ReadCurrencyExchangeOption());
	}


};

