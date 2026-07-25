#pragma once
#include <string>
#include <vector>
#include <iostream>

using namespace std;



class clsString {

private:
	string _Value;


public:

	clsString() {
		_Value = "";
	}

	clsString(string Value) {
		_Value = Value;

	}

	void SetValue(string Value) {
		_Value = Value;
	}

	string GetValue() {
		return _Value;
	}

	__declspec(property(get = GetValue, put = SetValue)) string Value;


	static bool IsUpperCase(char letter) {
		return ((int)letter >= 65 && (int)letter <= 90);
	}

	static bool IsLowerCase(char letter) {
		return ((int)letter >= 97 && (int)letter <= 122);
	}

	static bool IsVowel(char letter) {
		letter = tolower(letter);
		return (letter == 'a' || letter == 'i' || letter == 'u' || letter == 'o' || letter == 'e');
	}

	static void SwapTwoValuesInVector(vector<string>& vWords, int index1, int index2) {

		string temp = vWords[index1];
		vWords[index1] = vWords[index2];
		vWords[index2] = temp;

	}

	static void ReverseVector(vector <string>& vWords) {
		short len = vWords.size() / 2; // 2

		for (int i = 0; i < len; i++) {
			SwapTwoValuesInVector(vWords, i, (vWords.size() - i - 1));
		}
	}



	// Length
	static short Length(string Value) {
		return Value.length();
	}
	short Length() {
		return _Value.length();
	}

	// Lower Case
	static string WordToLowerCase(string word) {

		string newWord = "";

		for (int i = 0; i < word.length(); i++) {
			newWord += tolower(word[i]);
		}

		return newWord;
	}
	string WordToLowerCase() {

		return WordToLowerCase(_Value);
	}

	// Upper Case
	static string WordToUpperCase(string Word) {

		for (int i = 0; i < Word.length(); i++) {
			Word[i] = toupper(Word[i]);
		}
		return Word;
	}
	string WordToUpperCase() {

		return WordToUpperCase(_Value);
	}

	// Split String
	static vector<string> Split(string s, string delimiter) {

		vector <string> vWords;

		short pos = 0;
		string word;

		while ((pos = s.find(delimiter)) != string::npos) {

			word = s.substr(0, pos);

			if (word != "") {
				vWords.push_back(word);
			}

			s.erase(0, pos + delimiter.length());
		}

		if (s != "") {
			vWords.push_back(s);
		}

		return vWords;
	}
	vector<string> Split(string delimiter) {

		return Split(_Value, delimiter);
	}

	// Join String
	static string Join(vector <string> vWords, string delim) {

		string expression = "";

		//for (const string& word : vWords) {
		//	expression.append(word);
		//	expression.append(delim);
		//}

		for (size_t i = 0; i < vWords.size(); i++) {
			expression.append(vWords[i]);

			if (i < (vWords.size() - 1)) {
				expression.append(delim);
			}

		}

		return expression;
	}
	static string Join(string arr[], int arrLength, string delim) {

		string expression = "";

		for (int i = 0; i < arrLength; i++) {
			expression += arr[i];

			if (i < (arrLength - 1)) {
				expression += delim;
			}

		}


		return expression;
	}


	// Trim Functions
	static string TrimLeft(string s) {
		short pos = 0;

		while (s[pos] == ' ') { // "    Fareed"
			pos++;
		}

		s.erase(0, pos);
		return s;
	}
	string TrimLeft() {

		return TrimLeft(_Value);
	}

	static string TrimRight(string s) {
		short pos = s.length() - 1;

		while (s[pos] == ' ') {
			pos--;
		}

		s.erase(pos + 1);
		return s;
	}
	string TrimRight() {

		return TrimRight(_Value);
	}

	static string Trim(string s) {

		s = TrimLeft(s);
		s = TrimRight(s);

		return s;
	}
	string Trim() {

		return Trim(_Value);
	}

