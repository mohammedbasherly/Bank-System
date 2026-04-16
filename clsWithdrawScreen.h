#pragma once

#include <iostream>
#include "clsInputValidate.h"
#include "clsScreen.h"
#include "clsBankClient.h"

class clsWithdrawScreen : protected clsScreen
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

	static string _ReadAccountNumber()
	{
		string AccountNumber = clsInputValidate::ReadString("\nEnter Account Number: ");
		while (!clsBankClient::IsClientExist(AccountNumber))
		{
			AccountNumber = clsInputValidate::ReadString("\nAccount Number does not exist, enter another one: ");
		}
		return AccountNumber;
	}

public:
	static void ShowWithdrawScreen()
	{
		_DrawScreenHeader("\t    Withdraw Screen");

		string AccountNumber = _ReadAccountNumber();

		clsBankClient Client = clsBankClient::Find(AccountNumber);

		_PrintClientCard(Client);

		cout << "\nEnter Amount to Withdraw: ";
		double Amount = clsInputValidate::ReadDoubleNumberBetween(1, Client.Balance, "\nEnter a valid Amount: ");

		char Answer = 'n';
		cout << "\nAre you sure you want to complete this operation? [y/n]: ";
		cin >> Answer;

		if (Answer == 'y' || Answer == 'Y')
		{
			if (Client.Withdraw(Amount))
			{
				cout << "\nWithdraw Operation is completed successfully :)";
				cout << "\nNew Balance is: " << Client.Balance << endl;
			}
			else
			{
				cout << "\nWithdraw Operation is Failed :(\n";
			}
		}
		else
		{
			cout << "\nOperation is Canceled\n";
		}




	}

};

