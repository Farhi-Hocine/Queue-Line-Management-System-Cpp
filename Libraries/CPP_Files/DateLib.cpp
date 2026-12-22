#pragma once
#pragma warning(disable : 4996)
#include <ctime>
#include <iostream>
#include <iomanip>
#include "DateLib.h"
using namespace std;
namespace Datelib
{
	short ReadDay()
	{
		short Day;
		cout << "\nPlease enter a Day? ";
		cin >> Day;
		return Day;
	}
	short ReadMonth()
	{
		short Month;
		cout << "Please enter a Month? ";
		cin >> Month;
		return Month;
	}
	short ReadYear()
	{
		short Year;
		cout << "Please enter a Year? ";
		cin >> Year;
		return Year;
	}
	stDate ReadFullDate()
	{
		stDate Date;
		Date.Day = ReadDay();
		Date.Month = ReadMonth();
		Date.Year = ReadYear();
		return Date;
	}
	bool IsLeapYear(short Year)
	{
		return (Year % 4 == 0 && Year % 100 != 0) || (Year % 400 == 0);
	}
	short NumberOfDays(short year)
	{
		return IsLeapYear(year) ? 366 : 365;
	}
	short NumberOfDaysInAMonth(short Month, short Year)
	{
		if (Month < 1 || Month>12)
			return 0;
		int days[12] = { 31,28,31,30,31,30,31,31,30,31,30,31 };
		return (Month == 2) ? (IsLeapYear(Year) ? 29 : 28) :
			days[Month - 1];
	}
	bool IsLastDayInMonth(stDate Date)
	{
		return (Date.Day == NumberOfDaysInAMonth(Date.Month,
			Date.Year));
	}
	bool IsLastMonthInYear(short Month)
	{
		return (Month == 12);
	}
	short DayOfWeekOrder(short Day, short Month, short Year)
	{
		short a, y, m;
		a = (14 - Month) / 12;
		y = Year - a;
		m = Month + (12 * a) - 2;
		// Gregorian:
		//0:sun, 1:Mon, 2:Tue...etc
		return (Day + y + (y / 4) - (y / 100) + (y / 400) + ((31 * m)
			/ 12)) % 7;
	}
	short DayOfWeekOrder(stDate Date)
	{
		return DayOfWeekOrder(Date.Day, Date.Month, Date.Year);
	}

