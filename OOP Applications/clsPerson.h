#pragma once

#include <string>

using namespace std;

class clsPerson
{

private:
	string _FirstName;
	string _LastName;
	string _PhoneNumber;
	string _Email;

public:
	clsPerson(string FirstName, string LastName, string PhoneNumber, string Email) {
		_FirstName = FirstName;
		_LastName = LastName;
		_PhoneNumber = PhoneNumber;
		_Email = Email;
	}

	void SetFirstName(string FirstName) {
		_FirstName = FirstName;
	}
	string GetFirstName() {
		return _FirstName;
	}

	__declspec(property(get = GetFirstName, put = SetFirstName)) string FirstName;

	void SetLastName(string LastName) {
		_LastName = LastName;
	}
	string GetLastName() {
		return _LastName;
	}

	__declspec(property(get = GetLastName, put = SetLastName)) string LastName;

	void SetPhoneNumber(string PhoneNumber) {
		_PhoneNumber = PhoneNumber;
	}
	string GetPhoneNumber() {
		return _PhoneNumber;
	}

	__declspec(property(get = GetPhoneNumber, put = SetPhoneNumber)) string PhoneNumber;

	void SetEmail(string Email) {
		_Email = Email;
	}
	string GetEmail() {
		return _Email;
	}

	__declspec(property(get = GetEmail, put = SetEmail)) string Email;

	string FullName() {
		return _FirstName + " " + _LastName;
	}
};

