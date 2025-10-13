#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include "../../logic/mainClasses/clsPerson.h"
#include "../../logic/utilsLib/clsString.h"

using namespace std;

 struct stTransferLogRecord
    {
        string DateTime;
        string SourceAccountNumber;
        string DestinationAccountNumber;
        float Amount;
        float srcBalanceAfter;
        float destBalanceAfter;
        string UserName;

    };

class clsBankClient : public clsPerson
{
	enum enMode
	{
		EmptyMode = 0,
		UpdateMode = 1,
		AddNewMode=2
	};
	enMode _Mode;

	string _AccountNumber;
	string _PinCode;
	float _AccountBalance;
	bool _MarkedForDelete = false;

	static clsBankClient _ConvertLineToClientObject(string Line, string Seperator = "#//#")
	{
		vector<string> vClientData = clsString::Split(Line, Seperator);

		return clsBankClient(enMode::UpdateMode, vClientData[0], vClientData[1], vClientData[2],
							 vClientData[3], vClientData[4], vClientData[5], stod(vClientData[6]));
	}

	static clsBankClient _GetEmptyClientObject()
	{
		return clsBankClient(enMode::EmptyMode, "", "", "", "", "", "", 0);
	}

		static string _GetClientsFilePath()
		{
			vector<string> candidates = {
				"src/include/data/Clients.txt",
				"include/data/Clients.txt",
				"data/Clients.txt",
				"Clients.txt",
				"./src/include/data/Clients.txt",
				"./include/data/Clients.txt"
			};

			for (const string &p : candidates)
			{
				fstream f(p);
				if (f.is_open())
				{
					f.close();
					return p;
				}
			}

			return string("src/include/data/Clients.txt");
		}

static string GetRegisterTransferLogFilePath()
{
    vector<filesystem::path> possiblePaths = {
        filesystem::current_path() / "include" / "data" / "TransferLog.txt",
        filesystem::current_path() / "src" / "include" / "data" / "TransferLog.txt",
        "TransferLog.txt",
        "src/TransferLog.txt",
        "../src/include/data/TransferLog.txt",
        "../../src/include/data/TransferLog.txt"};

    for (const auto &path : possiblePaths)
    {
        if (filesystem::exists(path))
        {
            return path.string();
        }
    }

    return (filesystem::current_path() / "include" / "data" / "TransferLog.txt").string();
}

static stTransferLogRecord _ConvertTransferLogLineToRecord(string Line, string Seperator = "#//#")
    {
        stTransferLogRecord TransferLogRecord;

        vector <string> vTrnsferLogRecordLine = clsString::Split(Line, Seperator);
        TransferLogRecord.DateTime = vTrnsferLogRecordLine[0];
        TransferLogRecord.SourceAccountNumber = vTrnsferLogRecordLine[1];
        TransferLogRecord.DestinationAccountNumber = vTrnsferLogRecordLine[2];
        TransferLogRecord.Amount = stod(vTrnsferLogRecordLine[3]);
        TransferLogRecord.srcBalanceAfter = stod(vTrnsferLogRecordLine[4]);
        TransferLogRecord.destBalanceAfter = stod(vTrnsferLogRecordLine[5]);
        TransferLogRecord.UserName = vTrnsferLogRecordLine[6];

        return TransferLogRecord;

    }

	static string _ConvertClientObjectToLine(clsBankClient &Client, string Seperator = "#//#")
	{
		string stClientRecord = "";

		stClientRecord += Client.GetFirstName() + Seperator;
		stClientRecord += Client.GetLastName() + Seperator;
		stClientRecord += Client.GetEmail() + Seperator;
		stClientRecord += Client.GetPhone() + Seperator;
		stClientRecord += Client.GetAccountNumber() + Seperator;
		stClientRecord += Client.GetPinCode() + Seperator;
		stClientRecord += to_string(Client.GetAccountBalance());

		return stClientRecord;
	}
string _PrepareTransferLogRecord(float Amount,clsBankClient DestinationClient,
                                     string UserName, string Seperator = "#//#")
    {
        string TransferLogRecord = "";
        TransferLogRecord += clsDate::GetSystemDateTimeString() + Seperator;
        TransferLogRecord += GetAccountNumber() + Seperator;
        TransferLogRecord += DestinationClient.GetAccountNumber() + Seperator;
        TransferLogRecord += to_string(Amount) + Seperator;
        TransferLogRecord += to_string(GetAccountBalance()) + Seperator;
        TransferLogRecord += to_string(DestinationClient.GetAccountBalance()) + Seperator;
        TransferLogRecord += UserName;
        return TransferLogRecord;
    }
	
