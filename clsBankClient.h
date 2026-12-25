#pragma once
#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include "clsString.h"
#include "clsPerson.h"
#include "clsInputValidate.h"

using namespace std;

class clsBankClient : public clsPerson
{
private:
	enum enMode { EmptyMode = 0, UpdateMode = 1, AddNewMode = 2 };
	enMode _Mode;

	string _AccountNumber, _PinCode;
	float _AccountBalance;
	bool MarkedForDeleted = false;

	static clsBankClient _ConvertLinetoClientObject(string Line, string Seperator = "#//#") {

		vector <string> vClientData;
		vClientData = clsString::Split(Line, Seperator);

		return clsBankClient(enMode::UpdateMode, vClientData[0], vClientData[1], vClientData[2],
			vClientData[3], vClientData[4], vClientData[5], stof(vClientData[6]));

	}

	static string _ConverClientObjectToLine(clsBankClient Client, string Seperator = "#//#")
	{

		string stClientRecord = "";
		stClientRecord += Client.FirstName + Seperator;
		stClientRecord += Client.LastName + Seperator;
		stClientRecord += Client.Email + Seperator;
		stClientRecord += Client.Phone + Seperator;
		stClientRecord += Client.AccountNumber + Seperator;
		stClientRecord += Client.PinCode + Seperator;
		stClientRecord += to_string(Client.AccountBalance);

		return stClientRecord;

	}

	static  vector <clsBankClient> _LoadClientsDataFromFile()
	{

		vector <clsBankClient> vClients;

		fstream MyFile;
		MyFile.open("Clients.txt", ios::in);//read Mode

		if (MyFile.is_open())
		{

			string Line;


			while (getline(MyFile, Line))
			{

				clsBankClient Client = _ConvertLinetoClientObject(Line);

				vClients.push_back(Client);
			}

			MyFile.close();

		}

		return vClients;

	}

	static void _SaveCleintsDataToFile(vector <clsBankClient> vClients)
	{

		fstream MyFile;
		MyFile.open("Clients.txt", ios::out);//overwrite

		string DataLine;

		if (MyFile.is_open())
		{

			for (clsBankClient C : vClients)
			{
				DataLine = _ConverClientObjectToLine(C);
				MyFile << DataLine << endl;

			}

			MyFile.close();

		}

	}

	void _Update()
	{
		vector <clsBankClient> _vClients;
		_vClients = _LoadClientsDataFromFile();

		for (clsBankClient& C : _vClients)
		{
			if (C.AccountNumber == AccountNumber)
			{
				C = *this;
				break;
			}

		}

		_SaveCleintsDataToFile(_vClients);

	}

	static void _AddDataLineToFile(string  stDataLine)
	{
		fstream MyFile;
		MyFile.open("Clients.txt", ios::out | ios::app);

		if (MyFile.is_open())
		{

			MyFile << stDataLine << endl;

			MyFile.close();
		}

	}

	static clsBankClient _EmptyClientObject() {
		return clsBankClient(enMode::EmptyMode, "", "", "", "", "", "", 0);
	}

	void _AddNew()
	{
		_AddDataLineToFile(_ConverClientObjectToLine(*this));
	}

	string _PrepareTransferLogRecord(float Amount, clsBankClient ClientTo, string UserName, string Seperator = "#//#")
	{
		string TransferLogRecord = "";
		TransferLogRecord += clsDate::GetSystemDateTimeStringShort() + Seperator;
		TransferLogRecord += AccountNumber + Seperator;
		TransferLogRecord += ClientTo.AccountNumber + Seperator;
		TransferLogRecord += to_string(Amount) + Seperator;
		TransferLogRecord += to_string(AccountBalance) + Seperator;
		TransferLogRecord += to_string(ClientTo.AccountBalance) + Seperator;
		TransferLogRecord += UserName;
		return TransferLogRecord;
	}

	void _RigTransferLog(float Amount, clsBankClient ClientTo, string username) {

		string LogRec = _PrepareTransferLogRecord(Amount, ClientTo, username);

		fstream MyFile;
		MyFile.open("TransfersRecord.txt", ios::out | ios::app);

		if (MyFile.is_open())
		{
			MyFile << LogRec << endl;
			MyFile.close();
		}
	}
	



public:

	struct stTrnsferLogRecord
	{
		string DateTime;
		string SourceAccountNumber;
		string DestinationAccountNumber;
		float Amount;
		float srcBalanceAfter;
		float destBalanceAfter;
		string UserName;

	};

	static stTrnsferLogRecord _ConvertTransferLogLineToRecord(string Line, string Seperator = "#//#")
	{
		stTrnsferLogRecord TrnsferLogRecord;

		vector <string> vTrnsferLogRecordLine = clsString::Split(Line, Seperator);
		TrnsferLogRecord.DateTime = vTrnsferLogRecordLine[0];
		TrnsferLogRecord.SourceAccountNumber = vTrnsferLogRecordLine[1];
		TrnsferLogRecord.DestinationAccountNumber = vTrnsferLogRecordLine[2];
		TrnsferLogRecord.Amount = stod(vTrnsferLogRecordLine[3]);
		TrnsferLogRecord.srcBalanceAfter = stod(vTrnsferLogRecordLine[4]);
		TrnsferLogRecord.destBalanceAfter = stod(vTrnsferLogRecordLine[5]);
		TrnsferLogRecord.UserName = vTrnsferLogRecordLine[6];

		return TrnsferLogRecord;

	}

