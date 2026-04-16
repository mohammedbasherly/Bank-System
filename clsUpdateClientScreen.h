#pragma once

#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsBankClient.h"

using namespace std;

class clsUpdateClientScreen : protected clsScreen
{
private:
	static void _ReadClient(clsBankClient& Client)
	{
		Client.firstName = clsInputValidate::ReadString("\n\tFirstName: ");
		Client.lastName = clsInputValidate::ReadString("\n\tLastName: ");
		Client.email = clsInputValidate::ReadString("\n\tEmail: ");
		Client.phone = clsInputValidate::ReadString("\n\tPhone: ");
		Client.PinCode = clsInputValidate::ReadString("\n\tPinCode: ");
		Client.Balance = clsInputValidate::ReadDoubleNumber("\n\tBalance: ");
	}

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
	static void ShowUpdateClientScreen()
	{
		if (!_CheckAccessRights(clsUser::enPermissions::UpdateClient))
		{
			return;
		}

		_DrawScreenHeader("\tUpdate Client Screen");

		string AccountNumber = clsInputValidate::ReadString("\nEnter AccountNumber: ");

		while (!clsBankClient::IsClientExist(AccountNumber))
		{
			AccountNumber = clsInputValidate::ReadString("\nAccount Number doesn't exist, choose another one: ");
		}

		clsBankClient Client = clsBankClient::Find(AccountNumber);

		_PrintClientCard(Client);

		char Answer = 'n';
		cout << "\nAre you sure you want to update this client? [y/n]: ";
		cin >> Answer;

		if (Answer == 'y' || Answer == 'Y')
		{
			_ReadClient(Client);

			clsBankClient::enSaveResult SaveResult = Client.Save();

			switch (SaveResult)
			{
			case clsBankClient::enSaveResult::Succeeded:
			{
				cout << "\nAccount is Updated successfully\n";
				_PrintClientCard(Client);
				break;
			}
			case clsBankClient::enSaveResult::FailedEmptyObject:
			{
				cout << "\nAccount Updation is FAILED. (Object is Empty)\n";
				break;
			}
			default:
			{
				cout << "\nFAILED\n";
				break;
			}
			}
		}
		else
		{
			cout << "\nAccount Updation is Canceled\n";
		}




	}

};

