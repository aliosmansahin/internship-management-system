# Internship Management System

A console-based **Internship Management System** written in modern **C++17**, developed as an Object-Oriented Programming (OOP) semester project. The application manages university internship workflows between **Students** and **Internship Commission Members**, enforcing academic and workplace regulations while persisting data to structured text files.

---

## Table of Contents

- [Features](#features)
- [Validation & Business Rules](#validation--business-rules)
- [Architecture & OOP Design](#architecture--oop-design)
- [Prerequisites](#prerequisites)
- [Build & Run](#build--run)
- [Test Data & Sample Credentials](#test-data--sample-credentials)

---

## Features

### Role-Based Authentication
- **Student Login:** Authenticate using a registered Student ID (`ogrenciler.txt`).
- **Commission Member Login:** Authenticate using a username and password (`komisyon.txt`).

### Student Panel
- **Create New Application:** Interactive form for submitting company details, authorized personnel info, R&D / Saturday work status, and internship dates with live field editing before submission.
- **View My Applications:** List all submitted applications and inspect detailed status and metadata.
- **Edit Returned Applications:** View rejection reasons for returned applications, modify fields, and resubmit for review.
- **Planned / In-Progress:** Internship completion submission and final internship result viewing.

### Commission Member Panel
- **Review Pending Applications:** List all applications awaiting commission review.
- **Approve or Return Applications:** Inspect full application details and either approve the application or return it to the student with a custom rejection reason.
- **Planned / In-Progress:** Listing completion requests, entering evaluation scores, and listing final internship results.

---

## Validation & Business Rules

Applications are validated automatically by `InternshipManager`, `WorkdayCalculator`, and `SemesterHandler` before creation or update. Diagnostics are separated into **blocking errors** and **confirmable warnings**:

### Blocking Errors
- **Session Authorization:** Requires an active student session.
- **Academic Eligibility:** Students must have completed at least 4 semesters.
- **Date & Workday Calculation:** Start date must precede end date, and requested days must match calculated workdays (automatically excluding Sundays, official holidays from `resmi_tatiller.txt`, and optionally Saturdays).
- **Minimum Duration:** Each internship must be at least **10 workdays**.
- **Advance Notice:** Applications must be submitted at least **20 days** before the internship start date.
- **Company Day Limits:** Maximum **40 days** at the same standard company, or **60 days** at an R&D company.

### Non-Blocking Warnings
- **Term-Time Overlap:** Warns if the selected dates fall within an active academic semester (`donemler.txt`).
- **60-Day Cap:** Warns if total compulsory internship duration exceeds 60 days.
- **Authorized Engineer Check:** Warns if the company's authorized person does not hold a qualifying engineering title.

---

## Architecture & OOP Design

This project emphasizes clean modular architecture and idiomatic C++17 OOP techniques:

- **Singleton Pattern:** Core managers (`InternshipManager`, `MenuManager`, `SessionManager`) use Meyer's Singleton with deleted copy constructors and copy assignment operators.
- **Inheritance & Polymorphism:**
    - `User` base class extended by `Student` and `CommissionMember`.
    - Abstract `Menu` base class implementing a **Template Method** workflow (`OnInit`, `OnShowTitle`, `OnShowContent`, `Show`).
- **Mixins & Virtual Inheritance:** Reusable UI behaviors (`HasListing<ListType, ErrorType>` and `HasApplicationFields`) virtually inherit from `Menu` to avoid code duplication across screens.
- **Type-Safe Payload Navigation (SFINAE):** `MenuManager` uses `std::enable_if_t` with `IHasPayload` / `HasPayload<PayloadType>` to enforce compile-time checks when passing payloads between stack-based menus.
- **Command / Callback Pattern:** `Interaction`, `InteractionGroup`, and `InteractionManager` encapsulate CLI menu options using `std::function<void()>`.
- **RAII & Memory Safety:** Smart pointers (`std::unique_ptr`, `std::shared_ptr`) manage object ownership, and a custom `ScopeGuard<T>` template safely scopes temporary `DiagnosticCollector` pointers during validation requests.
- **Encapsulation & DTOs:** `InternshipApplication` restricts construction to its `friend` class `InternshipManager` and communicates with the UI layer via Data Transfer Objects (`InternshipApplicationData`, `InternshipApplicationListData`, `InternshipApplicationInputData`, `TestResult`).
- **Generic Programming:** Template-based `FileHandler` (rule-driven delimiter parsing), `Menu::GetInputFromUser<T>()` with specializations for `bool`, `std::string`, and `Date`, plus a custom `std::hash<Date>` specialization for `std::unordered_set` holiday lookups.

---

## Prerequisites

- **C++17** compatible compiler (GCC, Clang, or MSVC)
- **CMake** 3.15 or higher

---

## Build & Run

```bash
# 1. Clone the repository
git clone <repository-url>
cd internship-management-system-master

# 2. Configure the project
cmake -B build

# 3. Build the executable
cmake --build build

# 4. Run the application
# (CMake automatically copies test_data/ next to the built executable)
cd build
./oop_semester_homework        # Linux / macOS
# or
oop_semester_homework.exe      # Windows
```

---

## Test Data & Sample Credentials

The `test_data/` directory includes sample datasets covering different validation scenarios:

### Students (`test_data/ogrenciler.txt`)
| Student ID | Name | Department | Completed Semesters | Test Scenario |
| :--- | :--- | :--- | :---: | :--- |
| `123456` | Ali Yilmaz | Bilgisayar Muhendisligi | 4 | Has a reviewed application (`1001`) and a pending application (`1003`). |
| `123457` | Ayse Demir | Bilgisayar Muhendisligi | 6 | Has an application awaiting completion evaluation (`1002`). |
| `123458` | Mehmet Kaya | Bilgisayar Muhendisligi | 2 | Only 2 semesters completed; new applications should be blocked. |
| `123459` | Zeynep Celik | Bilgisayar Muhendisligi | 4 | Has a returned application (`1004`) that can be edited and resubmitted. |

### Commission Members (`test_data/komisyon.txt`)
| Username | Password | Name |
| :--- | :--- | :--- |
| `komisyon1` | `1234` | Ahmet Yildiz |
| `komisyon2` | `5678` | Selin Arslan |

### Data Files
- `ogrenciler.txt` — Student records (`id;firstName;lastName;major;completedSemesters`)
- `komisyon.txt` — Commission credentials (`username;password;firstName;lastName`)
- `basvurular.txt` — Internship applications stored as `key=value` blocks
- `donemler.txt` — Academic semester date ranges
- `resmi_tatiller.txt` — Official public holidays for workday calculation
- `sonlandirma_*.txt`, `degerlendirmeler.txt`, `staj_sonuclari.txt` — Sample completion, evaluation, and final result records