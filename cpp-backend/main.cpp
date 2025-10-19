#include "crow.h" // header file needs debugging
#include <sqlite3.h>
#include <iostream>

int main() {
    crow::ChatApp app;
    // get route that takes the app and returns the string in the server
    CROW_ROUTE(app, "/")([](){
        return "Hello from C++ Crow server!";
    });

    // example connection to the sqlite database
    CROW_ROUTE(app, "/users")([](){
        sqlite3* db;
        char* errMsg = nullptr;
        if (sqlite3_open("mydb.sqlite", &db)) {
            return crow::response(500, "Can't open database");
        }

        const char* sql = "CREATE TABLE IF NOT EXISTS users(id INTEGER PRIMARY KEY, name TEXT);";
        if (sqlite3_exec(db, sql, nullptr, nullptr, &errMsg) != SQLITE_OK) {
            std::string err = errMsg;
            sqlite3_free(errMsg);
            sqlite3_close(db);
            return crow::response(500, err);
        }

        sqlite3_close(db);
        return crow::response(200, "Users table ready");
    });

    app.port(8080).multithreaded().run();
}