	clsBankClient(enMode Mode, string FirstName, string LastName, string Email, string Phone, string AccountNumber, string PinCode, float AccountBalance) :
		clsPerson(FirstName, LastName, Email, Phone) {

		_Mode = Mode;
		_AccountNumber = AccountNumber;
		_PinCode = PinCode;
		_AccountBalance = AccountBalance;

	}

	bool IsEmpty() {
		return (_Mode == enMode::EmptyMode);
	}

	void SetAccountNumber(string AccountNumber) {
		_AccountNumber = AccountNumber;
	}

	string GetAccountNumber() {
		return _AccountNumber;
	}
	__declspec(property(get = GetAccountNumber, put = SetAccountNumber)) string AccountNumber;


	void SetPinCode(string PinCode) {
		_PinCode = PinCode;
	}

	string GetPinCode() {
		return _PinCode;
	}
	__declspec(property(get = GetPinCode, put = SetPinCode)) string PinCode;


	void SetAccountBalance(float AccountBalance) {
		_AccountBalance = AccountBalance;
	}

	float GetAccountBalance() {
		return _AccountBalance;
	}
	__declspec(property(get = GetAccountBalance, put = SetAccountBalance)) float AccountBalance;


	static clsBankClient GetAddNewClientObject(string AccountNumber)
	{
		return clsBankClient(
			enMode::AddNewMode,
			"",
			"",
			"",
			"",
			AccountNumber,
			"",
			0
		);
	}

	static clsBankClient Find(string AccountNumber) {
		fstream Myfile;
		Myfile.open("Clients.txt", ios::in); {
			if (Myfile.is_open()) {
				string line;
				while (getline(Myfile, line)) {
					clsBankClient Client = _ConvertLinetoClientObject(line);

					if (AccountNumber == Client.AccountNumber) {
						Myfile.close();
						return Client;
					}
				}
				Myfile.close();
			}
			return _EmptyClientObject();
		}
	}

	static clsBankClient Find(string AccountNumber, string PinCode) {
		fstream Myfile;
		Myfile.open("Clients.txt", ios::in); {
			if (Myfile.is_open()) {
				string line;
				while (getline(Myfile, line)) {
					clsBankClient Client = _ConvertLinetoClientObject(line);

					if (AccountNumber == Client.AccountNumber && PinCode == Client.PinCode) {
						Myfile.close();
						return Client;
					}
				}
				Myfile.close();
			}
			return _EmptyClientObject();
		}
	}

	static bool IsClientExist(string AccountNumber) {
		clsBankClient Client = clsBankClient::Find(AccountNumber);
		return (!Client.IsEmpty());
	}


	enum enSaveResults
	{
		svFaildEmptyObject = 0, svSucceeded = 1, svFaildAccountNumberExists = 2
	};

	enSaveResults Save()
	{
		switch (_Mode)
		{
		case enMode::EmptyMode:
			return enSaveResults::svFaildEmptyObject;

		case enMode::UpdateMode:
			_Update();
			return enSaveResults::svSucceeded;

		case enMode::AddNewMode:
			if (clsBankClient::IsClientExist(_AccountNumber))
				return enSaveResults::svFaildEmptyObject;

			else
			{
				_AddNew();

				_Mode = enMode::UpdateMode;

				return enSaveResults::svSucceeded;
			}
		}

		return enSaveResults::svFaildEmptyObject;
			
		}
	
	void SaveClinetDataToFile(vector <clsBankClient> vClients) {

		fstream Myfile;
		Myfile.open("Clients.txt", ios::out);

		string DataLine;
		if (Myfile.is_open()) {

			for (clsBankClient C : vClients) {
				if (C.MarkedForDeleted == false) {
					DataLine = _ConverClientObjectToLine(C);
					Myfile << DataLine << endl;
				}
			}
			
		}
	}

	bool Delete() {
		
		vector <clsBankClient> vClients;
		vClients = _LoadClientsDataFromFile();

		for (clsBankClient &C : vClients)
		{
			if (C.AccountNumber == AccountNumber) {
				C.MarkedForDeleted = true;
				break;
			}
			
		}
		SaveClinetDataToFile(vClients);
		*this = _EmptyClientObject();
		return true;
	}

	static vector <clsBankClient> Load() {
		return _LoadClientsDataFromFile();
	}

	void Deposit(double Amount) {
		_AccountBalance += Amount;
		Save();
	}

	bool Withdraw(double Amount) {
		if (Amount > _AccountBalance) {
			return false;
		}
		else {
			_AccountBalance -= Amount;
			Save();
		}
		
	}

	static double GetTotalBalances() {

		vector <clsBankClient> vClients = clsBankClient::Load();

		int total = 0;

		for (clsBankClient &C : vClients)
		{

			total += C.AccountBalance;

		}
		return total;
	}

	bool Transfer(float Amount, clsBankClient& ClientTo, string UserName) {
		if (Amount > AccountBalance) {

			return false;

		}
			
		Withdraw(Amount);
		ClientTo.Deposit(Amount);
		_RigTransferLog(Amount, ClientTo, UserName);

		return true;
	}

	static  vector <stTrnsferLogRecord> GetTransfersLogList()
	{
		vector <stTrnsferLogRecord> vTransferLogRecord;

		fstream MyFile;
		MyFile.open("TransfersRecord.txt", ios::in);//read Mode

		if (MyFile.is_open())
		{

			string Line;

			stTrnsferLogRecord TransferRecord;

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



