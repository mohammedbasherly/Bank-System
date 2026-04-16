#pragma once

#include <iostream>
#include "clsInputValidate.h"
#include "clsScreen.h"
#include "clsBankClient.h"
#include "Global.h"

using namespace std;

class clsTransferScreen : protected clsScreen
{
private:
	static void _PrintClientCard(clsBankClient Client)
	{
		cout << "\nClient Card:";
		cout << "\n_________________";
		cout << "\nFullName   : " << Client.fullName;
		cout << "\nAcc. Number: " << Client.AccountNumber();
		cout << "\nBalance    : " << Client.Balance;
		cout << "\n_________________\n";
	}

	static string _ReadAccountNumber(string Message)
	{
		string AccountNumber = clsInputValidate::ReadString(Message);
		while (!clsBankClient::IsClientExist(AccountNumber))
		{
			AccountNumber = clsInputValidate::ReadString("\nAccount Number is not found, Enter another one: ");
		}
		return AccountNumber;
	}

public:
	static void ShowTransferScreen()
	{
		_DrawScreenHeader("\t    Transfer Screen");

		clsBankClient SourceClient = clsBankClient::Find(_ReadAccountNumber("\nEnter Account Number to Transfer From: "));
		_PrintClientCard(SourceClient);

		clsBankClient DestinationClient = clsBankClient::Find(_ReadAccountNumber("\nEnter Account Number to Transfer To: "));
		_PrintClientCard(DestinationClient);

		cout << "\nEnter Transfer Amount: ";
		double Amount = clsInputValidate::ReadDoubleNumberBetween(0, SourceClient.Balance, "\nAmount Exceeded the available balance, enter another amount: ");

		char Answer = 'n';
		cout << "\nAre you sure you want to perform this operation? [y/n]: ";
		cin >> Answer;

		if (tolower(Answer) == 'y')
		{
			if (SourceClient.AccountNumber() == DestinationClient.AccountNumber())
			{
				cout << "\nOperation is FAILED, 'cause Source and Destination Account Numbers are the same!!\n";
				return;
			}

			if (SourceClient.Transfer(Amount, DestinationClient, CurrentUser.UserName()))
			{
				cout << "\nTransfer is Done Successfully.\n\n";
				_PrintClientCard(SourceClient);
				_PrintClientCard(DestinationClient);
			}
			else
			{
				cout << "\nTransfer Operation is FAILED.\n";
			}
		}
		else
		{
			cout << "\nOperation is Canceled.\n";
		}




	}

};

