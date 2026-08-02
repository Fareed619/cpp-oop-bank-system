#pragma once
#include "clsPerson.h";
#include "clsString.h";
#include "clsUtil.h";

#include <vector>
#include <fstream>

using namespace std;

class clsUser : public clsPerson {

private:
	enum enMode { EmptyMode = 0, UpdateMode = 1, AddNewMode = 2};


	enMode _Mode;
	string _Username;
	string _Password;
	int _Permissions;

	bool _MarkedForDelete = false;

	static clsUser _ConvertLineToUserObject(string Line, string Seprator = "#//#") {

		vector <string> vUsers = clsString::Split(Line, Seprator);

		string DecryptedPassword = clsUtil::DecryptText(vUsers[5], 10);


		return clsUser(enMode::UpdateMode, vUsers[0], vUsers[1], vUsers[2], vUsers[3], vUsers[4], DecryptedPassword, stoi(vUsers[6]));
	}

	static string _ConvertUserObjectToLine(clsUser ClientObj, string Seperator = "#//#") {
		string Line = "";

		string EncryptedPassword = clsUtil::EncryptText(ClientObj.Password, 10);

		Line += ClientObj.FirstName + Seperator;
		Line += ClientObj.LastName + Seperator;
		Line += ClientObj.Email + Seperator;
		Line += ClientObj.PhoneNumber + Seperator;
		Line += ClientObj.Username + Seperator;
		Line += EncryptedPassword + Seperator;
		Line += to_string(ClientObj.Permissions);

		return Line;
	}

	static vector <clsUser> _LoadUserDataFromFile(string FileName) {

		vector <clsUser> vUsers;

		fstream File;

		File.open(FileName, ios::in);

		if (File.is_open()) {
			string Line = "";

			while (getline(File, Line)) {
				clsUser User = _ConvertLineToUserObject(Line);

				vUsers.push_back(User);

			}

			File.close();
		}

		return vUsers;
	}

