#include <crow.h>

#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <string>

#include "Database.h"
#include "Routes.h"

namespace fs = std::filesystem;

// The app reads templates/ and static/ using relative paths, so we must run
// from the project root no matter where the program was started
// (project root, build/, or inside Docker).
static bool enterProjectRoot()
{
    if (const char* env = std::getenv("APP_ROOT"))
    {
        std::error_code ec;
        fs::current_path(env, ec);
        return !ec && fs::exists("templates");
    }

    fs::path dir = fs::current_path();
    for (int i = 0; i < 4; i++)
    {
        if (fs::exists(dir / "templates" / "login.html"))
        {
            fs::current_path(dir);
            return true;
        }
        if (!dir.has_parent_path() || dir.parent_path() == dir)
            break;
        dir = dir.parent_path();
    }

#ifdef PROJECT_ROOT
    if (fs::exists(fs::path(PROJECT_ROOT) / "templates" / "login.html"))
    {
        fs::current_path(PROJECT_ROOT);
        return true;
    }
#endif

    return false;
}

int main()
{
    if (!enterProjectRoot())
    {
        std::cerr << "Cannot find the 'templates' folder. Run the program from the "
                     "project folder (or set APP_ROOT).\n";
        return 1;
    }

    std::cout << "Project root: " << fs::current_path() << std::endl;

    Database database;
    if (!database.open("students.db"))
        return 1;

    if (!database.createTable())
        return 1;

    crow::SimpleApp app;
    registerRoutes(app, database);

    int port = 18080;
    if (const char* env = std::getenv("PORT"))
    {
        try { port = std::stoi(env); }
        catch (...) { std::cerr << "Invalid PORT, using 18080\n"; }
    }

    std::cout << "Open http://localhost:" << port << " in your browser\n";

    app.bindaddr("0.0.0.0").port(port).run();

    return 0;
}
