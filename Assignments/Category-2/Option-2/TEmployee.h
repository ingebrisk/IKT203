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
// The names are stored once in a static array and returned by reference, so comparing departments
// during sorting does not create a new std::string on every comparison.
inline const std::string& DepartmentToString(EDepartment aDepartment) {
	static const std::string names[] = { "Finance", "HR", "IT", "Legal", "Marketing", "Operations", "Sales", "Unknown" };
	int index = static_cast<int>(aDepartment);
	if (index < 0 || index > static_cast<int>(EDepartment::Count)) {
		index = static_cast<int>(EDepartment::Count);	// "Unknown"
	}
	return names[index];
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
	const std::string& GetDepartmentName() const { return DepartmentToString(department); }
};
