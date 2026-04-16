#pragma once

#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include "E:\Libraries\C++\clsPerson.h"
#include "E:\Libraries\C++\clsString.h"

using namespace std;

class clsBankClient : public clsPerson
{
private:
	enum enMode { Empty = 1, Update = 2, AddNew = 3 };
	enMode _Mode;
	string _AccountNumber;
	string _PinCode;
	double _Balance;
	bool _MarkedForDelete = false;

	static clsBankClient _ConvertLineToClientObject(string Line, string Seperator = "#//#")
	{
		vector<string> vClientData = clsString::Split(Line, Seperator);

		return clsBankClient(enMode::Update, vClientData[0], vClientData[1], vClientData[2],
			vClientData[3], vClientData[4], vClientData[5], stod(vClientData[6]));
	}

	static clsBankClient _GetEmptyClientObject()
	{
		return clsBankClient(enMode::Empty, "", "", "", "", "", "", 0);
	}

	static vector<clsBankClient> _LoadClientsDataFromFile()
	{
		vector<clsBankClient> vClients;

		fstream ClientsFile;
		ClientsFile.open("Clients.txt", ios::in);

		if (ClientsFile.is_open())
		{
			string Line = "";
			while (getline(ClientsFile, Line))
			{
				vClients.push_back(_ConvertLineToClientObject(Line));
			}

			ClientsFile.close();
		}

		return vClients;
	}

	string _ConvertClientObjectToDataLine(clsBankClient Client, string Seperator = "#//#")
	{
		string DataLine = Client.firstName + Seperator;
		DataLine += Client.lastName + Seperator;
		DataLine += Client.email + Seperator;
		DataLine += Client.phone + Seperator;
		DataLine += Client.AccountNumber() + Seperator;
		DataLine += Client.PinCode + Seperator;
		DataLine += to_string(Client.Balance);
		return DataLine;
	}

	void _SaveClientsDataToFile(vector<clsBankClient> vClients)
	{
		fstream ClientsFile;
		ClientsFile.open("Clients.txt", ios::out);

		if (ClientsFile.is_open())
		{
			for (clsBankClient& C : vClients)
			{
				if (C.MarkedForDelete == false)
				{
					ClientsFile << _ConvertClientObjectToDataLine(C) << endl;
				}
			}

			ClientsFile.close();
		}
	}

	void _Update()
	{
		vector<clsBankClient> vClients = _LoadClientsDataFromFile();

		for (clsBankClient& C : vClients)
		{
			if (C.AccountNumber() == AccountNumber())
			{
				C = *this;
				break;
			}
		}

		_SaveClientsDataToFile(vClients);
	}

	void _AddDataLineToFile(string DataLine)
	{
		fstream ClientsFile;
		ClientsFile.open("Clients.txt", ios::app);

		if (ClientsFile.is_open())
		{
			ClientsFile << DataLine << endl;

			ClientsFile.close();
		}
	}

	void _AddNewClient()
	{
		_AddDataLineToFile(_ConvertClientObjectToDataLine(*this));
	}

	string _PrepareTransferLogRecord(double Amount, clsBankClient DestinationClient, string UserName,  string Seperator = "#//#")
	{
		string Record = "";

		Record += clsDate::GetSystemDateTime() + Seperator;
		Record += _AccountNumber + Seperator;
		Record += DestinationClient.AccountNumber() + Seperator;
		Record += to_string(Amount) + Seperator;
		Record += to_string(_Balance) + Seperator;
		Record += to_string(DestinationClient.Balance) + Seperator;
		Record += CurrentUser.UserName();

		return Record;
	}

	void _RegisterTransferLog(double Amount, clsBankClient DestinationClient, string UserName, string Seperator = "#//#")
	{
		fstream TransferLogFile;
		TransferLogFile.open("TransferLog.txt", ios::out | ios::app);

		if (TransferLogFile.is_open())
		{
			string Record = _PrepareTransferLogRecord(Amount, DestinationClient, UserName);

			TransferLogFile << Record << endl;

			TransferLogFile.close();
		}
	}

	struct stTransferLogRecord;
	static stTransferLogRecord _ConvertLineToStTransferLogRecord(string Line, string Seperator = "#//#")
	{
		stTransferLogRecord TransferLog;

		vector<string> vWords = clsString::Split(Line, Seperator);

		TransferLog.DateTime = vWords[0];
		TransferLog.SAccountNumber = vWords[1];
		TransferLog.DAccountNumber = vWords[2];
		TransferLog.Amount = stod(vWords[3]);
		TransferLog.SBalanceAfter = stod(vWords[4]);
		TransferLog.DBalanceAfter = stod(vWords[5]);
		TransferLog.UserName = vWords[6];

		return TransferLog;
	}

public:
	struct stTransferLogRecord
	{
		string DateTime = "";
		string SAccountNumber = "";
		string DAccountNumber = "";
		double Amount = 0;
		double SBalanceAfter = 0;
		double DBalanceAfter = 0;
		string UserName = "";
	};

