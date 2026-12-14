#pragma once
#include <iostream>
#include <cmath>
#include <iomanip>
#include <algorithm>

//Create Base class "AbstractMember" include 4 properties "memberID", "name", "email", "borrowedResourcesCount" and 2 Virtual interface "getMaxBorrowLimit" and "getFineMultiplier"
class AbstractMember {
	private:
		std::string memberID;
		std::string name;
		std::string email;
		int borrowedResourcesCount;
	
	public:
		//Create Constructor
		AbstractMember(const std::string& memberID,
					   const std::string& name,
					   const std::string& email);
		virtual ~AbstractMember() = default;

		//Getters (needed for ReservationQueue and ConsoleUI)
		std::string getMemberID() const;
		std::string getName() const;
		std::string getEmail() const;
		int getBorrowedResourcesCount() const;

		//Update borrowed resources
		bool canBorrow() const;
		void increaseBorrowed();
		void decreaseBorrowed();

		//Create Virtual interface
		virtual int getMaxBorrowLimit() const = 0;
		virtual double getFineMultiplier() const = 0;
		virtual int getLoanPeriodDays() const = 0;
		virtual std::string getMemberType() const = 0;
};