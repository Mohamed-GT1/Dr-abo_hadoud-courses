#pragma once
#pragma warning (disable :4996)
#include<iostream>
#include<string>
#include<iomanip>
#include"MyLib.h"
#include"clsString.h"
#include<vector>
using namespace std;

class Date
{
private:
	
		int year;
		int month;
		int day;

	public:
		Date() {
			*this = GetSystemDate();
			
		}

		Date(string date) {
			vector<string> part = clsString::SplitString(date, "/");
			day = stoi(part[0]);
			month = stoi(part[1]);
			year = stoi(part[2]);
		}
		Date(int day, int month, int year) {
			this->day = day;
			this->month = month;
			this->year = year;
		}
		Date(int dayOrderInYear, int year) {
			*this = GetDateFromOrderOfDayInYear(dayOrderInYear,year);
		
		}
	enum CompareResult { Before = -1, Equal = 0, After = 1 };

	//struct Period {
	
		//Date startDate;
		//Date endDate;
		
	

	static string GetCurrentDateString() {
		return GetDateString(GetSystemDate());
	}

	static string GetCurrentTimeString() {
		time_t now = time(0);
		tm* local = localtime(&now);
		string timeString = to_string(local->tm_hour) + ":" + to_string(local->tm_min) + ":" + to_string(local->tm_sec);

		return timeString;
	}

	static string GetCurrentDateAndTimeString() {
		

		string currentDateAndTime = "";

		currentDateAndTime += GetCurrentDateString() + " - " + GetCurrentTimeString();

		return currentDateAndTime;
		
	}

	static bool IsLeapYear(int year) {

		return (year % 400 == 0 || (year % 4 == 0 && year % 100 != 0));
	}

	bool IsLeapYear() {
		return IsLeapYear(year);
	}

	static int CountDaysInMonth(int month, int year) {

		if (month < 1 || month > 12)
			return 0;

		int numberOfDaysInMonth[12] = { 31,28,31,30,31,30,31,31,30,31,30,31 };

		return (month == 2) ? (IsLeapYear(year) ? 29 : 28) : numberOfDaysInMonth[month - 1];

	}
	int CountDaysInMonth() {
		return CountDaysInMonth(month, year);
	}

	static string GetDateString(Date date) {

		string datestring = "";

		datestring = to_string(date.day) + "/" + to_string(date.month) + "/" + to_string(date.year);

		return datestring;

	}
	string GetDateString() {
		return GetDateString(*this);
	}

	static int GetDayOrder(int year, int month, int day) {

		int a = (14 - month) / 12;
		int y = year - a;
		int m = month + 12 * a - 2;

		int d = (day + y + (y / 4) - (y / 100) + (y / 400) + ((31 * m) / 12)) % 7;

		return d;
	}

	static int GetDayOrder(Date date) {

		return GetDayOrder(date.year, date.month, date.day);

	}

	int GetDayOrder() {
		return GetDayOrder(*this);
	}



	static string GetDayName(int dayorder) {

		if (dayorder < 0 || dayorder > 6)
			return "error";

		string daysOfWeek[] = { "sun","mon","tue","wed","thu","fri","sat" };

		return daysOfWeek[dayorder];
	}

	string GetDayName() {
		return GetDayName(GetDayOrder(*this));
	}

	static string GetMonthName(int monthIndex) {

		if (monthIndex < 1 || monthIndex > 12)
			return "error";

		string monthNames[] = { "Jan","Feb", "Mar","Apr","May","Jun","Jul","Aug","Sep","Oct","Nov","Dec" };
		return monthNames[monthIndex - 1];
	}

	string GetMonthName() {
		return GetMonthName(month);
	}


