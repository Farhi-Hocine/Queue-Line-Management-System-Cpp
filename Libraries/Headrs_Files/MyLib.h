#pragma once
#include <iostream>
using namespace std;

namespace Mylib
{
	int ReadNumber()
	{
		int Number;
		cout << "Please enter a number?" << endl;
		cin >> Number;

		while (cin.fail())
		{
			// user didn't input a number
			cin.clear();
			cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

			cout << "Invalid Number, Enter a valid one:" << endl;
			cin >> Number;
		}

		return Number;
	}

	int MaxOf2Num(int Num1, int Num2)
	{
		if (Num1 > Num2)
			return Num1;
		else
			return Num2;
	}
	int MaxOf3Num(int Num1, int Num2, int Num3)
	{
		return (MaxOf2Num(Num1, MaxOf2Num(Num2, Num3)));
	}
	void Swap2Numbers(int& A, int& B)
	{
		int x;
		x = A;
		A = B;
		B = x;
	}
	bool ValidateAge(int age, int from, int to)
	{
		return (age >= from && age <= to);
	}
	int ReadPositiveNumber()
	{
		int Num;
		do
		{
			cout << "Enter a positive number : " << endl;
			cin >> Num;

		} while (Num < 0);
		return Num;
	}
	bool isPrime(int n) {
		if (n <= 1) return false;
		if (n <= 3) return true;

		if (n % 2 == 0 || n % 3 == 0)
			return false;

		for (int i = 5; i * i <= n; i += 6) {
			if (n % i == 0 || n % (i + 2) == 0)
				return false;
		}
		return true;
	}
	bool isPerfectNumber(int Num)
	{
		int sum = 1;
		for (int i = 2; i <= Num / 2; i++)
		{
			if (Num % i == 0)
				sum += i;

		}
		return sum == Num;
	}
	int SumOfDegits(int Num)
	{
		int remainder, Sum = 0;
		do
		{
			remainder = Num % 10;
			Num = Num / 10;
			Sum += remainder;

		} while (Num != 0);
		return Sum;
	}
	int ReverseNumber(int Num)
	{
		int remainder, ReverseNum = 0;
		do
		{
			remainder = Num % 10;
			Num = Num / 10;
			ReverseNum = ReverseNum * 10 + remainder;
		} while (Num != 0);
		return ReverseNum;
	}
	int DigitFrequency(int digit, int Num)
	{
		int remainder, frequency = 0;
		do
		{
			remainder = Num % 10;
			Num = Num / 10;
			if (remainder == digit)
			{
				frequency++;
			}
		} while (Num != 0);
		return frequency;
	}
	bool isPalindromeNumber(int Num)
	{
		return(Num == ReverseNumber(Num));
	}

	string ReadText()
	{
		string Text;
		cout << "Enter a texxt " << endl;
		cin >> Text;
		return Text;
	}
	string Encryption(string Text, int Key)
	{
		int length = Text.length();

		for (size_t i = 0; i <= length; i++)
		{
			Text[i] = char((int)Text[i] + Key);
		}

		return Text;
	}
	string Decryption(string Text, int Key)
	{
		int length = Text.length();

		for (size_t i = 0; i <= length; i++)
		{
			Text[i] = char((int)Text[i] - Key);
		}

		return Text;
	}

	int RandomNumber(int From, int To)
	{
		int randNum = rand() % (To - From + 1) + From;
		return randNum;  
	}




}

