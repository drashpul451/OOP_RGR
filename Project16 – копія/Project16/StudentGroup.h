#pragma once
#include "Student.h"
#include <vector>
#include <string>

class StudentGroup
{
private:
    std::string groupName;
    std::vector<Student> students;
    std::string dataFilePath;

public:
    StudentGroup();
    StudentGroup(const std::string& name);
    StudentGroup(const StudentGroup& other);
    StudentGroup& operator=(const StudentGroup& other);

    // File operations
    bool loadFromFile(const std::string& filePath);
    bool saveToFile(const std::string& filePath);
    bool loadFromBinaryFile(const std::string& filePath);
    bool saveToBinaryFile(const std::string& filePath);

    // Student management
    void addStudent(const Student& student);
    bool removeStudent(const std::string& studentId);
    bool removeStudentByIndex(int index);
    Student* findStudent(const std::string& studentId);

    // Getters
    std::string getGroupName() const;
    int getStudentCount() const;
    std::vector<Student>& getStudents();
    const std::vector<Student>& getStudents() const;

    // Statistics
    double getGroupAverageGPA() const;
    double getHighestGPA() const;
    double getLowestGPA() const;
    int getStudentsAboveThreshold(double threshold) const;
    int getFailingStudents() const;

    // Setters
    void setGroupName(const std::string& name);

    // Utility
    void clearAllStudents();
};
