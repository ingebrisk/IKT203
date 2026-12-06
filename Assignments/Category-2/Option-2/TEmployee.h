#pragma once
#include <string>

// Departments. "Count" is a helper used to pick a random department.
enum class EDepartment {
	Finance,
	HR,
	IT,
	Legal,
	Marketing,
	Operations,
	Sales,
	Count
};

// Returns the display name of a department. The org chart is sorted alphabetically by this name, not by the enum value.
inline std::string DepartmentToString(EDepartment aDepartment) {
	switch (aDepartment) {
	case EDepartment::Finance:    return "Finance";
	case EDepartment::HR:         return "HR";
	case EDepartment::IT:         return "IT";
	case EDepartment::Legal:      return "Legal";
	case EDepartment::Marketing:  return "Marketing";
	case EDepartment::Operations: return "Operations";
	case EDepartment::Sales:      return "Sales";
	default:                      return "Unknown";
	}
}

class TEmployee {
private:
	int employeeID;
	std::string firstName;
	std::string lastName;
	EDepartment department;

public:
	TEmployee(int aEmployeeID, const std::string& aFirstName, const std::string& aLastName, EDepartment aDepartment) {
		employeeID = aEmployeeID;
		firstName = aFirstName;
		lastName = aLastName;
		department = aDepartment;
	}

	int GetEmployeeID() const { return employeeID; }
	const std::string& GetFirstName() const { return firstName; }
	const std::string& GetLastName() const { return lastName; }
	EDepartment GetDepartment() const { return department; }
	std::string GetDepartmentName() const { return DepartmentToString(department); }
};
