#pragma once
#include <vector>
#include <fstream>
#include <string>
#include "clsPerson.h";
#include "clsString.h";
#include "clsDate.h";
#include "Global.h";

using namespace std;

class clsBankClient :public clsPerson {

private:
	enum enMode { EmptyMode = 0, UpdateMode = 1, AddNewMode = 2, DeleteMode = 3};
	enMode _Mode;

	string _AccountNumber;
	string _PinCode;
	double _AccountBalance = 0;
	bool _MarkedForDeleted = false;

	static clsBankClient _ConvertLineToClientObject(string Line, string Seprator = "#//#") {

		vector <string> vClient = clsString::Split(Line, Seprator);

		return clsBankClient(enMode::UpdateMode, vClient[0], vClient[1], vClient[2], vClient[3], vClient[4], vClient[5], stod(vClient[6]));
	}

	static string _ConvertClientObjectToLine(clsBankClient ClientObj, string Seperator = "#//#") {
		string Line = "";

		Line += ClientObj.FirstName + Seperator;
		Line += ClientObj.LastName + Seperator;
		Line += ClientObj.Email + Seperator;
		Line += ClientObj.PhoneNumber + Seperator;
		Line += ClientObj.AccountNumber() + Seperator;
		Line += ClientObj.PinCode + Seperator;
		Line += to_string(ClientObj.AccountBalance);

		return Line;
	}

	static vector <clsBankClient> _LoadClientDataFromFile(string FileName) {

		vector <clsBankClient> vClients;

		fstream File;

		File.open("Clients.txt", ios::in);

		if (File.is_open()) {
			string Line = "";

			while (getline(File, Line)) {
				clsBankClient Client = _ConvertLineToClientObject(Line);
				
				vClients.push_back(Client);
			
			}

			File.close();
		}

		return vClients;
	}

	static void _SaveClientDataToFile(vector <clsBankClient> vClients, string FileName) {

		fstream File;

		File.open("Clients.txt", ios::out);

		if (File.is_open()) {

			for (clsBankClient Client : vClients) {
				if (!Client.MarkedForDeleted) {
					File << _ConvertClientObjectToLine(Client) << endl;
				}
			}

			File.close();
		}
	}

	static void _AddClientObjectLineToFile(string FileName, string Line) {

		fstream File;

		File.open(FileName, ios::app);

		if (File.is_open()) {

			File << Line << endl;

			File.close();
		}

	}

	static clsBankClient _GetEmptyClientObject() {

		return clsBankClient(enMode::EmptyMode, "", "", "", "", "", "", 0);
	}

	void _Update() {

		// 1 - Get Data From The File
		vector <clsBankClient> _vClients = _LoadClientDataFromFile("Clients.txt");

		// 2 - Edit / Update Data
		for (clsBankClient& Client : _vClients) {
			if (Client.AccountNumber() == AccountNumber()) {
				Client = *this;
				break;
			}
		}

		// 3 - Save Data to the File.
		_SaveClientDataToFile(_vClients, "Clients.txt");
		

	}

	void _AddNew() {

		_AddClientObjectLineToFile("Clients.txt", _ConvertClientObjectToLine(*this));
	}

	struct stTransferLogData;

	static string _ConvertTrasferRecordToLine(stTransferLogData Record, string Seperator = "#//#") {
		string Line = "";

		Line += Record.DateAndTime + Seperator;
		Line += Record.SenderAccountNumber + Seperator;
		Line += Record.RecipientAccountNumber + Seperator;
		Line += to_string(Record.TransferredBalance) + Seperator;
		Line += to_string(Record.SenderNewBalance) + Seperator;
		Line += to_string(Record.RecipientNewBalance) + Seperator;
		Line += Record.Username;

		return Line;


	}

	static stTransferLogData _ConvertLineToTransferRecord(string Line, string Seperator = "#//#") {

		stTransferLogData LogData;

		vector <string> vData = clsString::Split(Line, Seperator);

		LogData.DateAndTime = vData[0];
		LogData.SenderAccountNumber = vData[1];
		LogData.RecipientAccountNumber = vData[2];
		LogData.TransferredBalance = stod(vData[3]);
		LogData.SenderNewBalance = stod(vData[4]);
		LogData.RecipientNewBalance = stod(vData[5]);
		LogData.Username = vData[6];

		return LogData;

	}

	void _AddNewTransferLogRecordToFile(stTransferLogData LogRecord) {

		fstream MyFile;

		MyFile.open("TransferLog.txt", ios::out | ios::app);

		if (MyFile.is_open()) {

			MyFile << _ConvertTrasferRecordToLine(LogRecord) << endl;

			MyFile.close();
		}

	}

	static vector <stTransferLogData> _LoadTransferLogRecordsFromFile() {

		vector <stTransferLogData> vTransferLogRecords;

		fstream MyFile;

		MyFile.open("TransferLog.txt", ios::in);

		if (MyFile.is_open()) {
			string Line = "";

			while (getline(MyFile, Line)) {

				vTransferLogRecords.push_back(_ConvertLineToTransferRecord(Line));
			}

			MyFile.close();
		}

		return vTransferLogRecords;
	} 

