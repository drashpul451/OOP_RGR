#include "StudentGroup.h"
#include <fstream>
#include <sstream>
#include <algorithm>

StudentGroup::StudentGroup() : groupName(""), dataFilePath("")
{
}

StudentGroup::StudentGroup(const std::string& name) : groupName(name), dataFilePath("")
{
}

StudentGroup::StudentGroup(const StudentGroup& other) 
    : groupName(other.groupName), students(other.students), dataFilePath(other.dataFilePath)
{
}

StudentGroup& StudentGroup::operator=(const StudentGroup& other)
{
    if (this != &other)
    {
        groupName = other.groupName;
        students = other.students;
        dataFilePath = other.dataFilePath;
    }
    return *this;
}

bool StudentGroup::loadFromFile(const std::string& filePath)
{
    std::ifstream file(filePath);
    if (!file.is_open())
    {
        return false;
    }

    students.clear();
    std::string line;

    // Read group name from first line
    if (std::getline(file, line))
    {
        groupName = line;
    }

    // Read students
    while (std::getline(file, line))
    {
        if (line.empty()) continue;

        std::istringstream iss(line);
        std::string name, id, group, email, gradeStr;

        if (std::getline(iss, name, '|') && std::getline(iss, id, '|') && 
            std::getline(iss, group, '|') && std::getline(iss, email, '|'))
        {
            Student student(name, id, group);
            student.setEmail(email);

            // Parse grades
            std::string gradesLine;
            if (std::getline(iss, gradesLine))
            {
                std::istringstream gradesStream(gradesLine);
                double grade;
                while (gradesStream >> grade)
                {
                    student.addGrade(grade);
                }
            }

            students.push_back(student);
        }
    }

    file.close();
    dataFilePath = filePath;
    return true;
}

bool StudentGroup::saveToFile(const std::string& filePath)
{
    std::ofstream file(filePath);
    if (!file.is_open())
    {
        return false;
    }

    // Write group name
    file << groupName << std::endl;

    // Write each student
    for (const auto& student : students)
    {
        file << student.getFullName() << "|" << student.getStudentId() << "|" 
             << student.getGroup() << "|" << student.getEmail() << "|";

        const auto& grades = student.getGrades();
        for (size_t i = 0; i < grades.size(); ++i)
        {
            file << grades[i];
            if (i < grades.size() - 1) file << " ";
        }
        file << std::endl;
    }

    file.close();
    dataFilePath = filePath;
    return true;
}

void StudentGroup::addStudent(const Student& student)
{
    students.push_back(student);
}

bool StudentGroup::removeStudent(const std::string& studentId)
{
    auto it = std::find_if(students.begin(), students.end(),
        [&studentId](const Student& s) { return s.getStudentId() == studentId; });

    if (it != students.end())
    {
        students.erase(it);
        return true;
    }
    return false;
}

bool StudentGroup::removeStudentByIndex(int index)
{
    if (index >= 0 && index < static_cast<int>(students.size()))
    {
        students.erase(students.begin() + index);
        return true;
    }
    return false;
}

Student* StudentGroup::findStudent(const std::string& studentId)
{
    auto it = std::find_if(students.begin(), students.end(),
        [&studentId](Student& s) { return s.getStudentId() == studentId; });

    if (it != students.end())
    {
        return &(*it);
    }
    return nullptr;
}

std::string StudentGroup::getGroupName() const
{
    return groupName;
}

int StudentGroup::getStudentCount() const
{
    return static_cast<int>(students.size());
}

std::vector<Student>& StudentGroup::getStudents()
{
    return students;
}

const std::vector<Student>& StudentGroup::getStudents() const
{
    return students;
}

double StudentGroup::getGroupAverageGPA() const
{
    if (students.empty()) return 0.0;

    double sum = 0.0;
    for (const auto& student : students)
    {
        sum += student.getGPA();
    }
    return sum / students.size();
}

double StudentGroup::getHighestGPA() const
{
    if (students.empty()) return 0.0;

    double highest = students[0].getGPA();
    for (const auto& student : students)
    {
        if (student.getGPA() > highest)
            highest = student.getGPA();
    }
    return highest;
}

double StudentGroup::getLowestGPA() const
{
    if (students.empty()) return 0.0;

    double lowest = students[0].getGPA();
    for (const auto& student : students)
    {
        if (student.getGPA() < lowest)
            lowest = student.getGPA();
    }
    return lowest;
}