	string DayShortName(short DayOfWeekOrder)
	{
		string arrDayNames[] = {
		"Sun","Mon","Tue","Wed","Thu","Fri","Sat" };
		return arrDayNames[DayOfWeekOrder];
	}
	string MonthShortName(short MonthOrder)
	{
		string arr[] = { "Jan","Feb","Mar","Avr","May","Jun","Jul","Aug","Sep","Oct","Nov","Dec" };
		return arr[MonthOrder - 1];
	}
	void PrintHeader(string Month)
	{
		cout << "\n  _______________" + Month + "________________\n\n";
		cout << setw(5) << "Sun" << setw(5) << "Mon" << setw(5) << "Tue" << setw(5) << "Wed" << setw(5) << "Thu"
			<< setw(5) << "Fri" << setw(5) << "Sat" << endl;
	}
	void PrintMonthCalendar(short year, short month)
	{
		short DayOfWeek = DayOfWeekOrder(1, month, year);
		short NumberOfDays = NumberOfDaysInAMonth(month, year);
		short Counter = 1;
		PrintHeader(MonthShortName(month));

		for (size_t i = 0; i < 35; i++)
		{
			if (i != 0 && i % 7 == 0)
				cout << endl;
			if (i >= DayOfWeek && i < NumberOfDays + DayOfWeek)
			{
				cout << setw(5) << Counter;
				Counter++;
			}
			else
			{
				cout << setw(5) << " ";
			}
		}

		cout << "\n  __________________________________\n\n";

	}
	short TotalsDayFromBeginningOfYear(short year, short month, short day)
	{
		short Total = 0;
		for (size_t i = 1; i < month; i++)
		{
			Total += NumberOfDaysInAMonth(i,year);
		}
		Total += day;
		return Total;
	}
	bool IsDate1Afeter(stDate Date1, stDate Date2)
	{
		if (Date1.Year > Date2.Year)
			return true;
		else
		{
			if (Date1.Year == Date2.Year)
			{
				if (Date1.Month > Date2.Month)
					return true;
				else
				{
					if (Date1.Month == Date2.Month)
					{
						if (Date1.Day > Date2.Day)
							return true;
					}

				}
			}
		}
		return false;
	}
	bool IsDate1EqualDate2(stDate Date1, stDate Date2)
	{
		return (Date1.Year == Date2.Year) ? ((Date1.Month ==
			Date2.Month) ? ((Date1.Day == Date2.Day) ? true : false)
			: false) : false;
	}
	void SwapDates(stDate& Date1, stDate& Date2)
	{
		stDate TempDate;
		TempDate.Year = Date1.Year;
		TempDate.Month = Date1.Month;
		TempDate.Day = Date1.Day;
		Date1.Year = Date2.Year;
		Date1.Month = Date2.Month;
		Date1.Day = Date2.Day;
		Date2.Year = TempDate.Year;
		Date2.Month = TempDate.Month;
		Date2.Day = TempDate.Day;
	}
	short DifferenceBetweenTwoDates(stDate Date1, stDate Date2, bool IncludeEndDay )
	{

			short Counter = 0;
			short swapflag = 1;
			if (IsDate1AfterDate2(Date1, Date2))
			{
				SwapDates(Date1, Date2);
				swapflag = -1;
			}

			for (size_t year = Date1.Year + 1; year < Date2.Year; year++)
			{
				Counter += NumberOfDays(year);
			}
			if (Date1.Year != Date2.Year)
			{
				Counter += NumberOfDays(Date1.Year) - TotalsDayFromBeginningOfYear(Date1.Year, Date1.Month, Date1.Day);
				Counter += TotalsDayFromBeginningOfYear(Date2.Year, Date2.Month, Date2.Day);
			}
			else
			{
				Counter += TotalsDayFromBeginningOfYear(Date2.Year, Date2.Month, Date2.Day) -
					TotalsDayFromBeginningOfYear(Date1.Year, Date1.Month, Date1.Day);
			}
	
			return  IncludeEndDay ? (++Counter) * swapflag : Counter * swapflag;
	

	}
	stDate GetSystemDate()
	{
		stDate Date;
		time_t t = time(0);
		tm* now = localtime(&t);
		Date.Year = now->tm_year + 1900;
		Date.Month = now->tm_mon + 1;
		Date.Day = now->tm_mday;
		return Date;
	}
	stDate IncreaseDateByOneDay(stDate Date)
	{
		if (IsLastDayInMonth(Date))
		{
			if (IsLastMonthInYear(Date.Month))
			{
				Date.Month = 1;
				Date.Day = 1;
				Date.Year++;
			}
			else
			{
				Date.Day = 1;
				Date.Month++;
			}
		}
		else
		{
			Date.Day++;
		}
		return Date;
	}
	stDate IncreasDateByXDays(stDate Date, short NumDays)
	{
		for (size_t i = 0; i < NumDays; i++)
		{
			Date = Datelib::IncreaseDateByOneDay(Date);
		}
		return Date;
	}
	stDate IncreasDateByOneWeek(stDate Date)
	{

		return IncreasDateByXDays(Date, 7);
	}
	stDate IncreasDateByXWeek(stDate Date, short NumWeek)
	{

		for (size_t i = 0; i < NumWeek; i++)
		{
			Date = IncreasDateByOneWeek(Date);
		}

		return Date;
	}
	stDate IncreasDateByOneMonth(stDate Date)
	{
		if (Date.Month == 12)
		{
			Date.Month = 1;
			Date.Year++;
		}
		else
		{
			Date.Month++;
		}
		//last check day in date should not exceed max days in thecurrent month
			// example if date is 31/1/2022 increasing one month should not be 31 / 2 / 2022, it should
			// be 28/2/2022
		short NumberOfDaysInCurrentMonth = Datelib::NumberOfDaysInAMonth(Date.Month, Date.Year);
		if (Date.Day > NumberOfDaysInCurrentMonth)
		{
			Date.Day = NumberOfDaysInCurrentMonth;
		}
		return Date;
	}
	stDate IncreasDateByXMonth(stDate Date, short NumMonth)
	{

		for (size_t i = 0; i < NumMonth; i++)
		{
			Date = IncreasDateByOneMonth(Date);
		}

		return Date;
	}
	stDate IncreasDateByOneYear(stDate Date)
	{
		return IncreasDateByXMonth(Date, 12);
	}
	stDate IncreasDateByXYear(stDate Date, short NumYear)
	{

		for (size_t i = 0; i < NumYear; i++)
		{
			Date = IncreasDateByOneYear(Date);
		}

		return Date;
	}
	stDate IncreasDateByXYearFaster(stDate Date, short NumYear)
	{

		Date.Year += NumYear;

		return Date;
	}
	stDate IncreasDateByOneDecad(stDate Date)
	{
		return IncreasDateByXYear(Date, 10);
	}
	stDate IncreasDateByXDecad(stDate Date, short NumDecad)
	{

		for (size_t i = 0; i < NumDecad; i++)
		{
			Date = IncreasDateByOneDecad(Date);
		}

		return Date;
	}
	stDate IncreasDateByXDecadFaster(stDate Date, short NumDecad)
	{

		Date.Year += NumDecad * 10;
		return Date;
	}
	stDate IncreasDateByOneCentury(stDate Date)
	{

		Date.Year += 100;
		return Date;
	}
	stDate DecreaseDateByOneDay(stDate Date)
	{
		if (Date.Day == 1)
		{
			if (Date.Month == 1)
			{
				Date.Month = 12;
				Date.Day = 31;
				Date.Year--;
			}
			else
			{
				Date.Month--;
				Date.Day = Datelib::NumberOfDaysInAMonth(Date.Month, Date.Year);
			}
		}
		else
		{
			Date.Day--;
		}
		return Date;
	}

