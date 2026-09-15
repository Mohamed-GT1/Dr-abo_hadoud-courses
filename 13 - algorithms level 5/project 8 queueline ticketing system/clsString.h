#pragma once
#include<iostream>
#include<vector>
#include<string>
using namespace std;

class clsString
{
private:
	string _value;

public:
	clsString() {
		_value = "";
	}

	clsString(string value) {
		_value = value;
	}

	string GetValue() {
		return _value;
	}

	void SetValue(string value) {
		_value = value;
	}

	__declspec(property(get = GetValue, put = SetValue)) string Value;


	static void PrintFirstLetterOfEachWord(string text) {
		cout << "the first letter of each word : \n";
		cout << text[0] << endl;

		for (int i = 0; i < text.size(); i++) {
			if (text[i] == ' ' && text[i + 1] != ' ') {
				cout << text[i + 1] << endl;
			}
		}
	}

	void PrintFirstLetterOfEachWord() {
		PrintFirstLetterOfEachWord(_value);
	}


	static void UpperCaseFirstLetterInEachWord(string text) {
		text[0] = toupper(text[0]);

		for (int i = 0; i < text.size(); i++) {
			if (text[i] == ' ' && text[i + 1] != ' ')
				text[i + 1] = toupper(text[i + 1]);
		}

		cout << text;
	}

	void UpperCaseFirstLetterInEachWord() {
		UpperCaseFirstLetterInEachWord(_value);
	}


	static string LowerCaseFirstLetterInEachWord(string text) {
		text[0] = tolower(text[0]);

		for (int i = 0; i < text.size(); i++) {
			if (text[i] == ' ' && text[i + 1] != ' ') {
				text[i + 1] = tolower(text[i + 1]);
			}
		}

		return text;
	}

	string LowerCaseFirstLetterInEachWord() {
		return LowerCaseFirstLetterInEachWord(_value);
	}


	static string StringToUpperCase(string text) {
		for (int i = 0; i < text.size(); i++) {
			text[i] = toupper(text[i]);
		}
		return text;
	}

	string StringToUpperCase() {
		return StringToUpperCase(_value);
	}


	static string StringToLowerCase(string text) {
		for (int i = 0; i < text.size(); i++) {
			text[i] = tolower(text[i]);
		}
		return text;
	}

	string StringToLowerCase() {
		return StringToLowerCase(_value);
	}


	static char InvertCharacter(char c) {
		c = (isupper(c)) ? tolower(c) : toupper(c);
		return c;
	}


	static string InvertString(string text) {
		for (int i = 0; i < text.size(); i++) {
			text[i] = InvertCharacter(text[i]);
		}
		return text;
	}

	string InvertString() {
		return InvertString(_value);
	}


	static int CountLowerLetters(string text) {
		int count = 0;
		for (int i = 0; i < text.size(); i++) {
			if (islower(text[i]))
				count++;
		}
		return count;
	}

	int CountLowerLetters() {
		return CountLowerLetters(_value);
	}


	static int CountUpperLetters(string text) {
		int count = 0;
		for (int i = 0; i < text.size(); i++) {
			if (isupper(text[i]))
				count++;
		}
		return count;
	}

	int CountUpperLetters() {
		return CountUpperLetters(_value);
	}


	static int CountCharacterFrequency(const string& text, char character) {
		int count = 0;
		for (int i = 0; i < text.size(); i++) {
			if (text[i] == character)
				count++;
		}
		return count;
	}

	int CountCharacterFrequency(char character) {
		return CountCharacterFrequency(_value, character);
	}


	static int CountCharacterFrequencyIgnoreCase(const string& text, char c) {
		int count = 0;
		count += CountCharacterFrequency(text, toupper(c));
		count += CountCharacterFrequency(text, tolower(c));
		return count;
	}

	int CountCharacterFrequencyIgnoreCase(char c) {
		return CountCharacterFrequencyIgnoreCase(_value, c);
	}


	static int CountCharacterFrequency2(string text, char c, bool caseSensitive = true) {
		int count = 0;
		for (int i = 0; i < text.size(); i++) {
			if (caseSensitive) {
				if (text[i] == c)
					count++;
			}
			else {
				if (tolower(text[i]) == tolower(c))
					count++;
			}
		}
		return count;
	}

	int CountCharacterFrequency2(char c, bool caseSensitive = true) {
		return CountCharacterFrequency2(_value, c, caseSensitive);
	}


	static bool IsVowelLetter(char c) {
		c = tolower(c);
		return (c == 'a') || (c == 'e') || (c == 'i') || (c == 'o') || (c == 'u');
	}


	static int CountVowel(string text) {
		int count = 0;
		for (const char c : text) {
			if (IsVowelLetter(c))
				count++;
		}
		return count;
	}

	int CountVowel() {
		return CountVowel(_value);
	}


	static void PrintVowelsInString(string text) {
		for (const char& c : text) {
			if (IsVowelLetter(c))
				cout << c << " ";
		}
	}

