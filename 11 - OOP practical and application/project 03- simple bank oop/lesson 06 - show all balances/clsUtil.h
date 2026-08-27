#pragma once
#include<iostream>
#include<string>
using namespace std;


class clsUtil
{
public:
	enum CharType {
		capitalLetter=0, smallLetter, SpecialCharacter, Digit,Mix
	};


	static void sranding() {
		 srand((unsigned)time(NULL));
		 
	}


	static int ReadPositiveNumber(string message) {

		int number;

		do {
			cout << message << endl;
			cin >> number;

		} while (number < 0);

		return number;
	}

	static int ReadNumberInRange(string message, int from, int to) {
		int number;

		do {
			cout << message << endl;
			cin >> number;

			if (number < from || number > to)
				cout << "invalid input try again";

		} while (number < from || number > to);
		return number;

	}


	static string ReadString(string message) {
		string text;
		cout << message;
		getline(cin, text);
		cout << endl;
		return text;
	}


	static int GenerateRandomNumber(int from, int to) {


		return rand() % (to - from + 1) + from;
	}

	static char GenerateRandomChar(CharType rc) {

		if (rc == CharType::Mix)
			rc = (CharType)GenerateRandomNumber(0, 3);

		if (rc == CharType::capitalLetter) {
			return char(GenerateRandomNumber(65, 90));
		}
		else if (rc == CharType::smallLetter) {
			return char(GenerateRandomNumber(97, 122));
		}
		else if (rc == CharType::SpecialCharacter)
			return char(GenerateRandomNumber(33, 47));
		else if (rc == CharType::Digit) {
			return char(GenerateRandomNumber(48, 57));
		}

		return char(GenerateRandomNumber(65, 90));
	}

	static string GenerateRandomWord(CharType character, int length) {
		string word = "";
		for (int i = 1; i <= length; i++) {
			word += GenerateRandomChar(character);
		}
		return word;
	}

	static string GenerateKey(CharType rc) {


		string key = "";
		for (int i = 1; i <= 4; i++) {
			key += GenerateRandomWord(rc, 4);
			if (i < 4)
				key += "-";

		}
		return key;
	}

	static void GenerateKeys(CharType rc,int number) {

		for (int i = 1; i <= number; i++) {
			cout << "key [" << i << "] : ";
			cout << GenerateKey(rc) << endl;
		}
	}


	static void FillArrayFromUser(int arr[100], int length) {

		cout << "enter the values for the array.\n";

		for (int i = 0; i < length; i++) {
			cout << "element [" << i + 1 << "] : ";
			cin >> arr[i];
		}


		cout << endl;


	}




	static void PrintArray(int arr[], int length) {
		cout << "\narray size is " << length << endl;

		cout << "[ ";
		for (int i = 0; i < length; i++) {
			cout << arr[i] << " , ";
		}
		cout << "]\n";
	}
	static void PrintArray(string arr[], int length) {
		cout << "\narray size is " << length << endl;

		cout << "[ ";
		for (int i = 0; i < length; i++) {
			cout << arr[i] << " , ";
		}
		cout << "]\n";
	}

	

	static void FillArrayWithRandomNumbers(int arr[100], int length,int from , int to) {


		for (int i = 0; i < length; i++) {
			arr[i] = GenerateRandomNumber(from, to);
		}

	}
	static void FillArrayWithRandomwords(string arr[100], int length,CharType rc,int wordLength) {


		for (int i = 0; i < length; i++) {
			arr[i] = GenerateRandomWord(rc,wordLength);
		}

	}

	static void swap(int& a, int& b) {
		int temp = a;
		a = b;
		b = temp;
	}

	static void swap(double& a, double& b) {
		double temp = a;
		a = b;
		b = temp;
	}

	static void swap(string& a, string& b) {
		string temp = a;
		a = b;
		b = temp;
	}
	static void swap(char& a, char& b) {
		char temp = a;
		a = b;
		b = temp;
	}
	static void swap(bool & a, bool & b) {
		bool temp = a;
		a = b;
		b = temp;
	}

	