	void _RegisterTransferLog(float Amount, clsBankClient DestinationClient, string UserName)
    {
		string filePath=GetRegisterTransferLogFilePath();


        string stDataLine = _PrepareTransferLogRecord( Amount,  DestinationClient,  UserName);

        fstream MyFile;
        MyFile.open(filePath, ios::out | ios::app);

        if (MyFile.is_open())
        {

            MyFile << stDataLine << endl;

            MyFile.close();
        }

    }

	static vector<clsBankClient> _LoadClientsDataFromFile()
	{
		vector<clsBankClient> vClients;

		string filePath = _GetClientsFilePath();
		fstream MyFile;
		MyFile.open(filePath, ios::in);

		if (!MyFile.is_open())
		{
			cerr << "\nWarning: Cannot open clients file for reading: " << filePath << "\n";
			return vClients;
		}

		string Line;
		while (getline(MyFile, Line))
		{
			if (Line.size() == 0)
				continue;
			try
			{
				clsBankClient Client = _ConvertLineToClientObject(Line);
				vClients.push_back(Client);
			}
			catch (...) {
				continue;
			}
		}
		MyFile.close();
		return vClients;
	}

	static bool _SaveClientDataInFile(vector<clsBankClient> vClients)
	{
		string filePath = _GetClientsFilePath();
		fstream MyFile;
		MyFile.open(filePath, ios::out);

		if (!MyFile.is_open())
		{
			cerr << "\nError: Cannot open clients file for writing: " << filePath << "\n";
			return false;
		}

		try
		{
			string Line = "";
			for (const clsBankClient &Client : vClients)
			{
				if (!Client._MarkedForDelete)
				{
					Line = _ConvertClientObjectToLine(const_cast<clsBankClient&>(Client));
					MyFile << Line << endl;
					if (MyFile.fail())
					{
						throw runtime_error("write failed");
					}
				}
			}
			MyFile.close();
			return true;
		}
		catch (const exception &e)
		{
			cerr << "\nError saving clients file: " << e.what() << "\n";
			MyFile.close();
			return false;
		}
	}
	static bool _AddDataLineToFile(string DataLine)
	{
		string filePath = _GetClientsFilePath();
		fstream MyFile;
		MyFile.open(filePath, ios::app);

		if (!MyFile.is_open())
		{
			cerr << "\nError: Cannot open clients file for appending: " << filePath << "\n";
			return false;
		}

		MyFile << DataLine << endl;
		MyFile.close();
		return true;
	}

	void _Update()
	{
		vector<clsBankClient> vClients;
		vClients = _LoadClientsDataFromFile();

		for (clsBankClient &C : vClients)
		{

			if (C.GetAccountNumber() == GetAccountNumber())
			{
				C = *this;
				break;
			}
		}
		_SaveClientDataInFile(vClients);
	}

	void _AddNew()
	{
		_AddDataLineToFile(_ConvertClientObjectToLine(*this));
	}

public:
	clsBankClient(enMode Mode, string FirstName, string LastName, string Email, string Phone, string AccountNumber, string PinCode, float AccountBalance)
		: clsPerson(FirstName, LastName, Email, Phone)
	{
		_Mode = Mode;
		_AccountNumber = AccountNumber;
		_PinCode = PinCode;
		_AccountBalance = AccountBalance;
	}

	string GetAccountNumber()
	{
		return _AccountNumber;
	}

	bool IsEmpty()
	{
		return (_Mode == enMode::EmptyMode);
	}

	void SetPinCode(string PinCode)
	{
		_PinCode = PinCode;
	}

	string GetPinCode()
	{
		return _PinCode;
	}

	void SetAccountBalance(float AccountBalance)
	{
		_AccountBalance = AccountBalance;
	}

	float GetAccountBalance()
	{
		return _AccountBalance;
	}

	void Print()
	{
		cout << "\nClient Card :";
		cout << "\n______________________________";
		cout << "\nFirst Name  : " << GetFirstName();
		cout << "\nLast Name   : " << GetLastName();
		cout << "\nFull Name   : " << GetFullName();
		cout << "\nEmail       : " << GetEmail();
		cout << "\nPhone       : " << GetPhone();
		cout << "\nAcc. Number : " << GetAccountNumber();
		cout << "\nPassword    : " << GetPinCode();
		cout << "\nBalance     : " << GetAccountBalance();
		cout << "\n______________________________\n";
	}

