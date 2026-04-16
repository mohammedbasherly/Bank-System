#pragma once

#include <iostream>
#include "clsInputValidate.h"
#include "clsScreen.h"
#include "clsUser.h"

using namespace std;

class clsFindUserScreen : protected clsScreen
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
	static void ShowFindUserScreen()
	{
		_DrawScreenHeader("\t    Find User Screen");

		string UserName = clsInputValidate::ReadString("\nEnter UserName: ");
		while (!clsUser::IsUserExist(UserName))
		{
			UserName = clsInputValidate::ReadString("\nUserName is not found, choose another one: ");
		}

		clsUser User = clsUser::Find(UserName);

		if (!User.IsEmpty())
		{
			cout << "\nUser is FOUND.\n";
		}
		else
		{
			cout << "\nUser was NOT FOUND\n";
		}

		_PrintUserCard(User);

	}


};