int StudentGroup::getStudentsAboveThreshold(double threshold) const
{
    int count = 0;
    for (const auto& student : students)
    {
        if (student.getGPA() >= threshold)
            count++;
    }
    return count;
}

int StudentGroup::getFailingStudents() const
{
    return getStudentsAboveThreshold(60) == getStudentCount() 
        ? 0 
        : getStudentCount() - getStudentsAboveThreshold(60);
}

void StudentGroup::setGroupName(const std::string& name)
{
    groupName = name;
}

void StudentGroup::clearAllStudents()
{
    students.clear();
}

bool StudentGroup::saveToBinaryFile(const std::string& filePath)
{
    std::ofstream file(filePath, std::ios::binary);
    if (!file.is_open())
    {
        return false;
    }

    // Write group name length and content
    size_t nameLen = groupName.length();
    file.write(reinterpret_cast<const char*>(&nameLen), sizeof(nameLen));
    file.write(groupName.c_str(), nameLen);

    // Write number of students
    size_t studentCount = students.size();
    file.write(reinterpret_cast<const char*>(&studentCount), sizeof(studentCount));

    // Write each student
    for (const auto& student : students)
    {
        // Write full name
        std::string fullName = student.getFullName();
        size_t len = fullName.length();
        file.write(reinterpret_cast<const char*>(&len), sizeof(len));
        file.write(fullName.c_str(), len);

        // Write student ID
        std::string studentId = student.getStudentId();
        len = studentId.length();
        file.write(reinterpret_cast<const char*>(&len), sizeof(len));
        file.write(studentId.c_str(), len);

        // Write group
        std::string group = student.getGroup();
        len = group.length();
        file.write(reinterpret_cast<const char*>(&len), sizeof(len));
        file.write(group.c_str(), len);

        // Write email
        std::string email = student.getEmail();
        len = email.length();
        file.write(reinterpret_cast<const char*>(&len), sizeof(len));
        file.write(email.c_str(), len);

        // Write grades
        const auto& grades = student.getGrades();
        size_t gradeCount = grades.size();
        file.write(reinterpret_cast<const char*>(&gradeCount), sizeof(gradeCount));
        for (const auto& grade : grades)
        {
            file.write(reinterpret_cast<const char*>(&grade), sizeof(grade));
        }
    }

    file.close();
    return true;
}

bool StudentGroup::loadFromBinaryFile(const std::string& filePath)
{
    std::ifstream file(filePath, std::ios::binary);
    if (!file.is_open())
    {
        return false;
    }

    students.clear();

    // Read group name
    size_t nameLen = 0;
    file.read(reinterpret_cast<char*>(&nameLen), sizeof(nameLen));
    if (nameLen > 1000)  // Sanity check
    {
        file.close();
        return false;
    }

    std::string groupNameTemp(nameLen, '\0');
    file.read(&groupNameTemp[0], nameLen);
    groupName = groupNameTemp;

    // Read number of students
    size_t studentCount = 0;
    file.read(reinterpret_cast<char*>(&studentCount), sizeof(studentCount));
    if (studentCount > 10000)  // Sanity check
    {
        file.close();
        return false;
    }

    // Read each student
    for (size_t i = 0; i < studentCount; ++i)
    {
        // Read full name
        size_t len = 0;
        file.read(reinterpret_cast<char*>(&len), sizeof(len));
        if (len > 1000) break;
        std::string fullName(len, '\0');
        file.read(&fullName[0], len);

        // Read student ID
        file.read(reinterpret_cast<char*>(&len), sizeof(len));
        if (len > 1000) break;
        std::string studentId(len, '\0');
        file.read(&studentId[0], len);

        // Read group
        file.read(reinterpret_cast<char*>(&len), sizeof(len));
        if (len > 1000) break;
        std::string group(len, '\0');
        file.read(&group[0], len);

        // Read email
        file.read(reinterpret_cast<char*>(&len), sizeof(len));
        if (len > 1000) break;
        std::string email(len, '\0');
        file.read(&email[0], len);

        // Create student
        Student student(fullName, studentId, group);
        student.setEmail(email);

        // Read grades
        size_t gradeCount = 0;
        file.read(reinterpret_cast<char*>(&gradeCount), sizeof(gradeCount));
        if (gradeCount > 1000) break;

        for (size_t j = 0; j < gradeCount; ++j)
        {
            double grade = 0.0;
            file.read(reinterpret_cast<char*>(&grade), sizeof(grade));
            student.addGrade(grade);
        }

        students.push_back(student);
    }

    file.close();
    dataFilePath = filePath;
    return true;
}