	static void PrintMonthCalender(int year, int monthIndex) {

		string month = GetMonthName(monthIndex);

		string daysOfWeek[] = { "sun","mon","tue","wed","thu","fri","sat" };
		int dayOrderOfDayOne = GetDayOrder(year, monthIndex, 1);
		int numOfDaysInMonth = CountDaysInMonth(monthIndex, year);

		cout << "===============" << month << "=====================\n";
		cout << left << setw(6) << daysOfWeek[0] << setw(6) << daysOfWeek[1] << setw(6) << daysOfWeek[2] << setw(6) << daysOfWeek[3] << setw(6) << daysOfWeek[4]
			<< setw(6) << daysOfWeek[5] << setw(6) << daysOfWeek[6] << endl;



		int i = 0;

		for (; i < dayOrderOfDayOne; i++)
			cout << left << setw(6) << "";

		for (int j = 1; j <= numOfDaysInMonth; j++) {


			cout << left << setw(6) << j;



			if (++i == 7 || j == numOfDaysInMonth) {
				i = 0;
				cout << endl;
			}

		}



		cout << "=======================================\n";

	}

	void PrintMonthCalender() {
		return PrintMonthCalender(year, month);
	}


	static void PrintYearCalender(int year) {

		cout << "=======================================\n";
		cout << "\t   calender - " << year;
		cout << "\n=======================================\n";



		cout << "\n";
		for (int i = 1; i <= 12; i++) {
			PrintMonthCalender(year, i);
			cout << "\n";
		}


	}
	void PrintYearCalender() {
		return PrintYearCalender(year);
	}


	static int CountDaysFromBeginningOfYear(int day, int month, int year) {

		int sum = 0;
		/*if (month == 1)
			return day;*/


		for (int i = 1; i < month; i++) {

			sum += CountDaysInMonth(i, year);
		}
		sum += day;

		return sum;



	}
	int CountDaysFromBeginningOfYear() {
		return CountDaysFromBeginningOfYear(day, month, year);
	}

	static Date GetDateFromOrderOfDayInYear(int dayOrder, int year) {
		Date date;
		short RemainingDays = dayOrder;
		short MonthDays = 0;
		date.year = year;
		date.month = 1;
		while (true)
		{
			MonthDays = CountDaysInMonth(date.month, year);
			if (RemainingDays > MonthDays)
			{
				RemainingDays -= MonthDays;
				date.month++;
			}
			else
			{
				date.day = RemainingDays;
				break;
			}
		}
		return date;

	}

	

	static Date AddDaysToDate(Date date, int daysToAdd) {

		int dayOrder = CountDaysFromBeginningOfYear(date.day, date.month, date.year);
		int remainingDays = daysToAdd + dayOrder;
		date.month = 1;
		int daysInMonth = CountDaysInMonth(date.month, date.year);

		while (remainingDays > daysInMonth) {
			remainingDays -= daysInMonth;
			date.month++;
			if (date.month == 13) {
				date.month = 1;
				date.year++;
			}
			daysInMonth = CountDaysInMonth(date.month, date.year);
		}

		date.day = remainingDays;

		return date;
	}

	void AddDaysToDate(int daysToAdd) {

		 *this = AddDaysToDate(*this, daysToAdd);
	}

	static Date ReadDate() {

		Date date;
		date.day = MyLib::ReadNumber("enter the day : ");
		date.month = MyLib::ReadNumber("enter the month : ");
		date.year = MyLib::ReadNumber("enter the year : ");

		return date;
	}

	static bool IsDateBetween(Date date, Date dateBegin, Date dateEnd) {

		if (IsDate1EqualDate2(date, dateBegin) || IsDate1EqualDate2(date, dateEnd))
			return true;

		if (IsDate1BeforeDate2(dateEnd, dateBegin)) {
			SwapDates(dateBegin, dateEnd);
		}

		return (Date::IsDate1BeforeDate2(date, dateEnd) && Date::IsDate1AfterDate2(date, dateBegin));
	}

	static bool IsDate1BeforeDate2(Date date1, Date date2) {

		if (date1.year != date2.year)
			return date1.year < date2.year;

		if (date1.month != date2.month)
			return date1.month < date2.month;

		return date1.day < date2.day;


	}
	bool IsDate1BeforeDate2(Date date2) {
		return IsDate1BeforeDate2(*this, date2);
	}

	static bool IsDate1EqualDate2(Date date1, Date date2) {


		return (date1.year == date2.year && date1.month == date2.month && date1.day == date2.day);

	}
	bool IsDate1EqualDate2(Date date2) {
		return IsDate1EqualDate2(*this, date2);
	}


