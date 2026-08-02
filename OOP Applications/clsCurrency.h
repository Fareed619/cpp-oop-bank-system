#pragma once
#include <string>
#include <vector>
#include <fstream>

#include "clsString.h"

using namespace std;

class clsCurrency {

private:
	enum enMode  { EmptyMode = 0, UpdateMode = 1 };

	enMode _Mode;

	string _Country;
	string _CurrencyCode;
	string _CurrencyName;
	float _Rate;


	static clsCurrency _GetEmptyCurrencyObject() {

		return clsCurrency(enMode::EmptyMode, "", "", "", 0);
	}

	static clsCurrency _ConvertLineToCurrencyObject(string Line, string Seperator = "#//#") {

		vector <string> vData = clsString::Split(Line, Seperator);

		return clsCurrency(enMode::UpdateMode, vData[0], vData[1], vData[2], stof(vData[3]));



	}

	static string _ConvertCurrencyObjectToLine(clsCurrency C, string Seperator = "#//#") {
		string Line = "";

		Line += C.Country() + Seperator;
		Line += C.CurrencyCode() + Seperator;
		Line += C.CurrencyName() + Seperator;
		Line += to_string(C.Rate());

		return Line;

	}

	static vector <clsCurrency> _LoadAllCurrenciesFromFile() {

		vector <clsCurrency> vCurrencies;

		fstream MyFile;

		MyFile.open("Currencies.txt", ios::in);

		if (MyFile.is_open()) {
			string Line = "";

			while (getline(MyFile, Line)) {

				vCurrencies.push_back(_ConvertLineToCurrencyObject(Line));
			}

			MyFile.close();
		}

		return vCurrencies;
	}

	static void _SaveCurrenciesInFile(vector <clsCurrency> vCurrencies) {
		
		fstream MyFile;

		MyFile.open("Currencies.txt", ios::out);

		if (MyFile.is_open()) {

			for (clsCurrency C : vCurrencies) {
				MyFile << _ConvertCurrencyObjectToLine(C) << endl;
			}

			MyFile.close();
		}
	}

	void _Update() {

		vector <clsCurrency> vCurrencies = _LoadAllCurrenciesFromFile();

		for (clsCurrency& C : vCurrencies) {

			if (C.CurrencyCode() == CurrencyCode()) {
				C = *this;
				break;
			}
		}

		// Save In File

		_SaveCurrenciesInFile(vCurrencies);
	}

public:

	clsCurrency(enMode Mode, string Country, string CurrencyCode, string CurrencyName, float Rate) {

		_Mode = Mode;
		_Country = Country;
		_CurrencyName = CurrencyName;
		_CurrencyCode = CurrencyCode;
		_Rate = Rate;

	}

	bool IsEmpty() {
		return (_Mode == enMode::EmptyMode);
	}

	// Read Only Properties
	string Country() {
		return _Country;
	}

	string CurrencyCode() {
		return _CurrencyCode;
	}

	string CurrencyName() {
		return _CurrencyName;
	}

	// Read & Update Property
	void UpdateRate(float NewRate) {

		_Rate = NewRate;
		_Update();
	}

	float Rate() {
		return _Rate;
	}

	static clsCurrency FindByCountry(string Country) {
		vector <clsCurrency> vCurrencies = _LoadAllCurrenciesFromFile();

		for (clsCurrency C : vCurrencies) {
			if (clsString::WordToLowerCase(C.Country()) == clsString::WordToLowerCase(Country)) {

				return clsCurrency(enMode::UpdateMode, C.Country(), C.CurrencyCode(), C.CurrencyName(), C.Rate());
			}
		}

		return _GetEmptyCurrencyObject();

	}

	static clsCurrency FindByCode(string CurrencyCode) {
		vector <clsCurrency> vCurrencies = _LoadAllCurrenciesFromFile();

		for (clsCurrency C : vCurrencies) {
			if (clsString::WordToLowerCase(C.CurrencyCode()) == clsString::WordToLowerCase(CurrencyCode)) {

				return clsCurrency(enMode::UpdateMode, C.Country(), C.CurrencyCode(), C.CurrencyName(), C.Rate());
			}
		}

		return _GetEmptyCurrencyObject();

	}

	static vector <clsCurrency> GetCurrenciesList() {
		return _LoadAllCurrenciesFromFile();
	}

	float ConvertCurrencyToDollar(float Amount) {
		return Amount / Rate();
	}

	float ConvertDollarToThisCurrency(float Amount) {
		return Amount * Rate();
	}

	float ConvertCurrencyToAnother(float Amount, clsCurrency Currency2) {

		float CurrencyToUSD = ConvertCurrencyToDollar(Amount);

		if (Currency2.CurrencyCode() == "USD") {
			return CurrencyToUSD;
		}

		return (float)(CurrencyToUSD * Currency2.Rate());
	}

	static bool DoesCurrencyExist(string CurrencyCode) {

		clsCurrency C = clsCurrency::FindByCode(CurrencyCode);
		return (!C.IsEmpty());
	}

};