	void PrintVowelsInString() {
		PrintVowelsInString(_value);
	}


	static void PrintEachWordInString(const string& text) {
		for (int i = 0; i < text.length(); i++) {
			if (text[i] != ' ')
				cout << text[i];

			if (text[i] == ' ' && text[i + 1] != ' ')
				cout << endl;
		}
	}

	void PrintEachWordInString() {
		PrintEachWordInString(_value);
	}


	static void PrintEachWordInString2(string text) {
		int pos = 0;
		string delim = " ";
		string word;
		while ((pos = text.find(delim)) != string::npos) {
			word = text.substr(0, pos);
			if (word != "")
				cout << word << endl;
			text = text.erase(0, pos + 1);
		}

		if (text != "")
			cout << text;
	}

	void PrintEachWordInString2() {
		PrintEachWordInString2(_value);
	}


	static int CountEachWordInString(string text) {
		int pos = 0;
		string delim = " ";
		int count = 0;
		while ((pos = text.find(delim)) != string::npos) {
			if (pos > 0)
				count++;
			text = text.erase(0, pos + 1);
		}

		if (text != "")
			count++;

		return count;
	}

	int CountEachWordInString() {
		return CountEachWordInString(_value);
	}


	static vector<string> SplitString(string text, string delim) {
		vector<string> words;
		int pos;
		string word;

		while ((pos = text.find(delim)) != string::npos) {
			word = text.substr(0, pos);
			if (word != "")
				words.push_back(word);
			text.erase(0, pos + delim.length());
		}

		if (text != "")
			words.push_back(text);

		return words;
	}

	vector<string> SplitString(string delim) {
		return SplitString(_value, delim);
	}


	static string TrimLeft(string text) {
		//works fine, just another implementation
				//while (text[0] == ' ') {

						//text.erase(0,1);
				//}
				//return text;
		
		for (int i = 0; i < text.size(); i++) {
			if (text[i] != ' ')
				return text.substr(i, text.size() - i);
		}
		return text; 
	}

	string TrimLeft() {
		return TrimLeft(_value);
	}

	

	static string TrimRight(string text) {
		///*works fine , just another implementation
		//int pos= text.size() - 1;

		//while (text[pos] == ' ') {
		//	text.erase(pos, 1);
		//	pos = text.size() - 1;

		//}

		//return text;*/
	for (int i = text.length() - 1; i >= 0; i--)
			if (text[i] != ' ')
				return text.substr(0, i + 1);
		return text; // all-space (or empty) string
	}

	string TrimRight() {
		return TrimRight(_value);
	}


	static string Trim(string text) {
		text = TrimLeft(text);
		text = TrimRight(text);
		return text;
	}

	string Trim() {
		return Trim(_value);
	}


	static string JoinString(const vector<string>& words, string separator) {
		string text;
		for (const string& word : words) {
			text += word + separator;
		}
		text.erase(text.size() - separator.size(), separator.size());
		return text;
	}
	

	static string JoinString(string arr[], int length, string separator) {
		string text = "";
		for (int i = 0; i < length; i++) {
			text += arr[i] + separator;
		}
		return text.substr(0, text.size() - separator.size());
	}



	static string ReverseString(string text) {
		string reversedString;
		vector<string> words = SplitString(text, " ");

		for (int i = words.size() - 1; i >= 0; i--)
			reversedString += words[i] + " ";

		return reversedString.substr(0, reversedString.size() - 1);
	}

	string ReverseString() {
		return ReverseString(_value);
	}


	static string ReplaceWordInStringManual(string text, string wordToReplace, string replacement, bool CaseSensitive) {
		vector<string> words = SplitString(text, " ");

		for (string& word : words) {
			if (!CaseSensitive) {
				if (StringToLowerCase(word) == StringToLowerCase(wordToReplace))
					word = replacement;
			}
			else if (word == wordToReplace)
				word = replacement;
		}

		text = JoinString(words, " ");
		return text;
	}

	string ReplaceWordInStringManual(string wordToReplace, string replacement, bool CaseSensitive) {
		return ReplaceWordInStringManual(_value, wordToReplace, replacement, CaseSensitive);
	}


	static string ReplaceWordInString(string text, string wordToReplace, string replacement) {
		int pos;
		while ((pos = text.find(wordToReplace)) != string::npos) {
			text.replace(pos, wordToReplace.size(), replacement);
		}
		return text;
	}

	string ReplaceWordInString(string wordToReplace, string replacement) {
		return ReplaceWordInString(_value, wordToReplace, replacement);
	}


	static string RemovePunctuation(string text) {
		//apparently slower
		//for (int i = 0; i < text.length();i++) {

				//if (ispunct(text[i]))
					//text.erase(i, 1);

		//}
		string s = "";
		for (int i = 0; i < text.length(); i++) {
			if (!ispunct(text[i]))
				s += text[i];
		}
		return s;
	}

	string RemovePunctuation() {
		return RemovePunctuation(_value);
	}

};