	static void PrintDate(Date date) {

		cout << GetDateString(date)<< endl;

	}
	void PrintDate() {
		return PrintDate(*this);
	}


	static bool IsLastMonthInYear(Date date) {

		return date.month == 12;
	}
	bool IsLastMonthInYear() {
		return IsLastMonthInYear(*this);
	}

	static bool IsLastDayInMonth(Date date) {

		return date.day == CountDaysInMonth(date.month, date.year);


	}
	bool IsLastDayInMonth() {
		return IsLastDayInMonth(*this);
	}


	static Date IncreaseDateByOneDay(Date date) {

		//this is the better approach 
		/*if (IsLastDayInMonth(date) && IsLastMonthInYear(date))
		{
			date.day = 1;
			date.month=1;
			date.year++;
			return date;
		}

		if (IsLastDayInMonth(date))
		{
			date.day = 1;
			date.month++;
			return date;
		}

		date.day++;
		return date;*/


		if (IsLastDayInMonth(date)) {
			if (IsLastMonthInYear(date)) {
				date.day = 1;
				date.month = 1;
				date.year++;

			}
			else {
				date.day = 1;
				date.month++;
			}



		}
		else {
			date.day++;

		}

		return date;

	}

	void IncreaseDateByOneDay() {
		*this = IncreaseDateByOneDay(*this);
	}

	static int GetDateDifferenceInDays(Date date1, Date date2, bool includeEndDay = false) {


		if (IsDate1BeforeDate2(date2, date1))
			return -GetDateDifferenceInDays(date2, date1, includeEndDay);

		int dayOrder1 = CountDaysFromBeginningOfYear(date1.day, date1.month, date1.year);
		int dayOrder2 = CountDaysFromBeginningOfYear(date2.day, date2.month, date2.year);
		int diff;

		diff = dayOrder2 - dayOrder1;



		while (date1.year < date2.year) {
			diff = (IsLeapYear(date1.year)) ? diff + 366 : diff + 365;
			date1.year++;
		}


		if (includeEndDay)
			return diff + 1;
		else
			return diff




			//the above code simplfy this way better 
			/*int dayOrder1 = CountDaysFromBeginningOfYear(date1.day, date1.month, date1.year);
			int dayOrder2 = CountDaysFromBeginningOfYear(date2.day, date2.month, date2.year);
			int diff;

				diff = dayOrder2 - dayOrder1;
				if (date1.year < date2.year)
				{
					if (includeEndDay)
						diff++;
				}
				else if(date1.year > date2.year) {
					if (includeEndDay)
						(diff)--;
				}

			while (date1.year < date2.year) {
				diff = (IsLeapYear(date1.year)) ? diff+366 : diff+365;
				date1.year++;
			}

			while (date1.year > date2.year) {
				diff = (IsLeapYear(date1.year-1)) ? diff - 366 : diff - 365;
				date1.year--;
			}

				return (diff)*/;


	}

	int GetDateDifferenceInDays(Date date2) {
		return GetDateDifferenceInDays(*this, date2);
	}

	static Date GetSystemDate() {

		time_t t = time(0);

		tm now;

		localtime_s(&now, &t);

		Date date(0,0,0);

		date.year = now.tm_year + 1900;
		date.month = now.tm_mon + 1;
		date.day = now.tm_mday;

		return date;


	}

	void SetToSystemDate() {
		*this = Date::GetSystemDate();
	}

	static int GetAgeInDays(Date birthdate) {

		Date currentDate = GetSystemDate();


		return GetDateDifferenceInDays(birthdate, currentDate);

	}
	


	static void SwapDates(Date& date1, Date& date2) {
		Date datetemp = date1;
		date1 = date2;
		date2 = datetemp;

	}

	static int GetDateDifferenceInDays2(Date date1, Date date2, bool includeEndDay = false) {

		int days = 0;
		bool swapped = false;

		if (IsDate1BeforeDate2(date2, date1)) {
			swapped = true;
			SwapDates(date1, date2);
		}

		while (IsDate1BeforeDate2(date1, date2)) {
			date1 = IncreaseDateByOneDay(date1);
			days++;
		}

		if (swapped)
			return (includeEndDay) ? ((days * -1) - 1) : days * -1;

		return (includeEndDay) ? ++days : days;


	}

