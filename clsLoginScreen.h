#pragma once

#include <iostream>
#include "Global.h"
#include "clsScreen.h"
#include "clsUser.h"
#include "clsInputValidate.h"
#include "clsMainMenuScreen.h"
#include <fstream>

using namespace std;

class clsLoginScreen : protected clsScreen
{
private:
	static bool _Login()
	{
		bool LoginFailed = false;
		string UserName, Password;
		short FailedLoginCount = 0;
		do
		{
			if (LoginFailed)
			{
				FailedLoginCount++;
				cout << "\nInvalid UserName/Password.";
				cout << "\nYou have " << (3 - FailedLoginCount) << " trial(s) to login.\n";
			}

			if (FailedLoginCount == 3)
			{
				cout << "\nYou are locked after 3 failed trials.\n";
				return false;
			}

			UserName = clsInputValidate::ReadString("\nUserName: ");
			Password = clsInputValidate::ReadString("Password: ");

			CurrentUser = clsUser::Find(UserName, Password);

			LoginFailed = CurrentUser.IsEmpty();

		} while (LoginFailed);

		CurrentUser.RegisterLogIn();

		clsMainMenuScreen::ShowMainMenu();

		return true;
	}

public:
	static bool ShowLoginScreen()
	{
		system("cls");
		_DrawScreenHeader("\t    Login Screen");
		return _Login();
	}

};

