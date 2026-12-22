#pragma once
#include <string>

struct stDate
{
    short Year;
    short Month;
    short Day;
};
struct stPeriod
{
    stDate DateFrom;
    stDate DateTo;
};
enum enDateCompare { Before = -1, Equal = 0, After = 1 };


namespace Datelib
{
    short ReadDay();
    short ReadMonth();
    short ReadYear();
    stDate ReadFullDate();
    stPeriod ReadFullPeriod();

    bool IsLeapYear(short Year);
    short NumberOfDays(short Year);
    short NumberOfDaysInAMonth(short Month, short Year);

    bool IsLastDayInMonth(stDate Date);
    bool IsLastMonthInYear(short Month);

    short DayOfWeekOrder(short Day, short Month, short Year);
    short DayOfWeekOrder(stDate Date);

    std::string DayShortName(short DayOfWeekOrder);
    std::string MonthShortName(short MonthOrder);

    void PrintHeader(std::string  Month);
    void PrintMonthCalendar(short Year, short Month);

    short TotalsDayFromBeginningOfYear(short Year, short Month, short Day);

    bool IsDate2LessThenDate1(stDate Date1, stDate Date2);
    bool IsDate1EqualDate2(stDate Date1, stDate Date2);
    void SwapDates(stDate& Date1, stDate& Date2);
    short DifferenceBetweenTwoDates(stDate Date1, stDate Date2, bool IncludeEndDay = false);
    stDate GetSystemDate();
    stDate IncreaseDateByOneDay(stDate Date);
	stDate IncreasDateByXDays(stDate Date, short NumDays);
	stDate IncreasDateByOneWeek(stDate Date);
	stDate IncreasDateByXWeek(stDate Date, short NumWeek);
	stDate IncreasDateByOneMonth(stDate Date);
	stDate IncreasDateByXMonth(stDate Date, short NumMonth);
	stDate IncreasDateByOneYear(stDate Date);
	stDate IncreasDateByXYear(stDate Date, short NumYear);
	stDate IncreasDateByXYearFaster(stDate Date, short NumYear);
	stDate IncreasDateByOneDecad(stDate Date);
    stDate IncreasDateByXDecad(stDate Date, short NumDecad);
    stDate IncreasDateByXDecadFaster(stDate Date, short NumDecad);
    stDate IncreasDateByOneCentury(stDate Date);

    stDate DecreaseDateByOneDay(stDate Date);
	stDate DecreaseDateByXDays(stDate Date, short NumDays);
	stDate DecreaseDateByOneWeek(stDate Date);
	stDate DecreaseDateByXWeek(stDate Date, short NumWeek);
	stDate DecreaseDateByOneMonth(stDate Date);
	stDate DecreaseDateByXMonth(stDate Date, short NumMonth);
	stDate DecreaseDateByOneYear(stDate Date);
	stDate DecreaseDateByXYear(stDate Date, short NumYear);
	stDate DecreaseDateByXYearFaster(stDate Date, short NumYear);
	stDate DecreaseDateByOneDecad(stDate Date);
	stDate DecreaseDateByXDecad(stDate Date, short NumDecad);
    stDate DecreaseDateByXDecadFaster(stDate Date, short NumDecad);
    stDate DecreaseDateByOneCentury(stDate Date);

    void PrintDate(stDate Date);
    bool IsEndOfWeek(stDate Date);
    bool IsWeekEnd(stDate Date);
    bool IsBusinessDay(stDate Date);
    short DaysUntilTheEndOfWeek(stDate Date);
    short DaysUntilTheEndOfMonth(stDate Date);
    short DaysUntilTheEndOfYear(stDate Date);

    short CalculateVacationDays(stDate StartDate, stDate EndDate);
    stDate CalculateVacationReturnDate(stDate DateFrom, short VacDays);
    bool IsDate1BeforeDate2(stDate Date1, stDate Date2);
    enDateCompare Compare2Dates(stDate Date1, stDate Date2);
    bool IsOverLapDates(stPeriod Period1, stPeriod Period2);
    short PeriodLength(stPeriod Period, bool IncludeEndDay = false);
    bool IsDateWithinPeriod(stPeriod Period, stDate Date);
    short CountOverlapDays(stPeriod Period1, stPeriod Period2);
    short CountOverlapDays2(stPeriod Period1, stPeriod Period2);
    bool IsValidDay(stDate Date);
    bool IsValidMonth(stDate Date);
    bool IsValidDate(stDate Date);


}
