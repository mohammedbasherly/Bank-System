#pragma once

#include <iostream>
#include "clsScreen.h"
#include "clsCurrency.h"
#include "clsInputValidate.h"

using namespace std;

class clsCurrencyCalculatorScreen : protected clsScreen
{
private:

	static void _PrintCurrencyCard(clsCurrency Currency, string Message)
	{
		cout << Message;
		cout << "\n----------------";
		cout << "\nCountry : " << Currency.Country();
		cout << "\nCode    : " << Currency.CurrencyCode();
		cout << "\nName    : " << Currency.CurrencyName();
		cout << "\nRate(1$): " << Currency.Rate();
		cout << "\n----------------\n";
	}

	static clsCurrency _GetCurrency(string Title)
	{
		string CurrencyCode = clsInputValidate::ReadString(Title);
		while (!clsCurrency::IsCurrencyExist(CurrencyCode))
		{
			CurrencyCode = clsInputValidate::ReadString("\nCurrency Code doesn't exist, Please enter again: ");
		}
		clsCurrency Currency = clsCurrency::FindByCode(CurrencyCode);
		return Currency;
	}

	static float _ReadAmount()
	{
		cout << "\nEnter Amount to Exchange: ";
		float Amount = clsInputValidate::ReadFloatNumberBetween(1, numeric_limits<float>::max());
		return Amount;
	}

	static void _PrintCalculationsResults(float Amount, clsCurrency CurrencyFrom, clsCurrency CurrencyTo)
	{
		_PrintCurrencyCard(CurrencyFrom, "\nConvert From:");

		cout << "\n" << Amount << " " << CurrencyFrom.CurrencyCode() << " = "
			<< CurrencyFrom.ConvertToUSD(Amount) << " USD\n";

		if (CurrencyTo.CurrencyName() == "USD")
			return;

		_PrintCurrencyCard(CurrencyTo, "\nTo:");

		cout << "\n" << Amount << " " << CurrencyFrom.CurrencyName() << " = "
			<< CurrencyFrom.ConvertToOtherCurrency(Amount, CurrencyTo) << " " << CurrencyTo.CurrencyName() << endl;

	}

public:
	static void ShowCurrencyCalculatorScreen()
	{
		char Continue = 'n';

		do
		{
			system("cls");

			_DrawScreenHeader("\tCurrency Calculator Screen");

			clsCurrency CurrencyFrom = _GetCurrency("\nEnter Currency1 Code: ");
			clsCurrency CurrencyTo = _GetCurrency("\nEnter Currency2 Code: ");

			float Amount = _ReadAmount();

			_PrintCalculationsResults(Amount, CurrencyFrom, CurrencyTo);

			cout << "\nDo you want to perform another calculation? [y/n]: ";
			cin >> Continue;
		} while (tolower(Continue) == 'y');

	}

};