	static clsBankClient Find(string AccountNumber)
	{
				string filePath = _GetClientsFilePath();

		fstream MyFile;
		MyFile.open(filePath, ios::in);

		if (MyFile.is_open())
		{
			string Line;
			while (getline(MyFile, Line))
			{
				clsBankClient Client = _ConvertLineToClientObject(Line);
				if (Client.GetAccountNumber() == AccountNumber)
				{
					MyFile.close();
					return Client;
				}
			}
			MyFile.close();
		}
		return _GetEmptyClientObject();
	}

	static clsBankClient Find(string AccountNumber, string PinCode)
	{
				string filePath = _GetClientsFilePath();

		fstream MyFile;
		MyFile.open(filePath, ios::in);

		if (MyFile.is_open())
		{
			string Line;
			while (getline(MyFile, Line))
			{
				clsBankClient Client = _ConvertLineToClientObject(Line);
				if (Client.GetAccountNumber() == AccountNumber && Client.GetPinCode() == PinCode)
				{
					MyFile.close();
					return Client;
				}
			}
			MyFile.close();
		}
		return _GetEmptyClientObject();
	}

	static bool IsClientExist(string AccountNumber)
	{
		clsBankClient Client = Find(AccountNumber);

		return (!Client.IsEmpty());
	}

	enum enSaveResults
	{
		svFaildEmptyObject = 0,
		svSucceeded = 1,
		svFaildAccountNumberExist = 3
	};

	enSaveResults Save()
	{

		switch (_Mode)
		{
		case enMode::EmptyMode:
			if (IsEmpty())
			{
				return enSaveResults::svFaildEmptyObject;
			}
			break;
		case enMode::UpdateMode:
			_Update();
			return enSaveResults::svSucceeded;
			break;

		case enMode::AddNewMode:
			if (IsClientExist(_AccountNumber))
			{
				return enSaveResults::svFaildAccountNumberExist;
				break;
			}
			else
			{
				_AddNew();
				_Mode = enMode::AddNewMode;
				return enSaveResults::svSucceeded;
				break;
			}
			break;

		default:
			break;
		}
		return enSaveResults::svFaildEmptyObject;
	}

	static clsBankClient GetAddNewClientObject(string AccountNumber)
	{
		return clsBankClient(enMode::AddNewMode, "", "", "", "", AccountNumber, "", 0);
	}

	bool Delete()
	{
		vector<clsBankClient> _vClients;
		_vClients = _LoadClientsDataFromFile();

		for (clsBankClient &C : _vClients)
		{

			if (C.GetAccountNumber() == _AccountNumber)
			{
				C._MarkedForDelete = true;
				break;
			}
		}
		_SaveClientDataInFile(_vClients);

		*this = _GetEmptyClientObject();
		return true;
	}

	static vector<clsBankClient> GetClientsList()
	{
		return _LoadClientsDataFromFile();
	}

	static double GetTotalBalances()
	{
		vector<clsBankClient> vClients = _LoadClientsDataFromFile();

		double TotalBalances = 0;

		for (clsBankClient C : vClients)
		{
			TotalBalances += C._AccountBalance;
		}
		return TotalBalances;
	}
	void Deposit(double Amount)
	{
		_AccountBalance += Amount;
		Save();
	}

	bool Withdraw(double Amount)
	{
		if (Amount > _AccountBalance)
		{
			return false;
		}
		else
		{
			_AccountBalance -= Amount;	
			Save();
			return true;
		}
	}

	bool Transfer(clsBankClient &ToClient , float Amount , string UserName){
		if(Amount>_AccountBalance){
			cout<<"\nTransfer Failed : Insufficient Balance\n";
			return false;
		};
		ToClient.Deposit(Amount);
		Withdraw(Amount);

		        _RegisterTransferLog(Amount, ToClient, UserName);
		return true;

	}
	static  vector <stTransferLogRecord> GetTransfersLogList()
    {
		string filePath=GetRegisterTransferLogFilePath();
        vector <stTransferLogRecord> vTransferLogRecord;

        fstream MyFile;
        MyFile.open(filePath, ios::in);//read Mode

        if (MyFile.is_open())
        {

            string Line;

            stTransferLogRecord TransferRecord;

            while (getline(MyFile, Line))
            {

                TransferRecord = _ConvertTransferLogLineToRecord(Line);

                vTransferLogRecord.push_back(TransferRecord);

            }

            MyFile.close();

        }

        return vTransferLogRecord;

    }
};
