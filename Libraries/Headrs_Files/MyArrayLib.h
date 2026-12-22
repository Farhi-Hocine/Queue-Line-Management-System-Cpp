#pragma once
#include <iostream>

using namespace std;

namespace MyArrayLib
{

    int ReadNumber(string message)
    {
        int Number;  // Variable to hold the user's input.
        cout << "\n" << message << "\n";
        cin >> Number;  // Read the input number.
        return Number;  // Return the entered number.
    }
    int RandomNumber(int From, int To)
    {

        int randNum = rand() % (To - From + 1) + From;
        return randNum;
    }

    void ReadArray(int arr[100], int& arrLength)
    {
        cout << "\nEnter number of elements:\n";
        cin >> arrLength;  // Read the total number of elements the user wishes to input.

        cout << "\nEnter array elements: \n";
        // Loop from 0 to arrLength - 1 to read each array element.
        for (int i = 0; i < arrLength; i++)
        {
            cout << "Element [" << i + 1 << "] : ";  // Display a prompt for each element (using 1-based indexing for clarity).
            cin >> arr[i];                           // Read the current element into the array.
        }
        cout << endl;  // Print an extra newline for formatting.
    }
    void PrintArray(int arr[100], int arrLength)
    {
        // Loop through the array and print each element followed by a space.
        for (int i = 0; i < arrLength; i++)
            cout << arr[i] << " |";

        cout << "\n";  // Print a newline after all elements are printed.
    }
    int TimesRepeated(int Number, int arr[100], int arrLength)
    {
        int count = 0;  // Initialize a counter to zero.
        // Loop through the array indices from 0 to arrLength - 1.
        for (int i = 0; i <= arrLength - 1; i++)
        {
            if (Number == arr[i])  // If the current element equals the number we're checking,
            {
                count++;  // Increment the counter.
            }
        }
        return count;  // Return the total count.
    }
    void FillArrayRandomly(int arr[100], int& arrLength)
    {
        cout << "\nEnter number of elements:\n";
        cin >> arrLength;

        cout << "\nEnter array elements: \n";
        for (int i = 0; i < arrLength; i++)
        {
            arr[i] = RandomNumber(1, 100);
        }
        cout << endl;
    }
    int MaxNumberInArray(int arr[100], int arrLength)
    {
        short maxNumber = arr[0];
        for (size_t i = 1; i < arrLength; i++)
        {
            if (maxNumber < arr[i])
                maxNumber = arr[i];
        }
        return maxNumber;
    }
    int MinNumberInArray(int arr[100], int arrLength)
    {
        short Min = arr[0];
        for (size_t i = 1; i < arrLength; i++)
        {
            if (Min > arr[i])
                Min = arr[i];
        }
        return Min;
    }
    int SumOfArrayElements(int arr[100], int arrLength)
    {
        short Sum = 0;
        for (size_t i = 0; i < arrLength; i++)
        {
            Sum += arr[i];
        }
        return Sum;
    }
    float ArrayAverage(int arr[100], int arrLength)
    {
        return (float)SumOfArrayElements(arr, arrLength) / arrLength;
    }
    void CopyOfArray(int arr1[100], int arr2[100], int arrLength1, int& arrLength2)
    {
        arrLength2 = arrLength1;
        for (size_t i = 0; i < arrLength1; i++)
        {
            arr2[i] = arr1[i];
        }
    }
    void SumOfTwoArrays(int arr1[100], int arr2[100], int arr3[100], int arrLength1, int arrLength2, int& arrLength3)
    {
        arrLength3 = arrLength1;
        for (size_t i = 0; i < arrLength1; i++)
        {
            arr3[i] = arr1[i] + arr2[i];
        }
    }
    void ShuffleArray(int arr[100], int arrLength)
    {
        short Tempi, Temp;
        for (size_t i = 0; i < arrLength; i++)
        {
            Tempi = RandomNumber(0, arrLength - 1);
            Temp = arr[i];
            arr[i] = arr[Tempi];
            arr[Tempi] = Temp;
        }
    }
    void CopyOfArrayInInverse(int arr1[100], int arr2[100], int arrLength1, int& arrLength2)
    {
        arrLength2 = arrLength1;
        for (int i = 0; i < arrLength1; i++)
        {
            arr2[abs(arrLength1 - 1 - i)] = arr1[i];
        }
    }
    void SearchNumberInArray(int arr[100], int arrLength, int Element, bool& found, short& Index)
    {
        found = false;
        Index = 0;
        while (found == false && Index != arrLength)
        {
            if (arr[Index] == Element)
                found = true;
            Index++;
        }
    }
    short FindNumberPositionInArray(int Number, int arr[100], int arrLength)
    {
        for (int i = 0; i < arrLength; i++)
        {
            if (arr[i] == Number)
                return i;  // Return the index if the number is found.
        }
        // If the loop completes, the number was not found.
        return -1;
    }
    bool IsNumberInArray(int Number, int arr[100], int arrLength)
    {
        return FindNumberPositionInArray(Number, arr, arrLength) != -1;
    }
    void AddArryNumber(int arr[100], int& arrLength, int Num)
    {
        arr[arrLength] = Num;
        arrLength++;
    }
    void AskToFillArray(int arr[100], int& arrLength)
    {
        int Num;
        bool Choise;
        do
        {
            Num = ReadNumber("Please Enter a Number :");
            AddArryNumber(arr, arrLength, Num);
            Choise = (bool)ReadNumber("Do you want to continue yes=1 or No=0");

        } while (Choise);

    }
    void CopyDistinctNumberArray(int arr1[100], int arr2[100], int arrLength1, int& arrLength2)
    {
        arrLength2 = 0;
        for (size_t i = 0; i < arrLength1; i++)
        {
            if (!IsNumberInArray(arr1[i], arr2, arrLength2))
                AddArryNumber(arr2, arrLength2, arr1[i]);
        }
    }
    bool isArrayPalindrome(int arr[100], int Length)
    {
        for (size_t i = 0; i < Length / 2; i++)
        {
            if (!(arr[i] == arr[Length - i - 1]))
                return false;
        }
        return true;
    }


}



