#include "Database.h"
#include <iostream>

namespace
{
std::string textColumn(sqlite3_stmt* stmt, int col)
{
    const unsigned char* t = sqlite3_column_text(stmt, col);
    return t ? reinterpret_cast<const char*>(t) : "";
}

StudentRecord readRow(sqlite3_stmt* stmt)
{
    StudentRecord s;
    s.roll       = sqlite3_column_int(stmt, 0);
    s.name       = textColumn(stmt, 1);
    s.age        = sqlite3_column_int(stmt, 2);
    s.gender     = textColumn(stmt, 3);
    s.department = textColumn(stmt, 4);
    s.cgpa       = sqlite3_column_double(stmt, 5);
    return s;
}
}

Database::Database() : db(nullptr) {}

Database::~Database()
{
    close();
}

bool Database::open(const std::string& filename)
{
    if (sqlite3_open(filename.c_str(), &db) == SQLITE_OK)
    {
        sqlite3_busy_timeout(db, 3000);
        std::cout << "Database connected: " << filename << std::endl;
        return true;
    }

    std::cerr << "Database connection failed: "
              << (db ? sqlite3_errmsg(db) : "out of memory") << std::endl;
    close();
    return false;
}

void Database::close()
{
    if (db != nullptr)
    {
        sqlite3_close(db);
        db = nullptr;
    }
}

bool Database::createTable()
{
    std::lock_guard<std::mutex> lock(mtx);

    const char* statements[] = {
        "CREATE TABLE IF NOT EXISTS students("
        "roll INTEGER PRIMARY KEY,"
        "name TEXT NOT NULL,"
        "age INTEGER,"
        "gender TEXT,"
        "department TEXT,"
        "cgpa REAL);",

        "CREATE TABLE IF NOT EXISTS users("
        "username TEXT PRIMARY KEY,"
        "password TEXT);",

        "INSERT OR IGNORE INTO users(username,password) VALUES('admin','admin123');"
    };

    for (const char* sql : statements)
    {
        char* errMsg = nullptr;
        if (sqlite3_exec(db, sql, nullptr, nullptr, &errMsg) != SQLITE_OK)
        {
            std::cerr << "SQL error: " << (errMsg ? errMsg : "unknown") << std::endl;
            sqlite3_free(errMsg);
            return false;
        }
    }

    std::cout << "Tables ready" << std::endl;
    return true;
}

bool Database::addStudent(const StudentRecord& s, std::string& error)
{
    std::lock_guard<std::mutex> lock(mtx);

    sqlite3_stmt* stmt = nullptr;
    const char* sql =
        "INSERT INTO students(roll,name,age,gender,department,cgpa)"
        " VALUES(?,?,?,?,?,?);";

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK)
    {
        error = sqlite3_errmsg(db);
        return false;
    }

    sqlite3_bind_int(stmt, 1, s.roll);
    sqlite3_bind_text(stmt, 2, s.name.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 3, s.age);
    sqlite3_bind_text(stmt, 4, s.gender.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 5, s.department.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_double(stmt, 6, s.cgpa);

    int rc = sqlite3_step(stmt);

    if (rc != SQLITE_DONE)
    {
        error = (rc == SQLITE_CONSTRAINT)
                    ? "A student with this roll number already exists"
                    : sqlite3_errmsg(db);
    }

    sqlite3_finalize(stmt);
    return rc == SQLITE_DONE;
}

std::vector<StudentRecord> Database::getAllStudents()
{
    std::lock_guard<std::mutex> lock(mtx);

    std::vector<StudentRecord> students;
    sqlite3_stmt* stmt = nullptr;

    const char* sql =
        "SELECT roll,name,age,gender,department,cgpa FROM students ORDER BY roll;";

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK)
    {
        std::cerr << sqlite3_errmsg(db) << std::endl;
        return students;
    }

    while (sqlite3_step(stmt) == SQLITE_ROW)
        students.push_back(readRow(stmt));

    sqlite3_finalize(stmt);
    return students;
}

bool Database::searchStudent(int roll, StudentRecord& out)
{
    std::lock_guard<std::mutex> lock(mtx);

    sqlite3_stmt* stmt = nullptr;
    const char* sql =
        "SELECT roll,name,age,gender,department,cgpa FROM students WHERE roll=?;";

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK)
        return false;

    sqlite3_bind_int(stmt, 1, roll);

    bool found = (sqlite3_step(stmt) == SQLITE_ROW);
    if (found)
        out = readRow(stmt);

    sqlite3_finalize(stmt);
    return found;
}

bool Database::updateStudent(const StudentRecord& s, std::string& error)
{
    std::lock_guard<std::mutex> lock(mtx);

    sqlite3_stmt* stmt = nullptr;
    const char* sql =
        "UPDATE students SET name=?,age=?,gender=?,department=?,cgpa=? WHERE roll=?;";

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK)
    {
        error = sqlite3_errmsg(db);
        return false;
    }

    sqlite3_bind_text(stmt, 1, s.name.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 2, s.age);
    sqlite3_bind_text(stmt, 3, s.gender.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 4, s.department.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_double(stmt, 5, s.cgpa);
    sqlite3_bind_int(stmt, 6, s.roll);

    bool ok = (sqlite3_step(stmt) == SQLITE_DONE);
    if (!ok)
        error = sqlite3_errmsg(db);
    else if (sqlite3_changes(db) == 0)
    {
        ok = false;
        error = "No student found with this roll number";
    }

    sqlite3_finalize(stmt);
    return ok;
}

bool Database::deleteStudent(int roll, std::string& error)
{
    std::lock_guard<std::mutex> lock(mtx);

    sqlite3_stmt* stmt = nullptr;
    const char* sql = "DELETE FROM students WHERE roll=?;";

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK)
    {
        error = sqlite3_errmsg(db);
        return false;
    }

    sqlite3_bind_int(stmt, 1, roll);

    bool ok = (sqlite3_step(stmt) == SQLITE_DONE);
    if (!ok)
        error = sqlite3_errmsg(db);
    else if (sqlite3_changes(db) == 0)
    {
        ok = false;
        error = "No student found with this roll number";
    }

    sqlite3_finalize(stmt);
    return ok;
}

bool Database::login(const std::string& username, const std::string& password)
{
    std::lock_guard<std::mutex> lock(mtx);

    sqlite3_stmt* stmt = nullptr;
    const char* sql = "SELECT 1 FROM users WHERE username=? AND password=?;";

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK)
        return false;

    sqlite3_bind_text(stmt, 1, username.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, password.c_str(), -1, SQLITE_TRANSIENT);

    bool ok = (sqlite3_step(stmt) == SQLITE_ROW);

    sqlite3_finalize(stmt);
    return ok;
}