	stTransferLogData _PraperTransferLogRecord(clsBankClient RecipientClient, double TransferredBalance) {
		stTransferLogData TransferLog;

		TransferLog.DateAndTime = clsDate::GetCurrentDateAndTime();
		TransferLog.SenderAccountNumber = AccountNumber();
		TransferLog.RecipientAccountNumber = RecipientClient.AccountNumber();
		TransferLog.TransferredBalance = TransferredBalance;
		TransferLog.SenderNewBalance = AccountBalance;
		TransferLog.RecipientNewBalance = RecipientClient.AccountBalance;
		TransferLog.Username = CurrentUser.Username;

		return TransferLog;

	}


public:
	
	clsBankClient(enMode Mode, string FirstName, string LastName, string Email, string PhoneNumber, string AccountNumber, string PinCode, double AccountBalance)
		: clsPerson(FirstName, LastName, PhoneNumber, Email) {

		_Mode = Mode;
		_AccountNumber = AccountNumber;
		_PinCode = PinCode;
		_AccountBalance = AccountBalance;
	}

	bool IsEmpty() {
		return (_Mode == enMode::EmptyMode);
	}

	struct stTransferLogData {
		string DateAndTime;
		string SenderAccountNumber;
		string RecipientAccountNumber;
		double TransferredBalance = 0;
		double SenderNewBalance = 0;
		double RecipientNewBalance = 0;
		string Username;
	};


	// Read Only
	string AccountNumber() {
		return _AccountNumber;
	}

	void SetPinCode(string PinCode) {
		_PinCode = PinCode;
	}
	string GetPinCode() {
		return _PinCode;
	}

	__declspec(property(get = GetPinCode, put = SetPinCode)) string PinCode;

	void SetAccountBalance(double AccountBalance) {
		_AccountBalance = AccountBalance;
	}
	double GetAccountBalance() {
		return _AccountBalance;
	}
	__declspec(property(get = GetAccountBalance, put = SetAccountBalance)) double AccountBalance;

	void SetMarkedForDeleted(bool MarkedForDeleted) {
		_MarkedForDeleted = MarkedForDeleted;
	}
	bool GetMarkedForDeleted() {
		return _MarkedForDeleted;
	}

	__declspec(property(get = GetMarkedForDeleted, put = SetMarkedForDeleted)) bool MarkedForDeleted;


	static clsBankClient Find(string AccountNumber) {
		
		fstream File;
		File.open("Clients.txt", ios::in);

		if (File.is_open()) {
			string Line = "";

			while (getline(File, Line)) {
				clsBankClient Client = _ConvertLineToClientObject(Line);

				if (Client.AccountNumber() == AccountNumber) {
					File.close();
					return Client;
				}
			}
			File.close();
		}

		return _GetEmptyClientObject();
	}

	static clsBankClient Find(string AccountNumber, string PinCode) {
		fstream File;
		File.open("Clients.txt", ios::in);

		if (File.is_open()) {
			string Line = "";

			while (getline(File, Line)) {
				clsBankClient Client = _ConvertLineToClientObject(Line);

				if (Client.AccountNumber() == AccountNumber && Client.PinCode == PinCode) {
					File.close();
					return Client;
				}
			}
			File.close();
		}

		return _GetEmptyClientObject();
	}

	static bool DoesClientExist(string AccountNumber) {
		clsBankClient Client = Find(AccountNumber);
		return !Client.IsEmpty();
	}

	enum enSaveResults {svFailEmptyObject = 0, svSucceeded = 1, svFaildAccountNumberExists = 2};

	enSaveResults Save() {
		switch (_Mode) {

		case enMode::EmptyMode:
			return enSaveResults::svFailEmptyObject;

		case enMode::UpdateMode:

			_Update();
			return enSaveResults::svSucceeded;

		case enMode::AddNewMode:

			if (DoesClientExist(AccountNumber())) {
				return enSaveResults::svFaildAccountNumberExists;
			}
			else {
				_AddNew();

				_Mode = enMode::UpdateMode;
				return enSaveResults::svSucceeded;
			}

		}

	}

	void Deposite(double Amount) {
		_AccountBalance += Amount;
		Save();
	}

	void Withdraw(double Amount) {
		_AccountBalance -= Amount;
		Save();
	}

	bool Transfer(double Amount, clsBankClient& RecipientClient) {

		if (Amount > AccountBalance) {
			return false;
		}
		else {
			Withdraw(Amount);
			RecipientClient.Deposite(Amount);

			_AddNewTransferLogRecordToFile(_PraperTransferLogRecord(RecipientClient, Amount));
			return true;
		}

	}

	static clsBankClient GetAddNewClientObject(string AccountNumber) {

		clsBankClient Client(enMode::AddNewMode, "", "", "", "", AccountNumber, "", 0);

		return Client;
	}

	bool Delete() {

		vector <clsBankClient> vClients = _LoadClientDataFromFile("Clients.txt");

		for (clsBankClient& C : vClients) {
			if (C.AccountNumber() == AccountNumber()) {
				C._MarkedForDeleted = true;
				break;
			}
		}

		_SaveClientDataToFile(vClients, "Clients.txt");

		*this = _GetEmptyClientObject();

		return true;
	}

	static vector <clsBankClient>  GetClientsList() {

		return _LoadClientDataFromFile("Clients.txt");
	}

	static double GetTotalBalances() {

		vector <clsBankClient> vClients = _LoadClientDataFromFile("Clients.txt");

		double TotalBalances = 0;

		for (clsBankClient C : vClients) {

			TotalBalances += C.AccountBalance;
		}

		return  TotalBalances;

	}

	static vector <stTransferLogData> GetAllTransferLogRecords() {
		return _LoadTransferLogRecordsFromFile();
	}
};


