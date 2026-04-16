#pragma once

#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsBankClient.h"
using namespace std;

class clsAddNewClientScreen : protected clsScreen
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
	static void ShowAddNewClientScreen()
	{
		if (!_CheckAccessRights(clsUser::enPermissions::AddNewClient))
		{
			return;
		}

		_DrawScreenHeader("\t    Add New Client");

		string AccountNumber = clsInputValidate::ReadString("\nEnter\n\tAccount Number: ");

		while (clsBankClient::IsClientExist(AccountNumber))
		{
			AccountNumber = clsInputValidate::ReadString("\n\tAccount Number already exists, enter another one: ");
		}

		clsBankClient NewClient = clsBankClient::GetAddNewClientObject(AccountNumber);

		_ReadClient(NewClient);

		clsBankClient::enSaveResult SaveResult = NewClient.Save();

		switch (SaveResult)
		{
		case clsBankClient::enSaveResult::Succeeded:
		{
			cout << "\nAccount is added successfully\n";
			_PrintClientCard(NewClient);
			break;
		}
		case clsBankClient::enSaveResult::FailedAccountNumberInUse:
		{
			cout << "\nAccount addition is FAILED. (Account Number is in use)\n";
			break;
		}
		case clsBankClient::enSaveResult::FailedEmptyObject:
		{
			cout << "\nAccount addition is FAILED. (Object is Empty)\n";
			break;
		}
		default:
		{
			cout << "\nFAILED\n";
			break;
		}
		}


	}

};

