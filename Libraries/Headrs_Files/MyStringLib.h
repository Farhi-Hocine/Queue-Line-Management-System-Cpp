#pragma once
#include <string>
#include <vector>

using namespace std;

namespace MyStringLib
{
	string ReadString();
	char ReadCharacter();

	void UppercaseFirstCharInString(string St);

	string UperAllString(string S1);
	string LoweAllString(string S1);

	char InvertLetterCase(char C);
	string InvertAllString(string S1);

	short CountCapitalLetters(const string& S1);
	short CountSmalLetters(const string& S1);

	short CharacterFreq(const string& S1, char C1);
	short CharacterFreqMatchCase(const string& S1, char C1, bool Sensetive = true);

	bool isVowel(char C1);
	short CountVowels(const string& S1);
	void PrintVowels(const string& S1);

	void PrintEachWordInSTringV2(string S1);

	vector<string> SplitString(string S1, string delim = " ");

	string TrimLeft(string S1);
	string TrimRight(string S1);
	string Trim2(string S1);

	string JoinString(vector<string>& vTokens, string Separator);
	string JoinString(string Arr[100], short length, string Separator);

	string ReverseWordsString(string S1);
	string ReverseWordsString2(string S1);
}
