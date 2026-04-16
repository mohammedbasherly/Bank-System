#pragma once

#include <iostream>
#include "E:\Libraries\C++\clsPerson.h"
#include "E:\Libraries\C++\clsString.h"
#include "E:\Libraries\C++\clsDate.h"
#include <fstream>
#include <string>
#include <vector>
#include "clsUtil.h"

using namespace std;

class clsUser : public clsPerson
{
private:
	enum enMode { Empty = 1, Update = 2, AddNew = 3 };
	enMode _Mode;
	string _UserName;
	string _Password;
	int _Permissions;

	bool _MarkedForDelete = false;

	static clsUser _ConvertLineToUserObject(string Line, string Seperator = "#//#")
	{
		vector<string> vLines = clsString::Split(Line, Seperator);
		return clsUser(enMode::Update, vLines[0], vLines[1], vLines[2], vLines[3], vLines[4], clsUtil::DecryptText(vLines[5]), stoi(vLines[6]));
	}

	static clsUser _GetEmptyUserObject()
	{
		return clsUser(enMode::Empty, "", "", "", "", "", "", 0);
	}

	string _ConvertUserObjectToLine(clsUser User, string Seperator = "#//#")
	{
		string Line = "";
		Line += User.firstName + Seperator;
		Line += User.lastName + Seperator;
		Line += User.email + Seperator;
		Line += User.phone + Seperator;
		Line += User.UserName() + Seperator;
		Line += clsUtil::EncryptText(User.Password) + Seperator;
		Line += to_string(User.Permissions);
		return Line;
	}

	void _SaveUsersDataToFile(vector<clsUser> vUsers)
	{
		fstream UsersFile;
		UsersFile.open("Users.txt", ios::out);

		if (UsersFile.is_open())
		{
			for (clsUser User : vUsers)
			{
				if (!User.MarkedForDelete)
				{
					UsersFile << _ConvertUserObjectToLine(User) << endl;
				}
			}
			UsersFile.close();
		}
	}

	static vector<clsUser> _LoadUsersDataFromFile()
	{
		vector<clsUser> vUsers;

		fstream UsersFile;
		UsersFile.open("Users.txt", ios::in);

		if (UsersFile.is_open())
		{
			string Line = "";
			while (getline(UsersFile, Line))
			{
				vUsers.push_back(_ConvertLineToUserObject(Line));
			}

			UsersFile.close();
		}


		return vUsers;
	}

	void _AddDataLineToFile(string DataLine)
	{
		fstream UsersFile;
		UsersFile.open("Users.txt", ios::app);

		if (UsersFile.is_open())
		{
			UsersFile << DataLine << endl;

			UsersFile.close();
		}
	}

	void _Update()
	{
		vector<clsUser> vUsers = _LoadUsersDataFromFile();

		for (clsUser &User : vUsers)
		{
			if (User.UserName() == _UserName)
			{
				User = *this;
				break;
			}
		}
		_SaveUsersDataToFile(vUsers);
	}

	void _AddNewUser()
	{
		_AddDataLineToFile(_ConvertUserObjectToLine(*this));
	}

	string _PrepareLogInRecord(string Seperator = "#//#")
	{
		return (clsDate::GetSystemDateTime() + Seperator + _UserName + Seperator
			+ clsUtil::EncryptText(_Password) + Seperator + to_string(_Permissions));
	}

	struct stLoginRegisterRecord;
	static stLoginRegisterRecord _ConvertLineToLoginRegisterRecord(string Line, string Seperator = "#//#")
	{
		stLoginRegisterRecord LoginRegisterRecord;

		vector<string> vWords = clsString::Split(Line, Seperator);

		LoginRegisterRecord.DateTime = vWords[0];
		LoginRegisterRecord.UserName = vWords[1];
		LoginRegisterRecord.Password = clsUtil::DecryptText(vWords[2]);
		LoginRegisterRecord.Permissions = stoi(vWords[3]);
		
		return LoginRegisterRecord;
	}

public:
	enum enPermissions {
		All = -1, ShowClientsList = 1, AddNewClient = 2, DeleteClient = 4,
		UpdateClient = 8, FindClient = 16, Transactions = 32, ManageUsers = 64, LoginRegister = 128,
		CurrencyExchange = 256
	};

	struct stLoginRegisterRecord
	{
		string DateTime = "";
		string UserName = "";
		string Password = "";
		int Permissions = 0;
	};
	
	clsUser(enMode Mode, string FirstName, string LastName, string Email, string Phone,
		string UserName, string Password, int Permissions)
		: clsPerson(FirstName, LastName, Email, Phone)
	{
		_Mode = Mode;
		_UserName = UserName;
		_Password = Password;
		_Permissions = Permissions;
	}
	