	int GetDateDifferenceInDays2(Date date2) {
		return GetDateDifferenceInDays2(*this, date2);
	}

	static Date IncreaseDateByXDays(Date date, int daysToAdd) {

		for (int i = 1; i <= daysToAdd; i++) {
			date = IncreaseDateByOneDay(date);
		}
		return date;
	}

	void IncreaseDateByXDays(int days) {
		*this = IncreaseDateByXDays(*this, days);
	}

	static Date IncreaseDateByOneWeek(Date date) {

		return IncreaseDateByXDays(date, 7);
	}

	void IncreaseDateByOneWeek() {
		*this = IncreaseDateByOneWeek(*this);
	}

	static Date IncreaseDateByXWeeks(Date date, int weeksToAdd) {

		for (int i = 1; i <= weeksToAdd; i++) {
			date = IncreaseDateByOneWeek(date);
		}
		return date;

	}
	void IncreaseDateByXWeeks(int weeksToAdd) {
		*this = IncreaseDateByXWeeks(*this,weeksToAdd);
	}
	static Date IncreaseDateByOneMonth(Date date) {
		//appearntlly not standard so shouldnt be used
		/*int numberOfDays = CountDaysInMonth(date.month,date.year);
		date = IncreaseDateByXDays(date, numberOfDays);*/

		if (date.month == 12) {
			date.month = 1;
			date.year++;
		}
		else {
			date.month++;
		}
		int maxDays = CountDaysInMonth(date.month, date.year);
		if (date.day > maxDays)
			date.day = maxDays;



		return date;

	}
	void IncreaseDateByOneMonth() {
		*this = IncreaseDateByOneMonth(*this);
	}

	static Date IncreaseDateByXMonths(Date date, int monthsToAdd) {

		for (int i = 1; i <= monthsToAdd; i++) {
			date = IncreaseDateByOneMonth(date);
		}
		return date;
	}

	void IncreaseDateByXMonths(int monthstoadd) {
		*this = IncreaseDateByXMonths(*this, monthstoadd);
	}

	static Date IncreaseDateByOneYear(Date date) {

		//return IncreaseDateByXMonths(date, 12);


		// below is the standard way and should be used , the above is for the assignment
		date.year++;

		int maxDays = CountDaysInMonth(date.month, date.year);

		if (date.day > maxDays)
			date.day = maxDays;

		return date;


	}

	void IncreaseDateByOneYear() {
		*this = IncreaseDateByOneYear(*this);
	}

	static Date IncreaseDateByXYears(Date date, int yearsToAdd) {

		for (int i = 1; i <= yearsToAdd; i++) {
			date = IncreaseDateByOneYear(date);
		}
		return date;
	}

	void IncreaseDateByXYears(int years) {
		*this = IncreaseDateByXYears(*this,years);
	}

	static Date IncreaseDateByXYearsFast(Date date, int yearsToAdd) {

		date.year += yearsToAdd;

		int maxDays = CountDaysInMonth(date.month, date.year);

		if (date.day > maxDays)
			date.day = maxDays;

		return date;
	}

	void IncreaseDateByXYearsFast(int years) {
		*this = IncreaseDateByXYearsFast(*this,years);
	}
	static Date IncreaseDateByOneDecade(Date date) {

		//date = IncreaseDateByXYears(date,10);


		//the correct way and fast way , the above also works when increasebyxyears works correctly
		date.year += 10;
		int maxDays = CountDaysInMonth(date.month, date.year);

		if (date.day > maxDays)
			date.day = maxDays;


		return date;
	}
	void IncreaseDateByOneDecade() {
		*this = IncreaseDateByOneDecade(*this);
	}

