# CYBERGUARD
An offline C-based cybersecurity simulation and defensive learning system.
# 🛡️ CYBERGUARD – Cybersecurity Simulator

**An advanced, menu-driven cybersecurity simulation and defensive security learning system built using the C programming language.**

CYBERGUARD is a terminal-based application designed to demonstrate fundamental cybersecurity concepts through interactive modules. It combines practical security demonstrations, file handling, input validation, and a professional command-line interface.

## ✨ Features

- **Password Strength Analyzer** – Evaluates password strength and provides security suggestions.
- **File Integrity Monitor** – Creates and verifies file integrity baselines to detect modifications.
- **Caesar Cipher Simulator** – Demonstrates basic text encryption and decryption.
- **Security Log Analyzer** – Scans text logs for suspicious keywords and patterns.
- **Phishing Awareness Quiz** – Tests knowledge of common phishing techniques.
- **Security Checklist** – Provides an interactive defensive security checklist.
- **Activity History** – Records application activities.
- **Interactive Dashboard** – Provides a user-friendly terminal interface with colors and menus.

## 🛠️ Technologies Used

- C Programming Language (C11)
- File Handling
- String Manipulation
- Structures and Functions
- Loops and Conditional Statements
- Input Validation
- Basic Hashing Concepts
- ANSI Terminal Colors

## 💻 Requirements

- Windows, Linux, or macOS
- GCC compiler
- Terminal or command prompt

## 🚀 Installation and Setup

### 1. Clone the repository

```bash
git clone https://github.com/hardikshira/CYBERGUARD.git
```

### 2. Open the project folder

```bash
cd CYBERGUARD
```

### 3. Compile the program

**Windows (MinGW/MSYS2):**

```bash
gcc -std=c11 -Wall -Wextra -pedantic src/cyberguard.c -o cyberguard.exe
```

**Linux/macOS:**

```bash
gcc -std=c11 -Wall -Wextra -pedantic src/cyberguard.c -o cyberguard
```

### 4. Run the program

**Windows:**

```bash
.\cyberguard.exe
```

**Linux/macOS:**

```bash
./cyberguard
```

## 📂 Project Structure

```text
CYBERGUARD/
│
├── src/
│   └── cyberguard.c
│
├── data/
│   └── sample_logs.txt
│
├── README.md
├── LICENSE
└── .gitignore
```

## 🎯 Project Objective

The main objective of CYBERGUARD is to demonstrate how the C programming language can be used to build an interactive cybersecurity learning application.

This project focuses on defensive security awareness and introduces users to basic concepts such as password security, file integrity, encryption, log analysis, and phishing prevention.

## ⚠️ Important Notes

- The file integrity module uses FNV-1a 32-bit hashing for educational purposes. It is not cryptographically secure.
- Caesar Cipher is a basic educational encryption demonstration, not suitable for protecting real data.
- Log analysis is keyword-based and may produce false positives.
- This application is an educational simulator. It does not perform real-world attacks or network scanning.
## 📸 Application Screenshots

### Main Dashboard
![Dashboard](screenshots/01-dashboard.png)

### Password Strength Analyzer
![Password Analyzer](screenshots/02-password.png)

### File Integrity Monitor
![File Integrity](screenshots/03-integrity.png)

### Encryption Learning Lab
![Encryption](screenshots/04-encryption.png)

### Security Log Analyzer
![Log Analyzer](screenshots/05-log-analysis.png)

### Phishing Awareness Quiz
![Phishing Quiz](screenshots/06-phishing.png)

### Defensive Security Checklist
![Checklist](screenshots/07-checklist.png)

### Activity History
![Activity History](screenshots/08-history.png)
## 👨‍💻 Developer

**Developed by:** Hardik singh

**Project:** CYBERGUARD – Cybersecurity Simulator

**Language:** C Programming

**Purpose:** Educational / Academic Project

## 📜 License

This project is licensed under the MIT License. See the `LICENSE` file for details.

---

⭐ If you find this project interesting, consider giving the repository a star!
