#include "Student.h"
#include "Student.h"
#include <algorithm>
#include <numeric>
#include <cctype>
#include <sstream>

static std::string toLower(const std::string& str)
{
    std::string result = str;
    std::transform(result.begin(), result.end(), result.begin(), ::tolower);
    return result;
}

void Student::generateEmail()
{
    if (fullName.empty())
    {
        email = "";
        return;
    }

    // Extract last name and first name
    std::istringstream iss(fullName);
    std::string lastName, firstName;
    std::string word;

    std::vector<std::string> names;
    while (iss >> word)
    {
        names.push_back(word);
    }

    if (names.size() >= 2)
    {
        // Last word is assumed to be the last name
        lastName = names.back();
        firstName = names[0]; // First word is first name
    }
    else if (names.size() == 1)
    {
        firstName = names[0];
        lastName = "";
    }

    // Generate email: firstname.lastname@kpi.ua
    email = toLower(firstName);
    if (!lastName.empty())
    {
        email += "." + toLower(lastName);
    }
    email += "@kpi.ua";
}

Student::Student() : fullName(""), studentId(""), group(""), email(""), gpa(0.0)
{
}

Student::Student(const std::string& name, const std::string& id) 
    : fullName(name), studentId(id), group(""), gpa(0.0)
{
    generateEmail();
}

Student::Student(const std::string& name, const std::string& id, const std::string& group) 
    : fullName(name), studentId(id), group(group), gpa(0.0)
{
    generateEmail();
}

void Student::setFullName(const std::string& name)
{
    fullName = name;
    generateEmail();
}

void Student::setStudentId(const std::string& id)
{
    studentId = id;
}

void Student::setGroup(const std::string& grp)
{
    group = grp;
}

void Student::setEmail(const std::string& em)
{
    email = em;
}

void Student::addGrade(double grade)
{
    if (grade >= 0 && grade <= 100)
    {
        grades.push_back(grade);
        calculateGPA();
    }
}

void Student::setGrades(const std::vector<double>& newGrades)
{
    grades = newGrades;
    calculateGPA();
}

std::string Student::getFullName() const
{
    return fullName;
}

std::string Student::getStudentId() const
{
    return studentId;
}

std::string Student::getGroup() const
{
    return group;
}

std::string Student::getEmail() const
{
    return email;
}

std::vector<double> Student::getGrades() const
{
    return grades;
}

double Student::calculateGPA()
{
    if (grades.empty())
    {
        gpa = 0.0;
        return gpa;
    }

    double sum = std::accumulate(grades.begin(), grades.end(), 0.0);
    gpa = sum / grades.size();
    return gpa;
}

double Student::getGPA() const
{
    return gpa;
}

std::string Student::getPerformanceLevel() const
{
    if (gpa >= 90) return "Excellent (A)";
    if (gpa >= 80) return "Good (B)";
    if (gpa >= 70) return "Satisfactory (C)";
    if (gpa >= 60) return "Passing (D)";
    return "Failing (F)";
}

void Student::clearGrades()
{
    grades.clear();
    gpa = 0.0;
}

int Student::getGradeCount() const
{
    return static_cast<int>(grades.size());
}