	// Replace old word with new
	static string ReplaceWordInString(string s, string oldWord, string newWord, bool matchCase = true) {

		vector <string> vWords = Split(s, " ");

		for (string& word : vWords) {
			if (matchCase) {
				if (word == oldWord) {
					word = newWord;
				}
			}
			else {
				if (WordToLowerCase(word) == WordToLowerCase(oldWord)) {
					word = newWord;
				}
			}


		}

		return Join(vWords, " ");
	}
	string ReplaceWordInString(string oldWord, string newWord, bool matchCase = true) {

		return ReplaceWordInString(_Value, oldWord, newWord, matchCase);
	}


	// Count Functions
	enum enLetterCase { small_letters = 0, capital_letters = 1, all = 2, special_letter = 3 };
	static short CountLettersInString(string s, enLetterCase letter_case = enLetterCase::all, char letter = ' ') {

		switch (letter_case) {

		case enLetterCase::all:
			return s.length();
			break;

		case enLetterCase::capital_letters:
			return CountCapitalLetters(s);
			break;

		case enLetterCase::small_letters:
			return CountSmallLetters(s);
			break;

		case enLetterCase::special_letter:
			return CountSpecialLetters(s, letter);
			break;

		default:
			return 0;

		}
	}


	static int CountWords(string s) {

		int counter = 0;
		string delim = " ";
		short pos = 0;

		while ((pos = s.find(delim)) != string::npos) {

			if (s.substr(0, pos) != "") {
				counter++;
			}

			s.erase(0, pos + delim.length());

		}

		if (s != "") {
			counter++;
		}

		return counter;
	}
	int CountWords() {

		return CountWords(_Value);
	}

	static short CountCapitalLetters(string s) {

		short counter = 0;

		for (short i = 0; i < s.length(); i++) {
			if (IsUpperCase(s[i])) {
				counter += 1;
			}
		}

		return counter;

	}
	short CountCapitalLetters() {
		return  CountCapitalLetters(_Value);
	}

	static short CountSmallLetters(string s) {

		short counter = 0;

		for (short i = 0; i < s.length(); i++) {
			if (IsLowerCase(s[i])) {
				counter += 1;
			}

		}
		return counter;

	}
	short CountSmallLetters() {

		return CountSmallLetters(_Value);
	}

	static short CountSpecialLetters(string s, char letter, bool isCaseSensitive = true) {
		short counter = 0;

		if (letter == ' ') return letter;

		for (short i = 0; i < s.length(); i++) {

			if (!isCaseSensitive) {

				if (tolower(s[i]) == tolower(letter)) { // s[i] == letter || s[i] == invertLetterCase(letter)
					counter += 1;
				}
			}

			else {
				if (s[i] == letter) {
					counter += 1;
				}
			}

		}

		return counter;

	}
	short CountSpecialLetters(char letter, bool isCaseSensitive = true) {

		return CountSpecialLetters(_Value, letter, isCaseSensitive);
	}

	static short CountVowels(string s) {

		short counter = 0;
		for (int i = 0; i < s.length(); i++) {
			if (IsVowel(s[i])) {
				counter += 1;
			}
		}

		return counter;
	}
	short CountVowels() {
		return CountVowels(_Value);
	}

	// Print
	static void PrintEachWord(string s) {

		string delim = " ";
		short pos = 0;
		string newWord;

		cout << "\nThese are the words : " << endl;

		while ((pos = s.find(delim)) != string::npos) {

			newWord = s.substr(0, pos);

			if (newWord != "") {
				cout << newWord << endl;
			}

			s.erase(0, pos + delim.length());
		}

		if (s != "") {
			cout << s << endl;
		}

	}
	void PrintEachWord() {
		return PrintEachWord(_Value);
	}

	// Reverse 
	static string Reverse(string expression) {

		vector <string> vWords = Split(expression, " ");

		ReverseVector(vWords);

		return Join(vWords, " ");

	}
	string Reverse() {

		return  Reverse(_Value);
	}

	static string RemoveAllPunctuaionsFromString(string s) {

		string s2 = "";
		s2.reserve(s.size());

		for (char c : s) {
			if (!ispunct((c))) {
				s2 += c;
			}
		}

		return s2;
	}
	string RemoveAllPunctuaionsFromString() {
		return  RemoveAllPunctuaionsFromString(_Value);
	}

};

