#ifndef DATABASE_H
#define DATABASE_H

#include <sqlite3.h>
#include <mutex>
#include <string>
#include <vector>

// NOTE: named StudentRecord (not "Student") so it can never clash with the
// console-version class Student in Student.h.
struct StudentRecord
{
    int roll = 0;
    std::string name;
    int age = 0;
    std::string gender;
    std::string department;
    double cgpa = 0.0;
};

class Database
{
private:
    sqlite3* db;
    std::mutex mtx;

public:
    Database();
    ~Database();

    Database(const Database&) = delete;
    Database& operator=(const Database&) = delete;

    bool open(const std::string& filename);
    void close();

    bool createTable();

    // Returns true on success. On failure 'error' holds a readable reason.
    bool addStudent(const StudentRecord& s, std::string& error);
    bool updateStudent(const StudentRecord& s, std::string& error);
    bool deleteStudent(int roll, std::string& error);

    bool login(const std::string& username, const std::string& password);

    std::vector<StudentRecord> getAllStudents();

    // true if found (result stored in 'out')
    bool searchStudent(int roll, StudentRecord& out);
};

#endif
