# 🎓 Student Management System

A full-stack **Student Management System** built with **C++17**, the **Crow** web framework, **SQLite**, and a modern **HTML / CSS / JavaScript** frontend. Admins can log in and manage student records (add, view, search, update, delete) and see live statistics on a reports page.

![Dashboard](images/dashboard.png)

---

## 🌐 Live Demo

🚀 **https://student-management-system-vlx0.onrender.com/**

> **Admin login** — Username: `admin` · Password: `admin123`
>
> ⏳ Hosted on a free plan, so the first load can take up to a minute while the server wakes up. Data on the free plan may reset when the service restarts.

---

## ✨ Features

### 👨‍🎓 Student Management
- ➕ **Add** a student (roll number, name, age, gender, department, CGPA)
- 📋 **View** all students with live search and a record counter
- 🔍 **Search** a student by roll number
- ✏️ **Update** an existing student (load first, then edit)
- 🗑️ **Delete** a student with a details preview and confirmation

### 📊 Reports (live data)
- Total students
- Average CGPA
- Highest and lowest CGPA (with the student's name)
- Department-wise statistics with bars

### 🛡️ Reliability and Safety
- Server-side validation (age 16–100, CGPA 0–10, required fields, positive roll number)
- Clear error messages: duplicate roll number, student not found, invalid input
- Prepared SQL statements (protection against SQL injection)
- Output escaping on the frontend (protection against HTML/script injection)
- Thread-safe database access

### 🎨 Frontend
- Modern, responsive design (desktop and mobile)
- Shared navigation bar on every page
- Inline success and error messages (no browser popups)
- Enter-key support in forms and CGPA highlighting in the table

---

## 🛠️ Technologies Used

| Layer | Technology |
|---|---|
| Backend | C++17, Crow framework (REST API) |
| Database | SQLite3 |
| Frontend | HTML5, CSS3, vanilla JavaScript |
| Build | CMake |
| Deployment | Docker, Render |

**Concepts demonstrated:** Object-Oriented Programming, REST API design, JSON handling, CRUD operations, modular programming, input validation.

---

## 📸 Screenshots

### Login
![Login](images/login.png)

### Dashboard
![Dashboard](images/dashboard.png)

### Add Student
![Add Student](images/addStudent.png)

### View Students
![View Students](images/viewStudents.png)

### Search Student
![Search Student](images/searchStudent.png)

### Update Student
![Update Student](images/updateStudent.png)

### Delete Student
![Delete Student](images/deleteStudent.png)

### Reports
![Reports](images/reports.png)

### Mobile View
<img src="images/mobile.png" alt="Mobile dashboard" width="300">

---

## 📂 Project Structure

```
StudentManagementSystem/
│
├── include/                 # Header files
│   ├── Database.h           # SQLite wrapper + StudentRecord
│   ├── Routes.h             # Web routes
│   ├── Person.h             # Base class (console version)
│   ├── Student.h            # Derived class (console version)
│   ├── StudentManager.h     # Console student manager
│   └── LoginManager.h       # Console login
│
├── src/                     # Source files
│   ├── web_main.cpp         # Web server entry point
│   ├── Routes.cpp           # Pages + REST API
│   ├── Database.cpp         # All SQL operations
│   ├── Person.cpp
│   ├── Student.cpp
│   ├── StudentManager.cpp
│   └── LoginManager.cpp
│
├── templates/               # HTML pages
│   ├── login.html
│   ├── dashboard.html
│   ├── addStudent.html
│   ├── viewStudents.html
│   ├── searchStudent.html
│   ├── updateStudent.html
│   ├── deleteStudent.html
│   └── reports.html
│
├── static/
│   ├── css/style.css        # Shared styles
│   └── js/app.js            # Shared helpers + navigation bar
│
├── external/Crow/           # Crow framework (local copy)
├── images/                  # README screenshots
├── main.cpp                 # Optional console version
├── students.db              # SQLite database
├── Dockerfile               # Container build (used by Render)
├── CMakeLists.txt
└── README.md
```

---

## 🏗️ System Architecture

```
Browser (HTML • CSS • JavaScript)
        │   fetch() JSON requests
        ▼
Crow Web Server (C++)  ── Routes.cpp
        │
        ▼
Database Layer  ── Database.cpp
        │
        ▼
SQLite  ── students.db
```

---

## 🔌 REST API

| Method | Endpoint | Description |
|---|---|---|
| POST | `/api/login` | Admin login |
| GET | `/api/students` | List all students |
| GET | `/api/searchStudent?roll=<n>` | Get one student |
| POST | `/api/addStudent` | Add a student |
| POST | `/api/updateStudent` | Update a student |
| POST | `/api/deleteStudent` | Delete a student |
| GET | `/api/reports` | Statistics for the reports page |

All responses are JSON. Errors use proper status codes (`400` invalid input, `401` wrong login, `404` not found, `409` duplicate roll number).

---

## 🚀 Build and Run

### Requirements
- A C++17 compiler, **CMake**, **SQLite3** and **Asio**

**macOS**
```bash
brew install cmake asio
```

**Ubuntu / Debian**
```bash
sudo apt install build-essential cmake libsqlite3-dev libasio-dev
```

### Build
```bash
cmake -S . -B build
cmake --build build -j4
```

### Run
```bash
./build/StudentManagementSystem
```

Open **http://localhost:18080** and log in with `admin` / `admin123`.

- The program finds `templates/` and `static/` by itself, so it can be started from the project folder or from `build/`.
- Use another port with `PORT=8080 ./build/StudentManagementSystem`.
- Rebuilding is only needed after C++ changes. HTML, CSS and JS changes just need a browser refresh.

### Console version (optional)
A text-menu version is also built:
```bash
./build/StudentConsole
```
Run it from the project folder.

### Docker
```bash
docker build -t student-management-system .
docker run -p 18080:18080 student-management-system
```

---

## 🔑 Default Login

| Username | Password |
|----------|----------|
| admin | admin123 |

---

## 🎥 Project Demo

[![Watch Project Demo](images/demo.png)](https://www.linkedin.com/posts/batchu-sri-sujith-46a6b0341_excited-to-share-a-demo-of-my-student-management-ugcPost-7477770582571270144-zMiL/?utm_source=share&utm_medium=member_desktop&rcm=ACoAAFW11ZIBfnFIHVe4rt_mBmr9LMnVsH8uIYk)

> 💡 Click the image above to watch the project demo on LinkedIn.

---

## 📚 OOP Concepts Used

- **Encapsulation** – `Database`, `Student`, `LoginManager`, `StudentManager`
- **Inheritance** – `Student` inherits from `Person`
- **Abstraction** – SQL details are hidden inside the `Database` class
- **Polymorphism** – virtual destructor in `Person`
- **Modular programming** – separate headers, sources and routes

---

## 🔮 Future Improvements

- Session-based authentication and hashed passwords
- Persistent cloud database for hosting
- Export to CSV / PDF
- Pagination and advanced filters
- Attendance and department management
- Student image upload

---

## 👨‍💻 Author

**Sujith Batchu**
B.Tech – Computer Science & Engineering
National Institute of Technology Silchar

---

## 📄 License

This project is developed for educational and learning purposes.
