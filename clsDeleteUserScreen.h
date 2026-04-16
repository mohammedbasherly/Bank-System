#pragma once

#include <iostream>
#include "clsScreen.h"
#include "clsUser.h"
#include "clsInputValidate.h"

using namespace std;

class clsDeleteUserScreen : protected clsScreen
{
private:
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
	static void ShowDeleteUserScreen()
	{
		_DrawScreenHeader("\t    Delete User Screen");

		string UserName = clsInputValidate::ReadString("\nEnter UserName: ");

		while (!clsUser::IsUserExist(UserName))
		{
			UserName = clsInputValidate::ReadString("\nUserName doesn't exist, choose another one: ");
		}

		clsUser User = clsUser::Find(UserName);

		_PrintUserCard(User);

		char Answer = 'n';
		cout << "\nAre you sure you want to delete this user? [y/n]: ";
		cin >> Answer;

		if (tolower(Answer) == 'y')
		{
			if (User.Delete())
			{
				cout << "\nUser is DELETED successfully.\n";
				_PrintUserCard(User);
			}
			else
			{
				cout << "\nUser deletion is FAILED.\n";
			}
		}
		else
		{
			cout << "\nOperation is Canceled.\n";
		}


	}


};