	static void _SaveUserDataToFile(vector <clsUser> vUsers, string FileName) {

		fstream File;

		File.open(FileName, ios::out);

		if (File.is_open()) {

			for (clsUser User : vUsers) {
				if (!User.MarkedForDelete) {
					File << _ConvertUserObjectToLine(User) << endl;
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

	static clsUser _GetEmptyUserObject() {

		return clsUser(enMode::EmptyMode, "", "", "", "", "", "", 0);
	}


	void _Update() {

		// 1 - Get Data From The File
		vector <clsUser> _vUsers = _LoadUserDataFromFile("Users.txt");

		// 2 - Edit / Update Data
		for (clsUser& User : _vUsers) {
			if (User.Username == Username) {
				User = *this;
				break;
			}
		}

		// 3 - Save Data to the File.
		_SaveUserDataToFile(_vUsers, "Users.txt");


	}

	void _AddNew() {

		_AddClientObjectLineToFile("Users.txt", _ConvertUserObjectToLine(*this));
	}

	string _PrapareLoginDataLine(string Seperator = "#//#") {
		string Line = "";

		string EncryptedPassword = clsUtil::EncryptText(Password, 10);

		Line += clsDate::GetCurrentDateAndTime() + Seperator;
		Line += Username + Seperator;
		Line += EncryptedPassword + Seperator;
		Line += to_string(Permissions);

		return Line;
	}

	struct stRegisterLogin;

	static stRegisterLogin _ConvertLineToLoginData(string Line, string Seperator = "#//#") {
		stRegisterLogin LoginData;

		vector <string> vData = clsString::Split(Line, Seperator);

		string DecryptedPassword = clsUtil::DecryptText(vData[2], 10);

		LoginData.DateAndTime = vData[0];
		LoginData.Username = vData[1];
		LoginData.Password = DecryptedPassword;
		LoginData.Permissions = stoi(vData[3]);

		return LoginData;

	}

	static vector <stRegisterLogin> _LoadRegisterLoginDataFromFile() {
		vector<stRegisterLogin> vRegisterLogin;

		fstream File;

		File.open("LoginRegister.txt", ios::in);

		if (File.is_open()) {
			string Line = "";

			while (getline(File, Line)) {
				vRegisterLogin.push_back(_ConvertLineToLoginData(Line));
			}

			File.close();

		}

		return vRegisterLogin;

	}


public:
	clsUser(enMode Mode, string FirstName, string LastName,  string Email, string PhoneNumber, string Username, string Password, int Permissions)
		:clsPerson(FirstName, LastName, PhoneNumber, Email ) {

		_Mode = Mode;
		_Username = Username;
		_Password = Password;
		_Permissions = Permissions;
	}


	void SetUsername(string Username) {
		_Username = Username;
	}
	string GetUsername() {
		return _Username;
	}

	__declspec(property(get = GetUsername, put = SetUsername)) string Username;

	void SetPassword(string Password) {
		_Password = Password;
	}
	string GetPassword() {
		return _Password;
	}

	__declspec(property(get = GetPassword, put = SetPassword)) string Password;

	void SetPermissions(int Permissions) {
		_Permissions = Permissions;
	}
	int GetPermissions() {
		return _Permissions;
	}

	__declspec(property(get = GetPermissions, put = SetPermissions)) int Permissions;

	void SetMarkedForDelete(bool MarkedForDelete) {
		_MarkedForDelete = MarkedForDelete;
	}
	bool GetMarkedForDelete() {
		return _MarkedForDelete;
	}

	__declspec(property(get = GetMarkedForDelete, put = SetMarkedForDelete)) bool MarkedForDelete;


	enum enPermissions {
		pAll = -1, pShowAllClients = 1, pAddNewClient = 2, pDeleteClient = 4, pUpdateClient = 8, pFindClient = 16,
		pTransactions = 32, pManageUsers = 64, pCurrencyExchange = 128, pRegisterLogin = 256
	};

	bool CheckPermissions(enPermissions Permission) {

		if (Permission == enPermissions::pAll) {
			return true;
		}

		if ((this->Permissions & Permission) == Permission) {
			return true;
		}
		else {
			return false;
		}

	}

	bool IsEmpty() {
		return (_Mode == enMode::EmptyMode);
	}


	static clsUser Find(string Username) {

		fstream File;
		File.open("Users.txt", ios::in);

		if (File.is_open()) {
			string Line = "";

			while (getline(File, Line)) {
				clsUser User = _ConvertLineToUserObject(Line);

				if (User.Username == Username) {
					File.close();
					return User;
				}
			}
			File.close();
		}

		return _GetEmptyUserObject();
	}

	static clsUser Find(string Username, string Password) {
		fstream File;
		File.open("Users.txt", ios::in);

		if (File.is_open()) {
			string Line = "";

			while (getline(File, Line)) {
				clsUser User = _ConvertLineToUserObject(Line);

				if (User.Username == Username && User.Password == Password) {
					File.close();
					return User;
				}
			}
			File.close();
		}

		return _GetEmptyUserObject();
	}

	static bool DoesUserExist(string Username) {
		clsUser User = Find(Username);
		return !User.IsEmpty();
	}


	enum enSaveResults { svFailEmptyObject = 0, svSucceeded = 1, svFaildAccountNumberExists = 2 };

	enSaveResults Save() {
		switch (_Mode) {

		case enMode::EmptyMode:
			return enSaveResults::svFailEmptyObject;

		case enMode::UpdateMode:

			_Update();
			return enSaveResults::svSucceeded;

		case enMode::AddNewMode:

			if (DoesUserExist(Username)) {
				return enSaveResults::svFaildAccountNumberExists;
			}
			else {
				_AddNew();

				_Mode = enMode::UpdateMode;
				return enSaveResults::svSucceeded;
			}

		}

	}

	static clsUser GetAddNewUserObject(string Username) {

		clsUser User(enMode::AddNewMode, "", "", "", "", Username, "", 0);

		return User;
	}

	bool Delete() {

		vector <clsUser> vUsers = _LoadUserDataFromFile("Users.txt");

		for (clsUser& U : vUsers) {
			if (U.Username == Username) {
				U._MarkedForDelete = true;
				break;
			}
		}

		_SaveUserDataToFile(vUsers, "Users.txt");

		*this = _GetEmptyUserObject();

		return true;
	}

	static vector <clsUser>  GetUsersList() {

		return _LoadUserDataFromFile("Users.txt");
	}

	static struct stRegisterLogin {
		string DateAndTime;
		string Username;
		string Password;
		int Permissions;
	};

	void RegisterLogin() {

		string LoginData = _PrapareLoginDataLine();

		fstream File;

		File.open("LoginRegister.txt", ios::out | ios::app);

		if (File.is_open()) {
			File << LoginData << endl;

			File.close();
		}

	}

	static vector <stRegisterLogin> GetRegisterLoginList() {
		
		return _LoadRegisterLoginDataFromFile();
	}


};