	static Date IncreaseDateByXDecades(Date date, int decadesToAdd) {

		for (int i = 1; i <= decadesToAdd; i++) {
			date = IncreaseDateByOneDecade(date);
		}

		return date;
	}
	void IncreaseDateByXDecades(int decades) {
		*this = IncreaseDateByXDecades(*this,decades);
	}
	static Date IncreaseDateByXDecadesFast(Date date, int decadesToAdd) {

		date.year += (decadesToAdd * 10);


		int maxDays = CountDaysInMonth(date.month, date.year);

		if (date.day > maxDays)
			date.day = maxDays;
		return date;
	}

	void IncreaseDateByXDecadesFast(int decades) {
		*this = IncreaseDateByXDecadesFast(*this, decades);
	}

	static Date IncreaseDateByOneCentury(Date date) {

		date.year += 100;

		int maxDays = CountDaysInMonth(date.month, date.year);

		if (date.day > maxDays)
			date.day = maxDays;
		return date;

	}
	void IncreaseDateByOneCentury() {
		*this = IncreaseDateByOneCentury(*this);
	}

	static Date IncreaseDateByOneMillennium(Date date) {

		date.year += 1000;

		int maxDays = CountDaysInMonth(date.month, date.year);

		if (date.day > maxDays)
			date.day = maxDays;
		return date;

	}

	void IncreaseDateByOneMillennium() {
		*this = IncreaseDateByOneMillennium(*this);
	}

	static Date DecreaseDateByOneDay(Date date) {

		if (date.day == 1) {
			if (date.month == 1) {
				date.year--;
				date.month = 12;
				date.day = 31;
			}
			else {
				date.month--;
				date.day = CountDaysInMonth(date.month, date.year);
			}
		}
		else {
			date.day--;
		}

		return date;

	}
	void DecreaseDateByOneDay() {
		*this = DecreaseDateByOneDay(*this);
	}


	static Date DecreaseDateByXDays(Date date, int days) {
		for (int i = 1; i <= days; i++) {
			date = DecreaseDateByOneDay(date);
		}

		return date;

	}

	void DecreaseDateByXDays(int days) {
		*this = DecreaseDateByXDays(*this, days);
	}

	static Date DecreaseDateByOneWeek(Date date) {
		return DecreaseDateByXDays(date, 7);
	}
	void DecreaseDateByOneWeek() {
		*this = DecreaseDateByOneWeek(*this);
	}


	static Date DecreaseDateByXWeeks(Date date, int weeks) {
		for (int i = 1; i <= weeks; i++) {
			date = DecreaseDateByOneWeek(date);
		}
		return date;
	}

	void DecreaseDateByXWeeks(int weeks) {
		*this = DecreaseDateByXWeeks(*this, weeks);
	}

	static Date DecreaseDateByOneMonth(Date date) {

		if (date.month == 1) {
			date.month = 12;
			date.year--;
		}
		else {
			date.month--;
		}

		int maxDays = CountDaysInMonth(date.month, date.year);
		if (date.day > maxDays)
			date.day = maxDays;

		return date;

	}

	void DecreaseDateByOneMonth() {
		*this = DecreaseDateByOneMonth(*this);
	}

	static Date DecreaseDateByXMonths(Date date, int months) {

		for (int i = 1; i <= months; i++) {
			date = DecreaseDateByOneMonth(date);
		}
		return date;

	}

	void DecreaseDateByXMonths(int months) {
		*this = DecreaseDateByXMonths(*this, months);
	}


	static Date DecreaseDateByOneYear(Date date) {

		date.year--;

		int maxDays = CountDaysInMonth(date.month, date.year);
		if (date.day > maxDays)
			date.day = maxDays;

		return date;

	}

	void DecreaseDateByOneYear() {
		*this = DecreaseDateByOneYear(*this);
	}

	static Date DecreaseDateByXYears(Date date, int years) {
		for (int i = 1; i <= years; i++) {
			date = DecreaseDateByOneYear(date);
		}
		return date;

	}

	void DecreaseDateByXYears(int years) {
		*this = DecreaseDateByXYears(*this, years);
	}

	static Date DecreaseDateByXYearsFaster(Date date, int years) {
		date.year -= years;

		int maxDays = CountDaysInMonth(date.month, date.year);
		if (date.day > maxDays)
			date.day = maxDays;
		return date;

	}

