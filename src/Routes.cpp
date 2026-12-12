#include "Routes.h"

#include <algorithm>
#include <cmath>
#include <fstream>
#include <map>
#include <sstream>

namespace
{
// ---------- helpers ----------

bool readFile(const std::string& filename, std::string& out)
{
    std::ifstream file(filename, std::ios::binary);
    if (!file)
        return false;

    std::stringstream buffer;
    buffer << file.rdbuf();
    out = buffer.str();
    return true;
}

crow::response page(const std::string& filename)
{
    std::string html;
    if (!readFile(filename, html))
    {
        crow::response res(404, "<h1>404 - Page not found</h1>");
        res.set_header("Content-Type", "text/html; charset=utf-8");
        return res;
    }

    crow::response res(200, html);
    res.set_header("Content-Type", "text/html; charset=utf-8");
    return res;
}

crow::response jsonResponse(int code, const crow::json::wvalue& body)
{
    crow::response res(code, body.dump());
    res.set_header("Content-Type", "application/json");
    return res;
}

crow::response message(int code, const std::string& msg)
{
    crow::json::wvalue x;
    x["ok"] = (code >= 200 && code < 300);
    x["message"] = msg;
    return jsonResponse(code, x);
}

crow::json::wvalue toJson(const StudentRecord& s)
{
    crow::json::wvalue x;
    x["roll"] = s.roll;
    x["name"] = s.name;
    x["age"] = s.age;
    x["gender"] = s.gender;
    x["department"] = s.department;
    x["cgpa"] = s.cgpa;
    return x;
}

bool getInt(const crow::json::rvalue& body, const char* key, int& out)
{
    if (!body.has(key) || body[key].t() != crow::json::type::Number)
        return false;
    double d = body[key].d();
    if (d != std::floor(d) || d < -2147483647.0 || d > 2147483647.0)
        return false;
    out = static_cast<int>(d);
    return true;
}

bool getDouble(const crow::json::rvalue& body, const char* key, double& out)
{
    if (!body.has(key) || body[key].t() != crow::json::type::Number)
        return false;
    out = body[key].d();
    return true;
}

bool getString(const crow::json::rvalue& body, const char* key, std::string& out)
{
    if (!body.has(key) || body[key].t() != crow::json::type::String)
        return false;
    out = body[key].s();
    return true;
}

std::string trim(const std::string& s)
{
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == std::string::npos)
        return "";
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}

// Parses + validates a student from JSON. Returns "" if OK, otherwise the error.
std::string parseStudent(const std::string& jsonText, StudentRecord& s)
{
    auto body = crow::json::load(jsonText);
    if (!body)
        return "Invalid JSON";

    if (!getInt(body, "roll", s.roll) || s.roll <= 0)
        return "Roll number must be a positive whole number";

    if (!getString(body, "name", s.name) || trim(s.name).empty())
        return "Name is required";
    s.name = trim(s.name);

    if (!getInt(body, "age", s.age) || s.age < 16 || s.age > 100)
        return "Age must be between 16 and 100";

    if (!getString(body, "gender", s.gender) || trim(s.gender).empty())
        return "Gender is required";
    s.gender = trim(s.gender);

    if (!getString(body, "department", s.department) || trim(s.department).empty())
        return "Department is required";
    s.department = trim(s.department);

    if (!getDouble(body, "cgpa", s.cgpa) || s.cgpa < 0.0 || s.cgpa > 10.0)
        return "CGPA must be between 0 and 10";

    return "";
}
} // namespace

