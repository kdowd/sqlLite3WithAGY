# SQLite3 with C++ (CMake Project)

This C++ project demonstrates how to integrate and use **SQLite3** locally in a C++ application using the SQLite amalgamation distribution. It compiles SQLite3 directly into the project, making it fully portable across different computers without requiring external package installations.

---

## 📁 Project Structure

*   [sqlite3/](file:///C:/Users/OEM/Desktop/sqlLite3WithAGY/sqlite3/) — Contains the SQLite amalgamation files:
    *   [sqlite3.h](file:///C:/Users/OEM/Desktop/sqlLite3WithAGY/sqlite3/sqlite3.h) — SQLite header file.
    *   [sqlite3.c](file:///C:/Users/OEM/Desktop/sqlLite3WithAGY/sqlite3/sqlite3.c) — SQLite source code (compiled as a C library).
*   [main.cpp](file:///C:/Users/OEM/Desktop/sqlLite3WithAGY/main.cpp) — The C++ application code that connects to, populates, and queries the database.
*   [CMakeLists.txt](file:///C:/Users/OEM/Desktop/sqlLite3WithAGY/CMakeLists.txt) — CMake configuration that handles compiler settings, languages (C and C++), and target linking.

---

## ⚙️ Prerequisites

Before building the project on a new computer, ensure you have:
1.  **C++ Compiler**: A C/C++ compiler supporting C++20 (e.g., GCC/g++ 15+ or MSVC).
2.  **CMake**: Version 4.2 or higher.
3.  **CLion IDE** (optional): CLion natively supports CMake out-of-the-box.

---

## 🚀 How to Build and Run

### Option 1: Using CLion (Recommended)
1.  Open CLion and select **Open** > navigate to this project folder.
2.  CLion will automatically detect [CMakeLists.txt](file:///C:/Users/OEM/Desktop/sqlLite3WithAGY/CMakeLists.txt).
3.  Right-click [CMakeLists.txt](file:///C:/Users/OEM/Desktop/sqlLite3WithAGY/CMakeLists.txt) and choose **Reload CMake Project**.
4.  Select the `sqlLite3WithAGY` target run configuration at the top right.
5.  Click the green **Run** button (or press `Shift + F10`).

### Option 2: Using Command Line (CMake)
You can configure and build this project using CMake in your terminal/PowerShell:

1.  **Configure the project**:
    ```bash
    cmake -B build -S . -DCMAKE_BUILD_TYPE=Release
    ```
2.  **Build the project**:
    ```bash
    cmake --build build --config Release
    ```
3.  **Run the application**:
    *   **On Windows**:
        ```powershell
        .\build\Release\sqlLite3WithAGY.exe
        ```
    *   **On macOS / Linux**:
        ```bash
        ./build/sqlLite3WithAGY
        ```

---

## 📝 Database Functionality (`main.cpp`)

When run, the application:
1.  Creates/connects to a local SQLite database file named `company.db` in the program's working directory.
2.  Initializes a table named `COMPANY` (if it does not already exist).
3.  Safely populates it with sample employee records using **Prepared Statements** (avoiding SQL injection risks and formatting errors).
4.  Queries the records using `SELECT` and prints them directly to the console output.
5.  Closes the database connection.
