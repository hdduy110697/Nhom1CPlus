#include <iostream>
#include <cmath>
#include <iomanip>
#include <algorithm>
#include "AbstractMember.h"

// ===================== AbstractMember =====================
AbstractMember::AbstractMember(const std::string& memberID,
							   const std::string& name,
							   const std::string& email)
	: memberID(memberID), name(name), email(email), borrowedResourcesCount(0) {}

std::string AbstractMember::getMemberID() const { return memberID; }
std::string AbstractMember::getName() const { return name; }
std::string AbstractMember::getEmail() const { return email; }
int AbstractMember::getBorrowedResourcesCount() const { return borrowedResourcesCount; }

bool AbstractMember::canBorrow() const {
	return borrowedResourcesCount < getMaxBorrowLimit();
}

void AbstractMember::increaseBorrowed() {
	if (canBorrow()) borrowedResourcesCount++;
}

void AbstractMember::decreaseBorrowed() {
	if (borrowedResourcesCount > 0) borrowedResourcesCount--;
}