void registerRoutes(crow::SimpleApp& app, Database& database)
{
    // ---------------- HTML pages ----------------
    // (CSS/JS are served by Crow's built-in /static/<path> route.)

    CROW_ROUTE(app, "/")([]() { return page("templates/login.html"); });
    CROW_ROUTE(app, "/dashboard")([]() { return page("templates/dashboard.html"); });
    CROW_ROUTE(app, "/addStudent")([]() { return page("templates/addStudent.html"); });
    CROW_ROUTE(app, "/viewStudents")([]() { return page("templates/viewStudents.html"); });
    CROW_ROUTE(app, "/searchStudent")([]() { return page("templates/searchStudent.html"); });
    CROW_ROUTE(app, "/updateStudent")([]() { return page("templates/updateStudent.html"); });
    CROW_ROUTE(app, "/deleteStudent")([]() { return page("templates/deleteStudent.html"); });
    CROW_ROUTE(app, "/reports")([]() { return page("templates/reports.html"); });

    // ---------------- Login API ----------------

    CROW_ROUTE(app, "/api/login").methods(crow::HTTPMethod::POST)
    ([&database](const crow::request& req)
    {
        auto body = crow::json::load(req.body);
        std::string username, password;

        if (!body || !getString(body, "username", username) ||
            !getString(body, "password", password))
            return message(400, "Username and password are required");

        if (database.login(username, password))
            return message(200, "Login successful");

        return message(401, "Invalid username or password");
    });

    // ---------------- Add Student ----------------

    CROW_ROUTE(app, "/api/addStudent").methods(crow::HTTPMethod::POST)
    ([&database](const crow::request& req)
    {
        StudentRecord s;
        std::string err = parseStudent(req.body, s);
        if (!err.empty())
            return message(400, err);

        if (!database.addStudent(s, err))
            return message(409, err);

        return message(200, "Student added successfully");
    });

    // ---------------- View Students ----------------

    CROW_ROUTE(app, "/api/students")
    ([&database]()
    {
        auto students = database.getAllStudents();

        std::vector<crow::json::wvalue> list;
        list.reserve(students.size());
        for (const auto& s : students)
            list.push_back(toJson(s));

        // An empty vector serialises to [] (not null), so the page never breaks.
        return jsonResponse(200, crow::json::wvalue(list));
    });

    // ---------------- Search Student ----------------

    CROW_ROUTE(app, "/api/searchStudent")
    ([&database](const crow::request& req)
    {
        const char* rollParam = req.url_params.get("roll");
        if (!rollParam || !*rollParam)
            return message(400, "Roll number is required");

        int roll = 0;
        try
        {
            size_t used = 0;
            roll = std::stoi(rollParam, &used);
            if (used != std::string(rollParam).size())
                return message(400, "Roll number must be a number");
        }
        catch (...)
        {
            return message(400, "Roll number must be a number");
        }

        StudentRecord s;
        if (!database.searchStudent(roll, s))
            return message(404, "Student not found");

        return jsonResponse(200, toJson(s));
    });

    // ---------------- Update Student ----------------

    CROW_ROUTE(app, "/api/updateStudent").methods(crow::HTTPMethod::POST)
    ([&database](const crow::request& req)
    {
        StudentRecord s;
        std::string err = parseStudent(req.body, s);
        if (!err.empty())
            return message(400, err);

        if (!database.updateStudent(s, err))
            return message(404, err);

        return message(200, "Student updated successfully");
    });

    // ---------------- Delete Student ----------------

    CROW_ROUTE(app, "/api/deleteStudent").methods(crow::HTTPMethod::POST)
    ([&database](const crow::request& req)
    {
        auto body = crow::json::load(req.body);
        int roll = 0;

        if (!body || !getInt(body, "roll", roll) || roll <= 0)
            return message(400, "A valid roll number is required");

        std::string err;
        if (!database.deleteStudent(roll, err))
            return message(404, err);

        return message(200, "Student deleted successfully");
    });

    // ---------------- Reports ----------------

    CROW_ROUTE(app, "/api/reports")
    ([&database]()
    {
        auto students = database.getAllStudents();

        crow::json::wvalue x;
        x["total"] = static_cast<int>(students.size());

        if (students.empty())
        {
            x["average"] = 0.0;
            x["highest"] = nullptr;
            x["lowest"] = nullptr;
            x["departments"] = std::vector<crow::json::wvalue>();
            return jsonResponse(200, x);
        }

        double sum = 0;
        const StudentRecord* hi = &students[0];
        const StudentRecord* lo = &students[0];
        std::map<std::string, std::pair<int, double>> dept; // count, cgpa sum

        for (const auto& s : students)
        {
            sum += s.cgpa;
            if (s.cgpa > hi->cgpa) hi = &s;
            if (s.cgpa < lo->cgpa) lo = &s;
            dept[s.department].first++;
            dept[s.department].second += s.cgpa;
        }

        x["average"] = sum / students.size();
        x["highest"] = toJson(*hi);
        x["lowest"] = toJson(*lo);

        std::vector<crow::json::wvalue> deps;
        for (const auto& d : dept)
        {
            crow::json::wvalue y;
            y["department"] = d.first;
            y["count"] = d.second.first;
            y["average"] = d.second.second / d.second.first;
            deps.push_back(std::move(y));
        }
        x["departments"] = std::move(deps);

        return jsonResponse(200, x);
    });
}