	void DecreaseDateByXYearsFaster(int years) {
		*this = DecreaseDateByXYearsFaster(*this, years);
	}

	static Date DecreaseDateByOneDecade(Date date) {
		//return DecreaseDateByXYears(date, 10);

		date.year -= 10;

		int maxDays = CountDaysInMonth(date.month, date.year);
		if (date.day > maxDays)
			date.day = maxDays;

		return date;

	}

	void DecreaseDateByOneDecade() {
		*this = DecreaseDateByOneDecade(*this);
	}

	static Date DecreaseDateByXDecades(Date date, int decades) {

		for (int i = 1; i <= decades; i++) {
			date = DecreaseDateByOneDecade(date);
		}
		return date;

	}

	void DecreaseDateByXDecades(int decades) {
		*this = DecreaseDateByXDecades(*this, decades);
	}

	static Date DecreaseDateByXDecadesFaster(Date date, int decades) {

		date.year -= decades * 10;

		int maxDays = CountDaysInMonth(date.month, date.year);
		if (date.day > maxDays)
			date.day = maxDays;

		return date;

	}

	void DecreaseDateByXDecadesFaster(int decades) {
		*this = DecreaseDateByXDecadesFaster(*this, decades);
	}

	static Date DecreaseDateByOneCentury(Date date) {
		date.year -= 100;

		int maxDays = CountDaysInMonth(date.month, date.year);
		if (date.day > maxDays)
			date.day = maxDays;
		return date;

	}

	void DecreaseDateByOneCentury() {
		*this = DecreaseDateByOneCentury(*this);
	}

	static Date DecreaseDateByOneMillennium(Date date) {

		date.year -= 1000;

		int maxDays = CountDaysInMonth(date.month, date.year);
		if (date.day > maxDays)
			date.day = maxDays;

		return date;


	}

	void DecreaseDateByOneMillennium() {
		*this = DecreaseDateByOneMillennium(*this);
	}

	static bool IsEndOfWeek(Date date) {

		int dayOrderInWeek = GetDayOrder(date);

		return dayOrderInWeek == 6;


	}

	bool IsEndOfWeek() {
		return IsEndOfWeek(*this);
	}

	static bool IsWeekend(Date date) {
		int dayOrderInWeek = GetDayOrder(date);

		return (dayOrderInWeek == 5 || dayOrderInWeek == 6);
	}

	bool IsWeekend() {
		return IsWeekend(*this);
	}

	static bool IsBusinessDay(Date date) {

		/*int dayOrderInWeek = GetDayOrder(date);

		return (dayOrderInWeek < 5 && dayOrderInWeek >= 0);*/

		return !IsWeekend(date);

	}

	bool IsBusinessDay() {
		return IsBusinessDay(*this);
	}

	static int DaysUntilEndOfWeek(Date date) {

		int dayOrder = GetDayOrder(date);

		return 6 - dayOrder;
	}

	int DaysUntilEndOfWeek() {
		return DaysUntilEndOfWeek(*this);
	}

	static int DaysUntilEndOfMonth(Date date) {

		return CountDaysInMonth(date.month, date.year) - date.day;
	}

	int DaysUntilEndOfMonth() {
		return DaysUntilEndOfMonth(*this);
	}

	static int DaysUntilEndOfYear(Date date) {
		int dayOrderInYear = CountDaysFromBeginningOfYear(date.day, date.month, date.year);
		int daysInYear = (IsLeapYear(date.year)) ? 366 : 365;

		return daysInYear - dayOrderInYear;
	}

	int DaysUntilEndOfYear() {
		return DaysUntilEndOfYear(*this);
	}

	static int CalculateVacationDays(Date startDate, Date endDate) {

		int counter = 0;

		Date tempDate;
		tempDate = startDate;  //here we included the start date and excluded the end date , the standard is including both the 
		//start and end dates 

		while (IsDate1BeforeDate2(tempDate, endDate)) {

			if (!IsWeekend(tempDate)) {
				counter++;
			}
			tempDate = IncreaseDateByOneDay(tempDate);
		}

		return counter;


	}

	int CalculateVacationDays(Date endDate) {
		return CalculateVacationDays(*this, endDate);
	}