	stDate DecreaseDateByXDays(stDate Date, short NumDays)
	{
		for (size_t i = 0; i < NumDays; i++)
		{
			Date = Datelib::DecreaseDateByOneDay(Date);
		}
		return Date;
	}
	stDate DecreaseDateByOneWeek(stDate Date)
	{

		return DecreaseDateByXDays(Date, 7);
	}
	stDate DecreaseDateByXWeek(stDate Date, short NumWeek)
	{

		for (size_t i = 0; i < NumWeek; i++)
		{
			Date = DecreaseDateByOneWeek(Date);
		}

		return Date;
	}
	stDate DecreaseDateByOneMonth(stDate Date)
	{
		if (Date.Month == 1)
		{
			Date.Month = 12;
			Date.Year--;
		}
		else
		{
			Date.Month--;
		}
		//last check day in date should not exceed max days in thecurrent month
			// example if date is 31/1/2022 Decreaseing one month should not be 31 / 2 / 2022, it should
			// be 28/2/2022
		short NumberOfDaysInCurrentMonth = Datelib::NumberOfDaysInAMonth(Date.Month, Date.Year);
		if (Date.Day > NumberOfDaysInCurrentMonth)
		{
			Date.Day = NumberOfDaysInCurrentMonth;
		}
		return Date;
	}
	stDate DecreaseDateByXMonth(stDate Date, short NumMonth)
	{

		for (size_t i = 0; i < NumMonth; i++)
		{
			Date = DecreaseDateByOneMonth(Date);
		}

		return Date;
	}
	stDate DecreaseDateByOneYear(stDate Date)
	{
		Date.Year--;
		return Date;
	}
	stDate DecreaseDateByXYear(stDate Date, short NumYear)
	{

		for (size_t i = 0; i < NumYear; i++)
		{
			Date = DecreaseDateByOneYear(Date);
		}

		return Date;
	}
	stDate DecreaseDateByXYearFaster(stDate Date, short NumYear)
	{
		Date.Year -= NumYear;
		return Date;
	}
	stDate DecreaseDateByOneDecad(stDate Date)
	{
		return DecreaseDateByXYear(Date, 10);
	}
	stDate DecreaseDateByXDecad(stDate Date, short NumDecad)
	{

		for (size_t i = 0; i < NumDecad; i++)
		{
			Date = DecreaseDateByOneDecad(Date);
		}

		return Date;
	}
	stDate DecreaseDateByXDecadFaster(stDate Date, short NumDecad)
	{

		Date.Year -= NumDecad * 10;
		return Date;
	}
	stDate DecreaseDateByOneCentury(stDate Date)
	{

		Date.Year += 100;
		return Date;
	}
	void PrintDate(stDate Date)
	{
		cout << Datelib::DayShortName(Datelib::DayOfWeekOrder(Date));
		cout << " , " << Date.Day << "/" << Date.Month << "/" << Date.Year;
	}