	clsBankClient(enMode Mode, string FirstName, string LastName, string Email, string Phone,
		string AccountNumber, string PinCode, double Balance)
		: clsPerson(FirstName, LastName, Email, Phone)
	{
		_Mode = Mode;
		_AccountNumber = AccountNumber;
		_PinCode = PinCode;
		_Balance = Balance;
	}

	string AccountNumber()
	{
		return _AccountNumber;
	}

	void SetPinCode(string PinCode)
	{
		_PinCode = PinCode;
	}
	string GetPinCode()
	{
		return _PinCode;
	}
	__declspec(property(get = GetPinCode, put = SetPinCode)) string PinCode;

	void SetBalance(double Balance)
	{
		_Balance = Balance;
	}
	double GetBalance()
	{
		return _Balance;
	}
	__declspec(property(get = GetBalance, put = SetBalance)) double Balance;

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

	static clsBankClient Find(string AccountNumber)
	{
		fstream ClientsFile;
		ClientsFile.open("Clients.txt", ios::in);

		if (ClientsFile.is_open())
		{
			string Line = "";
			while (getline(ClientsFile, Line))
			{
				clsBankClient Client = _ConvertLineToClientObject(Line);

				if (Client.AccountNumber() == AccountNumber)
				{
					ClientsFile.close();
					return _ConvertLineToClientObject(Line);
				}
			}
			ClientsFile.close();
		}

		return _GetEmptyClientObject();
	}

	static clsBankClient Find(string AccountNumber, string PinCode)
	{
		fstream ClientsFile;
		ClientsFile.open("Clients.txt", ios::in);

		if (ClientsFile.is_open())
		{
			string Line = "";
			while (getline(ClientsFile, Line))
			{
				clsBankClient Client = _ConvertLineToClientObject(Line);

				if (Client.AccountNumber() == AccountNumber && Client.GetPinCode() == PinCode)
				{
					ClientsFile.close();
					return _ConvertLineToClientObject(Line);
				}
			}
			ClientsFile.close();
		}

		return _GetEmptyClientObject();
	}

	static bool IsClientExist(string AccountNumber)
	{
		clsBankClient Client = Find(AccountNumber);
		return (!Client.IsEmpty());
	}

	enum enSaveResult { FailedEmptyObject = 1, Succeeded = 2, FailedAccountNumberInUse = 3 };

	enSaveResult Save()
	{
		switch (_Mode)
		{
		case enMode::Empty:
		{
			if (IsEmpty())
			{
				return enSaveResult::FailedEmptyObject;
			}
			break;
		}
		case enMode::Update:
		{
			_Update();
			return enSaveResult::Succeeded;
		}
		case enMode::AddNew:
		{
			if (IsClientExist(_AccountNumber))
				return enSaveResult::FailedAccountNumberInUse;
			else
			{
				_AddNewClient();
				_Mode = enMode::Update;
				return enSaveResult::Succeeded;
			}
		}
		default:
		{
			return enSaveResult::FailedEmptyObject;
		}
		}
	}

	static clsBankClient GetAddNewClientObject(string AccountNumber)
	{
		return clsBankClient(enMode::AddNew, "", "", "", "", AccountNumber, "", 0);
	}

	bool Delete()
	{
		if (!IsClientExist(_AccountNumber))
		{
			return false;
		}

		vector<clsBankClient> vClients = _LoadClientsDataFromFile();

		for (clsBankClient& C : vClients)
		{
			if (C.AccountNumber() == _AccountNumber)
			{
				C.MarkedForDelete = true;
				break;
			}
			//return false;
		}

		_SaveClientsDataToFile(vClients);
		*this = _GetEmptyClientObject();

		return true;

	}

	static vector<clsBankClient> GetClientsList()
	{
		return _LoadClientsDataFromFile();
	}

	static double GetTotalBalance()
	{
		vector<clsBankClient> vClients = GetClientsList();

		double TotalBalance = 0;
		for (clsBankClient C : vClients)
		{
			TotalBalance += C.Balance;
		}

		return TotalBalance;
	}

	bool Deposit(double Amount)
	{
		if (Amount < 0)
		{
			return false;
		}
		else
		{
			_Balance += Amount;
			Save();
			return true;
		}
	}

	bool Withdraw(double Amount)
	{
		if (Amount > _Balance)
		{
			return false;
		}
		else
		{
			_Balance -= Amount;
			Save();
			return true;
		}
	}

	bool Transfer(double Amount, clsBankClient& DestinationClient, string UserName)
	{
		if (Amount > _Balance)
		{
			return false;
		}
		Withdraw(Amount);
		DestinationClient.Deposit(Amount);
		_RegisterTransferLog(Amount, DestinationClient, UserName);
		return true;
	}

	static vector<stTransferLogRecord> GetTransferLogList()
	{
		vector<stTransferLogRecord> vTransferLog;

		fstream TransferLogFile;
		TransferLogFile.open("TransferLog.txt", ios::in);


		if (TransferLogFile.is_open())
		{
			string Line = "";
			while (getline(TransferLogFile, Line))
			{
				vTransferLog.push_back(_ConvertLineToStTransferLogRecord(Line));
			}

			TransferLogFile.close();
		}

		return vTransferLog;
	}
	

};