	static Date CalculateReturnDateFromVacation(Date startDate, int vacationDays) {

		Date tempDate = startDate;

		while (vacationDays > 0) {

			if (IsBusinessDay(tempDate))
				vacationDays--;

			tempDate = IncreaseDateByOneDay(tempDate);

		}

		//incase we ended on a weekend, we start on business day 
		while (IsWeekend(tempDate)) {
			tempDate = IncreaseDateByOneDay(tempDate);
		}

		return tempDate;


	}

	Date CalculateReturnDateFromVacation(int vacationDays) {
		return CalculateReturnDateFromVacation(*this, vacationDays);
	}

	static bool IsDate1AfterDate2(Date date1, Date date2) {

		return (!IsDate1BeforeDate2(date1, date2) && !IsDate1EqualDate2(date1, date2));
	}

	bool IsDate1AfterDate2(Date date2) {
		return IsDate1AfterDate2(*this, date2);
	}

	static CompareResult CompareDate1WithDate2(Date date1, Date date2) {

		if (IsDate1EqualDate2(date1, date2))
			return CompareResult::Equal;

		if (IsDate1BeforeDate2(date1, date2))
			return CompareResult::Before;


		return CompareResult::After;



	}

	CompareResult CompareDate1WithDate2(Date date2) {
		return CompareDate1WithDate2(*this, date2);
	}


	static bool IsValideDate(Date date) {

		if (date.day <= 0 || date.month <= 0 || date.year < 0)
			return false;

		if (date.month > 12)
			return false;

		if (date.day > CountDaysInMonth(date.month, date.year))
			return false;

		return true;


	}

	bool IsValideDate() {
		return IsValideDate(*this);
	}

	static Date StringToDate(string dateString) {
		Date date;
		string part = "";
		int pos = 0;
		vector<string> parts;

		while ((pos = dateString.find("/")) != string::npos) {
			part = dateString.substr(0, pos);
			dateString.erase(0, pos + 1);
			parts.push_back(part);
		}
		parts.push_back(dateString);

		date.day = std::stoi(parts[0]);
		date.month = std::stoi(parts[1]);
		date.year = std::stoi(parts[2]);

		return date;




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

	static string JoinString(const vector<string>& words, string separator) {
		string text;

		for (const string& word : words) {
			text += word + separator;
		}

		text.erase(text.size() - separator.size(), separator.size()); //for removing the last unneeded separator

		return text;


	}

	static string ReplaceWordInString(string text, string wordToReplace, string replacement) {

		int pos;
		while ((pos = text.find(wordToReplace)) != string::npos) {

			text.replace(pos, wordToReplace.size(), replacement);

		}
		return text;
	}

	static string FormatDate(Date date, string format = "dd/mm/yyyy") {

		string newFormattedDate = "";
		newFormattedDate = ReplaceWordInString(format, "dd", to_string(date.day));
		newFormattedDate = ReplaceWordInString(newFormattedDate, "mm", to_string(date.month));
		newFormattedDate = ReplaceWordInString(newFormattedDate, "yyyy", to_string(date.year));

		return newFormattedDate;





		//my first attempt , it works but not very good
		/*if (format == "dd/mm/yyyy")
			return to_string(date.day) + "/" + to_string(date.month) + "/" + to_string(date.year);

		if (format == "mm/dd/yyyy")
			return to_string(date.month) + "/" + to_string(date.day) + "/" + to_string(date.year);

		if(format == "yyyy/mm/dd")
			return to_string(date.year) + "/" + to_string(date.month) + "/" + to_string(date.day);

		if(format == "dd-mm-yyyy")
			return to_string(date.day) + "-" + to_string(date.month) + "-" + to_string(date.year);

		if(format == "mm-dd-yyyy")
			return to_string(date.month) + "-" + to_string(date.day) + "-" + to_string(date.year);
		if (format == "day,month,year")
		  return ("day : " + to_string(date.day) + ", month : " + to_string(date.month) + ", year : " + to_string(date.year));


		return "invalid format";*/

	}

	string FormatDate(string format = "dd/mm/yyyy") {
		return FormatDate(*this, format);
	}



};
