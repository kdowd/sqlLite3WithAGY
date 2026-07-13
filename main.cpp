#include <iostream>
#include <sqlite3.h>
#include <string>



// Helper function to execute simple SQL commands (like CREATE TABLE)
bool executeSQL(sqlite3* db, const std::string& sql) {
    char* zErrMsg = nullptr;
    int rc = sqlite3_exec(db, sql.c_str(), nullptr, 0, &zErrMsg);
    if (rc != SQLITE_OK) {
        std::cerr << "SQL error: " << zErrMsg << std::endl;
        sqlite3_free(zErrMsg);
        return false;
    }
    return true;
}

// Helper to insert/update a row using a prepared statement (secure & robust)
bool insertCompany(sqlite3* db, int id, const std::string& name, int age, const std::string& address, double salary) {
    const char* sql = "INSERT OR REPLACE INTO COMPANY (ID, NAME, AGE, ADDRESS, SALARY) VALUES (?, ?, ?, ?, ?);";
    sqlite3_stmt* stmt;

    // Compile SQL query into a byte-code statement
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    if (rc != SQLITE_OK) {
        std::cerr << "Failed to prepare statement: " << sqlite3_errmsg(db) << std::endl;
        return false;
    }

    // Bind parameters (? placeholders are 1-indexed)
    sqlite3_bind_int(stmt, 1, id);
    sqlite3_bind_text(stmt, 2, name.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 3, age);
    
    if (!address.empty()) {
        sqlite3_bind_text(stmt, 4, address.c_str(), -1, SQLITE_TRANSIENT);
    } else {
        sqlite3_bind_null(stmt, 4);
    }
    
    sqlite3_bind_double(stmt, 5, salary);

    // Run the statement
    rc = sqlite3_step(stmt);
    if (rc != SQLITE_DONE) {
        std::cerr << "Execution failed: " << sqlite3_errmsg(db) << std::endl;
        sqlite3_finalize(stmt);
        return false;
    }

    // Finalize to release resources
    sqlite3_finalize(stmt);
    return true;
}

// Helper to query and display all records in the COMPANY table
bool displayCompanies(sqlite3* db) {
    const char* sql = "SELECT * FROM COMPANY;";
    sqlite3_stmt* stmt;

    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    if (rc != SQLITE_OK) {
        std::cerr << "Failed to prepare select statement: " << sqlite3_errmsg(db) << std::endl;
        return false;
    }

    std::cout << "\n--- COMPANY Table Records ---\n";
    std::cout << "ID | Name   | Age | Address    | Salary\n";
    std::cout << "---------------------------------------\n";

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        int id = sqlite3_column_int(stmt, 0);
        const unsigned char* name = sqlite3_column_text(stmt, 1);
        int age = sqlite3_column_int(stmt, 2);
        const unsigned char* address = sqlite3_column_text(stmt, 3);
        double salary = sqlite3_column_double(stmt, 4);

        std::cout << id << "  | " 
                  << (name ? reinterpret_cast<const char*>(name) : "NULL") 
                  << (name && std::string(reinterpret_cast<const char*>(name)).length() < 5 ? "\t" : "") << "  | "
                  << age << "  | " 
                  << (address ? reinterpret_cast<const char*>(address) : "NULL") 
                  << (address && std::string(reinterpret_cast<const char*>(address)).length() < 8 ? "\t" : "") << " | "
                  << salary << "\n";
    }

    sqlite3_finalize(stmt);
    return true;
}


int main() {
    sqlite3* db;
    int rc;

    // Open a physical file database (creates company.db in the working directory)
    rc = sqlite3_open("company.db", &db);

    if (rc) {
        std::cerr << "Can't open database: " << sqlite3_errmsg(db) << std::endl;
        return 1;
    }
    std::cout << "Database opened successfully (company.db)" << std::endl;

    // Create Table if it does not exist
    std::string sqlCreate = "CREATE TABLE IF NOT EXISTS COMPANY("
                            "ID INT PRIMARY KEY     NOT NULL,"
                            "NAME           TEXT    NOT NULL,"
                            "AGE            INT     NOT NULL,"
                            "ADDRESS        CHAR(50),"
                            "SALARY         REAL );";

    if (executeSQL(db, sqlCreate)) {
        std::cout << "Table COMPANY verified/created successfully." << std::endl;
    } else {
        sqlite3_close(db);
        return 1;
    }

    // Populate data
    // std::cout << "\nPopulating database records..." << std::endl;
    // insertCompany(db, 1, "Paul", 32, "California", 20000.00);
    // insertCompany(db, 2, "Allen", 25, "Texas", 15000.00);
    // insertCompany(db, 3, "Teddy", 23, "Norway", 20000.00);
    // insertCompany(db, 0, "KJD", 33, "Auckland", 75000.00);
    
    // Display records to verify insertion
    displayCompanies(db);

    sqlite3_close(db);
    std::cout << "\nDatabase connection closed. You can find 'company.db' in your project directory." << std::endl;
    return 0;
}