	string UserName()
	{
		return _UserName;
	}

	string GetPassword()
	{
		return _Password;
	}
	void SetPassword(string Password)
	{
		_Password = Password;
	}
	__declspec(property(get = GetPassword, put = SetPassword)) string Password;

	int GetPermissions()
	{
		return _Permissions;
	}
	void SetPermissions(int Permissions)
	{
		_Permissions = Permissions;
	}
	__declspec(property(get = GetPermissions, put = SetPermissions)) int Permissions;

	bool GetMarkedForDelete()
	{
		return _MarkedForDelete;
	}
	void SetMarkedForDelete(bool MarkedForDelete)
	{
		_MarkedForDelete = MarkedForDelete;
	}
	__declspec(property(get = GetMarkedForDelete, put = SetMarkedForDelete)) bool MarkedForDelete;

	bool IsEmpty()
	{
		return (_Mode == enMode::Empty);
	}

	static clsUser Find(string UserName)
	{
		fstream UsersFile;
		UsersFile.open("Users.txt", ios::in);

		if (UsersFile.is_open())
		{
			string Line = "";
			while (getline(UsersFile, Line))
			{
				clsUser User = _ConvertLineToUserObject(Line);
				if (User.UserName() == UserName)
					return User;
			}
			UsersFile.close();
		}
		return _GetEmptyUserObject();
	}

	static clsUser Find(string UserName, string Password)
	{
		fstream UsersFile;
		UsersFile.open("Users.txt", ios::in);

		if (UsersFile.is_open())
		{
			string Line = "";
			while (getline(UsersFile, Line))
			{
				clsUser User = _ConvertLineToUserObject(Line);
				if (User.UserName() == UserName && User.Password == Password)
					return User;
			}
			UsersFile.close();
		}
		return _GetEmptyUserObject();
	}

	static clsUser GetAddNewUserObject(string UserName)
	{
		return clsUser(enMode::AddNew, "", "", "", "", UserName, "", 0);
	}

	static bool IsUserExist(string UserName)
	{
		clsUser User = Find(UserName);
		return !(User.IsEmpty());
	}

	enum enSaveResults { Succeeded = 1, FailedEmptyObject = 2, FailedUserNameInUse = 3, Failed = 4 };

	enSaveResults Save()
	{
		switch (_Mode)
		{
		case enMode::Update:
		{
			_Update();
			return enSaveResults::Succeeded;
		}
		case enMode::AddNew:
		{
			if (!IsUserExist(_UserName))
			{
				_AddNewUser();
				_Mode = enMode::Update;
				return enSaveResults::Succeeded;
			}
			else
			{
				return enSaveResults::FailedUserNameInUse;
			}
		}
		case enMode::Empty:
		{
			return enSaveResults::FailedEmptyObject;
		}
		}

	}

	bool Delete()
	{
		if (!IsUserExist(_UserName))
		{
			return false;
		}

		vector<clsUser> vUsers = _LoadUsersDataFromFile();

		for (clsUser& User : vUsers)
		{
			if (User.UserName() == _UserName)
			{
				User.MarkedForDelete = true;
				break;
			}
		}

		_SaveUsersDataToFile(vUsers);
		*this = _GetEmptyUserObject();

		return true;
	}

	static vector<clsUser> GetUsersList()
	{
		return _LoadUsersDataFromFile();
	}

	bool CheckAccessPermission(enPermissions Permission)
	{
		if (this->Permissions == enPermissions::All)
			return true;

		if ((this->Permissions & Permission) == Permission)
			return true;
		else
			false;
	}

	void RegisterLogIn(string Seperator = "#//#")
	{
		fstream LoginRegisterFile;
		LoginRegisterFile.open("LoginRegister.txt", ios:: out | ios::app);

		if (LoginRegisterFile.is_open())
		{
			string Record = _PrepareLogInRecord();

			LoginRegisterFile << Record << endl;

			LoginRegisterFile.close();
		}

	}

	static vector<stLoginRegisterRecord> GetLoginRegisterList()
	{
		vector<stLoginRegisterRecord> vLogins;

		fstream File;
		File.open("LoginRegister.txt", ios::in);

		if (File.is_open())
		{
			string Line = "";
			stLoginRegisterRecord LoginRegisterRecord;

			while (getline(File, Line))
			{
				LoginRegisterRecord = _ConvertLineToLoginRegisterRecord(Line);
				vLogins.push_back(LoginRegisterRecord);
			}

			File.close();
		}

		return vLogins;
	}

	

};

