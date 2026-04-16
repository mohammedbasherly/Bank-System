#pragma once

#include <iostream>
#include "clsInputValidate.h"
#include "clsScreen.h"
#include "clsBankClient.h"

class clsDepositScreen : protected clsScreen
{
private:
	static void _PrintClientCard(clsBankClient Client)
	{
		cout << "\nClient Card:";
		cout << "\n_________________";
		cout << "\nAcc. Number: " << Client.AccountNumber();
		cout << "\nFirstName: " << Client.firstName;
		cout << "\nLastName: " << Client.lastName;
		cout << "\nEmail: " << Client.email;
		cout << "\nPhone: " << Client.phone;
		cout << "\nPinCode: " << Client.PinCode;
		cout << "\nBalance: " << Client.Balance;
		cout << "\n_________________\n";
	}

public:
	static void ShowDepositScreen()
	{
		_DrawScreenHeader("\t    Deposit Screen");

		string AccountNumber = clsInputValidate::ReadString("\nEnter Account Number: ");

		while (!clsBankClient::IsClientExist(AccountNumber))
		{
			AccountNumber = clsInputValidate::ReadString("\nAccount Number does not exist, choose another one: ");
		}

		clsBankClient Client = clsBankClient::Find(AccountNumber);
		_PrintClientCard(Client);

		cout << "\nEnter Amount to Deposit: ";
		double Amount = clsInputValidate::ReadDoubleNumberBetween(1, DBL_MAX, "\nEnter a valid Amount: ");

		char Answer = 'n';
		cout << "\nAre you sure you want to complete this operation? [y/n]: ";
		cin >> Answer;

		if (Answer == 'y' || Answer == 'Y')
		{
			if (Client.Deposit(Amount))
			{
				cout << "\nAmount is deposited successfully :)\n";
				cout << "\nNew Balance is " << Client.Balance << endl;
			}
			else
			{
				cout << "\nOperation is Failed :(\n";
			}
		}
		else
		{
			cout << "\nOperation is Canceled\n";
		}




	}
};