	bool IsEndOfWeek(stDate Date)
	{
		return (Datelib::DayOfWeekOrder(Date) == 6) ? true : false;
	}
	bool IsWeekEnd(stDate Date)
	{
		short DayIndex = Datelib::DayOfWeekOrder(Date);
		return (DayIndex == 5 || DayIndex == 6);
	}
	bool IsBusinessDay(stDate Date)
	{
		return !IsWeekEnd(Date);
	}
	short DaysUntilTheEndOfWeek(stDate Date)
	{
		return 6 - Datelib::DayOfWeekOrder(Date);
	}
	short DaysUntilTheEndOfMonth(stDate Date)
	{
		return Datelib::NumberOfDaysInAMonth(Date.Month, Date.Year) - Date.Day + 1;
	}
	short DaysUntilTheEndOfYear(stDate Date)
	{
		return Datelib::NumberOfDays(Date.Year) -
			Datelib::TotalsDayFromBeginningOfYear(Date.Year, Date.Month, Date.Day) + 1;
	}
	short CalculateVacationDays(stDate StartDate, stDate EndDate)
	{
		short VacationDays = 0;
		while (!Datelib::IsDate1EqualDate2(StartDate, EndDate))
		{
			if (Datelib::IsBusinessDay(StartDate))
				VacationDays++;
			StartDate = Datelib::IncreaseDateByOneDay(StartDate);
		}
		return VacationDays;
	}
	stDate CalculateVacationReturnDate(stDate DateFrom, short VacDays)
	{

		while (VacDays)
		{
			if (Datelib::IsBusinessDay(DateFrom))
				VacDays--;
			DateFrom = Datelib::IncreaseDateByOneDay(DateFrom);
		}
		return DateFrom;
	}
	bool IsDate1BeforeDate2(stDate Date1, stDate Date2)
	{
		return !(Datelib::IsDate1AfterDate2(Date1, Date2) || Datelib::IsDate1EqualDate2(Date1, Date2));
	}
	enDateCompare Compare2Dates(stDate Date1, stDate Date2)
	{
		if (Datelib::IsDate1EqualDate2(Date1, Date2))
			return enDateCompare::Equal;

		if (Datelib::IsDate1AfterDate2(Date1, Date2))
			return enDateCompare::After;

		return enDateCompare::Before;
	}

	bool IsOverLapDates(stPeriod Period1, stPeriod Period2)
	{

		if (Datelib::Compare2Dates(Period1.DateTo, Period2.DateFrom) == enDateCompare::Before ||
			Datelib::Compare2Dates(Period1.DateFrom, Period2.DateTo) == enDateCompare::After)
			return false;
		return true;
	}
	stPeriod ReadFullPeriod()
	{
		stPeriod Period;
		cout << "\nDate From :";
		Period.DateFrom = Datelib::ReadFullDate();
		cout << "\nDate To :";
		Period.DateTo = Datelib::ReadFullDate();
		return Period;
	}
	short PeriodLength(stPeriod Period, bool IncludeEndDay)
	{
		return Datelib::DifferenceBetweenTwoDates(Period.DateFrom, Period.DateTo, IncludeEndDay);
	}
	bool IsDateWithinPeriod(stPeriod Period, stDate Date)
	{
		return !(Datelib::IsDate1BeforeDate2(Date, Period.DateFrom) ||
			Datelib::IsDate1BeforeDate2(Period.DateTo, Date));
	}
	short CountOverlapDays(stPeriod Period1, stPeriod Period2)
	{
		if (Datelib::IsOverLapDates(Period1, Period2))
		{
			if (Datelib::IsDateWithinPeriod(Period1, Period2.DateFrom))
			{
				if (Datelib::IsDateWithinPeriod(Period1, Period2.DateTo))
					return Datelib::DifferenceBetweenTwoDates(Period2.DateFrom, Period2.DateTo, true);

				return Datelib::DifferenceBetweenTwoDates(Period2.DateFrom, Period1.DateTo, true);
			}
			else
			{
				if (Datelib::IsDateWithinPeriod(Period1, Period2.DateTo))
					return Datelib::DifferenceBetweenTwoDates(Period1.DateFrom, Period2.DateTo, true);
			}
			return Datelib::DifferenceBetweenTwoDates(Period1.DateFrom, Period1.DateTo, true);
		}

		return 0;
	}
	short CountOverlapDays2(stPeriod Period1, stPeriod Period2)
	{
		if (Datelib::IsOverLapDates(Period1, Period2))
		{
			stDate Start = Datelib::IsDate1BeforeDate2(Period1.DateFrom, Period2.DateFrom) ? Period2.DateFrom : Period1.DateFrom;
			stDate End = Datelib::IsDate1BeforeDate2(Period1.DateTo, Period2.DateTo) ? Period1.DateTo : Period2.DateTo;
			return Datelib::DifferenceBetweenTwoDates(Start, End, true);
		}
		return 0;
	}
	bool IsValidDay(stDate Date)
	{

		return Datelib::NumberOfDaysInAMonth(Date.Month, Date.Year) >= Date.Day && Date.Day >= 1;
	}
	bool IsValidMonth(stDate Date)
	{
		return Date.Month >= 1 && Date.Month <= 12;
	}
	bool IsValidDate(stDate Date)
	{
		return (IsValidDay(Date) && IsValidMonth(Date));
	}



}