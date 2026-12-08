#pragma once
#include <string>
#include <vector>

class Student
{
private:
    std::string fullName;
    std::string studentId;
    std::string group;
    std::string email;
    std::vector<double> grades;
    double gpa;

    // Helper function to generate email
    void generateEmail();

public:
    Student();
    Student(const std::string& name, const std::string& id);
    Student(const std::string& name, const std::string& id, const std::string& group);

    // Setters
    void setFullName(const std::string& name);
    void setStudentId(const std::string& id);
    void setGroup(const std::string& group);
    void setEmail(const std::string& email);
    void addGrade(double grade);
    void setGrades(const std::vector<double>& newGrades);

    // Getters
    std::string getFullName() const;
    std::string getStudentId() const;
    std::string getGroup() const;
    std::string getEmail() const;
    std::vector<double> getGrades() const;

    // Calculations
    double calculateGPA();
    double getGPA() const;
    std::string getPerformanceLevel() const;

    // Grade management
    void clearGrades();
    int getGradeCount() const;
};
