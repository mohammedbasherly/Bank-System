#pragma once

#include <iostream>
#include "clsScreen.h"
#include "clsUser.h"
#include "clsInputValidate.h"

using namespace std;

class clsAddNewUserScreen : protected clsScreen
{
private:
	static int _ReadPermissions()
	{
		int Permissions = 0;
		char Answer = 'n';

		cout << "\nDo you want to give Full-Access? [y/n]: ";
		cin >> Answer;
		if (tolower(Answer) == 'y')
		{
			return -1;
		}

		cout << "\nDo you want to give access to:";

		cout << "\n  Show Clients List? [y/n]: ";
		cin >> Answer;
		if (tolower(Answer) == 'y')
		{
			Permissions += clsUser::enPermissions::ShowClientsList;
		}

		cout << "\n  Add New Client? [y/n]: ";
		cin >> Answer;
		if (tolower(Answer) == 'y')
		{
			Permissions += clsUser::enPermissions::AddNewClient;
		}

		cout << "\n  Delete Client? [y/n]: ";
		cin >> Answer;
		if (tolower(Answer) == 'y')
		{
			Permissions += clsUser::enPermissions::DeleteClient;
		}

		cout << "\n  Update Client? [y/n]: ";
		cin >> Answer;
		if (tolower(Answer) == 'y')
		{
			Permissions += clsUser::enPermissions::UpdateClient;
		}

		cout << "\n  Find Client? [y/n]: ";
		cin >> Answer;
		if (tolower(Answer) == 'y')
		{
			Permissions += clsUser::enPermissions::FindClient;
		}

		cout << "\n  Transactions? [y/n]: ";
		cin >> Answer;
		if (tolower(Answer) == 'y')
		{
			Permissions += clsUser::enPermissions::Transactions;
		}

		cout << "\n  Manage Users? [y/n]: ";
		cin >> Answer;
		if (tolower(Answer) == 'y')
		{
			Permissions += clsUser::enPermissions::ManageUsers;
		}

		cout << "\n  Login Register? [y/n]: ";
		cin >> Answer;
		if (tolower(Answer) == 'y')
		{
			Permissions += clsUser::enPermissions::LoginRegister;
		}

		return Permissions;
	}

	static void _ReadUser(clsUser& User)
	{
		User.firstName = clsInputValidate::ReadString("\nFirstName: ");
		User.lastName = clsInputValidate::ReadString("\nLastName: ");
		User.email = clsInputValidate::ReadString("\nEmail: ");
		User.phone = clsInputValidate::ReadString("\nPhone: ");
		User.Password = clsInputValidate::ReadString("\nPassword: ");
		User.Permissions = _ReadPermissions();
	}

	static void _PrintUserCard(clsUser User)
	{
		cout << "\nUser Card:";
		cout << "\n_________________";
		cout << "\nUserName: " << User.UserName();
		cout << "\nFirstName: " << User.firstName;
		cout << "\nLastName: " << User.lastName;
		cout << "\nEmail: " << User.email;
		cout << "\nPhone: " << User.phone;
		cout << "\nPassword: " << User.Password;
		cout << "\nPermissions: " << User.Permissions;
		cout << "\n_________________\n";
	}

public:
	static void ShowAddNewUserScreen()
	{
		_DrawScreenHeader("\t    Add New User Screen");

		string UserName = clsInputValidate::ReadString("\nEnter UserName: ");
		while (clsUser::IsUserExist(UserName))
		{
			UserName = clsInputValidate::ReadString("\nUserName already exists, choose another one: ");
		}

		clsUser NewUser = clsUser::GetAddNewUserObject(UserName);

		_ReadUser(NewUser);

		clsUser::enSaveResults SaveResult = NewUser.Save();

		switch (SaveResult)
		{
		case clsUser::enSaveResults::Succeeded:
		{
			cout << "\nUser is Added successfully.\n";
			_PrintUserCard(NewUser);
			break;
		}
		case clsUser::enSaveResults::FailedUserNameInUse:
		{
			cout << "\nUser addition is FAILED 'cause UserName is in Use";
			break;
		}
		case clsUser::enSaveResults::FailedEmptyObject:
		{
			cout << "\nUser addition is FAILED, 'cause of Empty Object";
			break;
		}
		default:
		{
			cout << "\nFAILED";
			break;
		}
		}
	}

};

