#include <iostream>
#include <string>
#include <cctype>
#include <vector>
#include "MyStringLib.h"
using namespace std;

namespace MyStringLib
{
	string ReadString()
	{
		string S1;
		cout << "\nPlease Enter a string : " << endl;
		getline(cin, S1);
		return S1;
	}
	char ReadCharacter()
	{
		char C;
		cout << "Please Enter a Character : " << endl;
		cin >> C;
		return C;
	}
	void UppercaseFirstCharInString(string St)
	{
		bool isFirstLetter = true;
		for (size_t i = 0; i < St.length(); i++)
		{
			if (St.at(i) != ' ' && isFirstLetter)
			{
				if (islower(St.at(i)))
				{
					St.at(i) = toupper(St.at(i));
				}

			}
			isFirstLetter = St.at(i) == ' ' ? true : false;
		}
	}

	string UperAllString(string S1)
	{
		for (size_t i = 0; i < S1.length(); i++)
		{
			S1[i] = toupper(S1[i]);
		}
		return S1;
	}
	string LoweAllString(string S1)
	{
		for (size_t i = 0; i < S1.length(); i++)
		{
			S1[i] = tolower(S1[i]);
		}
		return S1;
	}
	char InvertLetterCase(char C)
	{
		return islower(C) ? toupper(C) : tolower(C);
	}
	string InvertAllString(string S1)
	{
		for (size_t i = 0; i < S1.length(); i++)
		{
			S1[i] = InvertLetterCase(S1[i]);
		}
		return S1;
	}
	short CountCapitalLetters(const string& S1)
	{
		short counter = 0;
		for (size_t i = 0; i < S1.length(); i++)
		{
			if (isupper(S1[i]))
				counter++;

		}
		return counter;
	}
	short CountSmalLetters(const string& S1)
	{
		short counter = 0;
		for (size_t i = 0; i < S1.length(); i++)
		{
			if (islower(S1[i]))
				counter++;
		}
		return counter;
	}
	short CharacterFreq(const string& S1, char C1)
	{
		short Frequency = 0;
		for (size_t i = 0; i < S1.length(); i++)
		{
			if (S1[i] == C1)
				Frequency++;
		}
		return Frequency;
	}
	short CharacterFreqMatchCase(const string& S1, char C1, bool Sensetive)
	{
		short Counter = 0;
		for (size_t i = 0; i < S1.length(); i++)
		{
			if (Sensetive)
			{
				if (S1[i] == C1)
					Counter++;
			}
			else
			{
				if (isupper(S1[i]) == isupper(C1))
				{
					Counter++;
				}
			}
		}
		return Counter;
	}
	bool isVowel(char C1)
	{
		C1 = tolower(C1);
		return (C1 == 'a' || C1 == 'e' || C1 == 'i' || C1 == 'o' || C1 == 'u');
	}
	short CountVowels(const string& S1)
	{
		short counter = 0;
		for (size_t i = 0; i < S1.length(); i++)
		{
			if (MyStringLib::isVowel(S1[i]))
				counter++;
		}
		return counter;
	}
	void PrintVowels(const string& S1)
	{
		for (size_t i = 0; i < S1.length(); i++)
		{
			if (MyStringLib::isVowel(S1[i]))
				cout << S1[i] << "    ";
		}
	}
	void PrintEachWordInSTringV2(string S1)
	{
		string delim = " ";
		string Word = "";
		short pos = 0;
		while (S1.find(delim) != string::npos)
		{
			pos = S1.find(delim);
			Word = S1.substr(0, pos);
			if (Word != "")
			{
				cout << endl << Word;
			}
			S1.erase(0, pos + delim.length());
		}
		if (S1 != "")
		{
			cout << endl << S1;
		}
	}
	vector <string> SplitString(string S1, string delim )
	{
		vector <string> vTokens;
		string Token = "";
		short pos = 0, counter = 0;
		while (S1.find(delim) != string::npos)
		{
			pos = S1.find(delim);
			Token = S1.substr(0, pos);
			if (Token != "")
			{
				vTokens.push_back(Token);
			}
			S1.erase(0, pos + delim.length());
		}
		if (S1 != "")
		{
			vTokens.push_back(S1);
		}
		return vTokens;
	}
	string TrimLeft(string S1)
	{
		short Start = 0;
		if ((S1.find_first_not_of(" ")) != string::npos)
		{
			Start = S1.find_first_not_of(" ");
			S1 = S1.substr(Start);
		}
		return S1;

	}
	string TrimRight(string S1)
	{
		short End = 0;
		if ((S1.find_last_not_of(" ")) != string::npos)
		{
			End = S1.find_last_not_of(" ");

			S1 = S1.substr(0, End + 1);
		}
		return S1;

	}
	string Trim2(string S1)
	{
		string S = TrimLeft(S1);
		return TrimRight(S);
	}
	string JoinString(vector <string>& vTokens, string Separator)
	{
		string S1 = "";
		for (const string& Token : vTokens)
		{
			if (Token != vTokens[vTokens.size() - 1])
				S1 = S1 + Token + Separator;
			else
				S1 = S1 + Token;

		}
		return S1;
	}
	string JoinString(string Arr[100], short length, string Separator)
	{
		string S1 = "";
		for (size_t i = 0; i < length - 1; i++)
		{
			S1 = S1 + Arr[i] + Separator;
		}
		S1 = S1 + Arr[length - 1];
		return S1;
	}
	string ReverseWordsString(string S1)
	{
		string delim = " ";
		string Word = "";
		string RevS = "";
		short pos = 0;
		while (S1.rfind(delim) != string::npos)
		{
			pos = S1.rfind(delim);
			Word = S1.substr(pos + 1, S1.length() - pos);
			if (Word != "")
			{
				RevS = RevS + Word + delim;
			}
			S1.erase(pos, S1.length() - pos);
		}
		if (S1 != "")
		{
			RevS = RevS + S1;
		}
		return RevS;
	}
	string ReverseWordsString2(string  S1)
	{
		vector <string> vString;
		string S2 = "";
		vString = MyStringLib::SplitString(S1);
		vector <string>::iterator Iter;
		Iter = vString.end();
		while (Iter != vString.begin())
		{
			Iter--;
			S2 = S2 + *Iter + " ";
		}

		S2 = S2.substr(0, S2.length() - 1);
		return S2;
	}


}