	static void ShuffleArray(int arr[100], int length) {
		int temp;

		for (int i = 0; i < length; i++) {
			swap(arr[GenerateRandomNumber(0, length - 1)], arr[GenerateRandomNumber(0, length - 1)]);
		}

	}
	static void ShuffleArray(string arr[100], int length) {
		int temp;

		for (int i = 0; i < length; i++) {
			swap(arr[GenerateRandomNumber(0, length - 1)], arr[GenerateRandomNumber(0, length - 1)]);
		}

	}



	static void FillArrayWithKeys(string arr[100], int length,CharType rc) {

		for (int i = 0; i < length; i++) {
			arr[i] = GenerateKey(rc);
		}
	}

	static int GetNumberIndexInArray(int arr[100], int length, int number) {

		for (int i = 0; i < length; i++) {
			if (arr[i] == number)
				return i;
		}
		return -1;
	}

	static bool DoesNumberExistInArray(int arr[100], int length, int number) {

		if (GetNumberIndexInArray(arr, length, number) != -1)
			return true;
		else
			return false;

	}
	

	static void CopyArray(int arrToBeCoppied[100], int length, int arrDestination[100] ){


		for (int i = 0; i < length; i++) {
			arrDestination[i] = arrToBeCoppied[i];
		}


	}
	static bool IsOdd(int number) {
		return !(number % 2 == 0);
	}


	static bool CheckIfPrime(int number) {
		int m = number / 2;

		if (number < 2)
			return false;

		for (int i = 2; i <= m; i++) {


			if (number % i == 0)
				return false;
		}

		return true;

	}



	
	static float GetFractionPart(float number) {
		return number - (int)number;
	}


	static string EncryptText(string text, int encryptionKey) {

		int assciOfChar = 0;
		string encryptedText = "";

		for (int i = 0; i < text.length(); i++) {

			assciOfChar = (int)text[i];
			assciOfChar += encryptionKey;
			encryptedText = encryptedText + char(assciOfChar);
		}

		return encryptedText;
	}

	static string DecryptText(string encryptedText, int encryptionKey) {
		int assciOfChar;
		string decryptedText = "";

		for (int i = 0; i < encryptedText.length(); i++) {
			assciOfChar = (int)encryptedText[i];
			assciOfChar -= encryptionKey;
			decryptedText = decryptedText + char(assciOfChar);
		}
		return decryptedText;
	}
	static string NumberToText(int number)
	{

		if (number == 0)
			return "";

		if (number > 0 && number <= 19) {
			string arr[] = { "","one","two","three","four","five",
			"six","seven","eight","nine","ten","eleven","twelve","thirteen","fourteen"
			,"fifteen","sixteen","siventeen","eighteen","nineteen" };

			return arr[number] + " ";
		}

		if (number >= 20 && number <= 99) {
			string arr[] = { "","","twenty ","thirty ","fourty ","fifty ","sixty ","seventy",
			"eighty ","ninety " };

			return arr[number / 10] + NumberToText(number % 10);
		}

		if (number >= 100 && number <= 199) {
			return "one hundered " + NumberToText(number % 100);
		}

		if (number >= 200 && number <= 999) {
			return NumberToText(number / 100) + "hundereds " + NumberToText(number % 100);
		}

		if (number >= 1000 && number <= 1999) {

			return "one thousand " + NumberToText(number % 1000);
		}

		if (number >= 2000 && number <= 999999) {
			return NumberToText(number / 1000) + "thousands " + NumberToText(number % 1000);
		}

		if (number >= 1000000 && number <= 1999999) {
			return "one million" + NumberToText(number / 1000000);
		}

		if (number >= 2000000 && number <= 999999999) {
			return NumberToText(number / 1000000) + "million " + NumberToText(number % 1000000);
		}

		if (number >= 1000000000 && number <= 1999999999) {
			return "one billion " + NumberToText(number % 1000000000);
		}
		else {
			return NumberToText(number / 1000000000) + "millions " + NumberToText(number % 1000000000);
		}
	}

};

