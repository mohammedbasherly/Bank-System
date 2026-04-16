#pragma once

#include <iostream>
#include "clsScreen.h"
#include "clsCurrency.h"
#include "clsInputValidate.h"

using namespace std;

class clsUpdateCurrencyRateScreen : protected clsScreen
{
private:
	static void _PrintCurrencyCard(clsCurrency Currency)
	{
		cout << "\nCurrency Card:";
		cout << "\n----------------";
		cout << "\nCountry : " << Currency.Country();
		cout << "\nCode    : " << Currency.CurrencyCode();
		cout << "\nName    : " << Currency.CurrencyName();
		cout << "\nRate(1$): " << Currency.Rate();
		cout << "\n----------------\n";
	}

	static float _ReadRate()
	{
		cout << "\nUpdate Currency Rate:";
		cout << "\n_____________________";
		cout << "\nEnter New Rate: ";
		float NewRate = clsInputValidate::ReadFloatNumberBetween(0.001, numeric_limits<float>::max());
		return NewRate;
	}

public:
	static void ShowUpdateCurrencyRateScreen()
	{
		_DrawScreenHeader("\tUpdate Currency Rate");

		string CurrencyCode = clsInputValidate::ReadString("\nPlease Enter Currency Code: ");
		while (!clsCurrency::IsCurrencyExist(CurrencyCode))
		{
			CurrencyCode = clsInputValidate::ReadString("\nCurrency Code doesn't exist, please enter again: ");
		}

		clsCurrency Currency = clsCurrency::FindByCode(CurrencyCode);

		_PrintCurrencyCard(Currency);

		char Answer;
		cout << "\nAre you sure you want to update the rate of this country? [y/n]: ";
		cin >> Answer;

		if (tolower(Answer) == 'y')
		{
			if (Currency.UpdateRate(_ReadRate()))
			{
				cout << "\nCurrency Rate Updated Successfully.\n";
				_PrintCurrencyCard(Currency);
			}
			else
			{
				cout << "\nUpdate Operation is FAILED.\n";
			}
		}
		else
		{
			cout << "\nOperation is Canceled.\n";
		}
	}

};

