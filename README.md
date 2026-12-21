# Internship Management System

A console-based **Internship Management System** written in modern **C++17**, developed as an Object-Oriented Programming (OOP) semester project. The application manages the full university internship lifecycle—from application submission and approval to internship termination, weighted commission evaluation, and accepted workday calculation—while persisting all records to structured text files.

---

## Table of Contents

- [Features](#features)
- [Internship Lifecycle](#internship-lifecycle)
- [Menus & Navigation](#menus--navigation)
- [Validation & Business Rules](#validation--business-rules)
- [Evaluation & Accepted Workday Formula](#evaluation--accepted-workday-formula)
- [Architecture & OOP Design](#architecture--oop-design)
- [Project Structure](#project-structure)
- [Prerequisites](#prerequisites)
- [Build & Run](#build--run)
- [Test Data & Sample Credentials](#test-data--sample-credentials)

---

## Features

- **Role-Based Authentication:** Supports student login via Student ID (`ogrenciler.txt`) and internship commission member login via username and password (`komisyon.txt`), with session-scoped data access enforced across managers.
- **Full Application Workflow:** Students can submit new internship applications, inspect their applications, and edit/resubmit returned applications directly from the details view. Commission members can review pending applications and approve or return them with a reason.
- **Modular Structure & Menu System** The main architecture allows different ui systems to be integrated into the main flow.
- **Internship Termination Processing:** Students can initiate and resubmit termination requests for approved internships using external `sonlandirma_<id>.txt` records (reloaded dynamically at runtime). Commission members can inspect submitted documents and approve or return termination requests.
- **Weighted Evaluation & Workday Calculation:** Commission members grade approved terminations across five rubric criteria combined with the workplace score to compute final accepted workdays rather than a letter grade.
- **Role-Aware Results View:** Students view their workday breakdown (applied, calculated, actual, and accepted days) and final status, while commission members also see the full rubric score breakdown.
- **Automated Rule & Workday Engine:** Validates academic eligibility, advance notice, minimum durations, cumulative per-company and total workday caps, qualifying engineering titles, Turkish phone number formatting, official holidays (`resmi_tatiller.txt`), and academic term overlaps (`donemler.txt`).
- **Rule-Based Flat-File Persistence:** Automatically loads records on startup and saves changes to `basvurular.txt`, `degerlendirmeler.txt`, and `staj_sonuclari.txt` using custom delimiter rules and `key=value` blocks.
  

---

## Internship Lifecycle

Each internship record progresses through the following statuses (`InternshipApplicationStatus`):

| Status Code | Description |
| :--- | :--- |
| `BASVURU_BEKLIYOR` | Application submitted and awaiting commission review. |
| `BASVURU_IADE` | Application returned to the student with a rejection reason for editing and resubmission. |
| `BASVURU_ONAYLANDI` | Application approved by the commission; eligible for termination once completed. |
| `SONLANDIRMA_BEKLIYOR` | Termination request submitted by the student and awaiting commission document review. |
| `SONLANDIRMA_IADE` | Termination request returned to the student with a rejection reason. |
| `SONLANDIRMA_ONAYLANDI` | Termination documents approved by the commission; queued for final evaluation. |
| `STAJ_DEGERLENDIRILDI` | Evaluation completed; review scores and accepted workdays recorded. |

---

## Menus & Navigation

Screen flow is driven by `MenuManager` using a stack-based navigation model (`NORMAL`, `REPLACEMENT`, `BACK`, and `NOTHING`) with compile-time type-checked payload passing (`IHasPayload` / `HasPayload<T>`).

### Entry & Authentication Menus
- `HomeMenu` — Main entry screen to choose student login, commission member login, or exit.
- `StudentLogin` — Authenticates a student session by Student ID.
- `CommissionMemberLogin` — Authenticates a commission member session by username and password.

### Student Menus
- `StudentPanel` — Student dashboard for applications, terminations, results, and logout.
- `NewInternshipApplicationMenu` — Guided form for company, authorized person, work condition, and date inputs with interactive field editing and pre-submission diagnostics.
- `MyApplicationsMenu` — Lists the student's active applications (`BASVURU_BEKLIYOR`, `BASVURU_IADE`, `BASVURU_ONAYLANDI`).
- `MyTerminationsMenu` — Lists internships eligible for or currently in the termination flow (`BASVURU_ONAYLANDI`, `SONLANDIRMA_BEKLIYOR`, `SONLANDIRMA_IADE`, `SONLANDIRMA_ONAYLANDI`).
- `MyResultsMenu` — Lists finalized (`STAJ_DEGERLENDIRILDI`) internships.

### Commission Member Menus
- `CommissionMemberPanel` — Commission dashboard for pending applications, pending terminations, evaluations, results, and logout.
- `PendingApplicationMenu` — Lists applications in `BASVURU_BEKLIYOR` status.
- `PendingTerminationsMenu` — Lists termination requests in `SONLANDIRMA_BEKLIYOR` status.
- `ReviewInternshipListMenu` — Lists approved terminations (`SONLANDIRMA_ONAYLANDI`) awaiting evaluation.
- `ReviewInternshipMenu` — Displays combined application and termination details, collects and validates 0–100 rubric scores with interactive editing, and finalizes the evaluation.
- `InternshipResultListMenu` — Lists all evaluated internships (`STAJ_DEGERLENDIRILDI`).

### Shared Role-Aware Detail Menus
- `ApplicationDetailsMenu` — Displays full application metadata. Allows students to edit and resubmit `BASVURU_IADE` applications (via `HasApplicationFields`), and allows commission members to approve or return `BASVURU_BEKLIYOR` applications.
- `TerminationDetailsMenu` — Displays combined application and termination records. Allows students to validate and send/resend termination requests (`BASVURU_ONAYLANDI` / `SONLANDIRMA_IADE`), and allows commission members to approve or return `SONLANDIRMA_BEKLIYOR` requests.
- `InternshipResultMenu` — Displays final workday summaries to students, and additionally displays the full evaluation score breakdown (`InternshipReviewData`) to commission members.

---

## Validation & Business Rules

Validation is handled centrally by `InternshipManager`, `WorkdayCalculator`, `SemesterHandler`, `RoleHandler`, and `PhoneNumber`. Pre-submission checks return a `TestResult` separating **blocking errors** from **confirmable warnings**:

### Application — Blocking Errors
- **Session Authorization:** Requires an active student session; students can only access or modify their own records.
- **Academic Eligibility:** Students must have completed at least **4 semesters**.
- **Required Fields:** Company name, address, service field, email, and a valid Turkish phone number (normalized to `0XXXXXXXXXX`) must be provided.
- **Date & Workday Calculation:** Start date must precede end date, and requested days must match calculated workdays (automatically excluding Sundays, official holidays from `resmi_tatiller.txt`, and optionally Saturdays).
- **Minimum Duration:** Each internship must be at least **10 workdays**.
- **Advance Notice:** New applications must be submitted at least **20 days** before the internship start date.
- **Cumulative Company Day Limits:** Total accepted days from previously reviewed internships at the same company (matched case-insensitively) plus the current application cannot exceed **40 workdays** for standard firms or **60 workdays** for R&D firms.

### Application — Non-Blocking Warnings
- **Term-Time Overlap:** Warns if selected dates overlap with an active academic semester in `donemler.txt` (allowing commission-reviewed exceptions).
- **60-Day Compulsory Cap:** Warns if cumulative reviewed days plus the current application exceed **60 workdays**.
- **Authorized Engineer Qualification:** Warns if the authorized engineer's title does not match an approved title for the student's major (for Computer Engineering: *Bilgisayar*, *Yazilim*, *Elektronik*, *Elektrik-Elektronik*, or *Elektronik-Haberlesme Muhendisi*).
- **Optional / Soft Field Checks:** Warns on empty website or authorized person metadata, or non-positive requested days.

### Termination & Evaluation Rules
- **Termination Blocking Errors:** Requires all four checklist flags in `sonlandirma_<id>.txt` to be satisfied—internship logbook submitted, engineer document submitted, signatures complete, and insurance eligible—along with matching application and student IDs.
- **Termination Warning:** Warns if `fiiliStajGunu` (actual days worked) differs from the requested/approved internship days.
- **Score Bounds:** All five commission rubric scores and the workplace score (`isYeriPuani`) must fall within `0–100`.

---

## Evaluation & Accepted Workday Formula

`InternshipResultCalculator` computes the intermediate weighted score $P$ from six 0–100 criteria:

| Criterion | Source | Weight |
| :--- | :--- | :---: |
| Project (`projePuani`) | Commission | 15% |
| Layout / Order (`duzenPuani`) | Commission | 5% |
| Presentation (`sunumPuani`) | Commission | 5% |
| Content (`icerikPuani`) | Commission | 15% |
| Interview (`mulakatPuani`) | Commission | 40% |
| Workplace Evaluation (`isYeriPuani`) | `sonlandirma_<id>.txt` | 20% |

$$P = 0.15 P_{\text{project}} + 0.05 P_{\text{design}} + 0.05 P_{\text{presentation}} + 0.15 P_{\text{content}} + 0.40 P_{\text{interview}} + 0.20 P_{\text{workplace}}$$

Accepted workdays are then calculated using the minimum of the actual, requested, and calculated workdays:

$$G_d = \min(\text{actualDays},\; \text{requestedDays},\; \text{calculatedDays})$$

$$G_k = \left\lfloor \frac{P}{100} \cdot G_d \right\rfloor$$

Evaluation scores are persisted to `degerlendirmeler.txt`, while final workday results are persisted to `staj_sonuclari.txt`.

---

## Architecture & OOP Design

- **Singleton Managers:** `InternshipManager`, `MenuManager`, and `SessionManager` use Meyer's Singleton with deleted copy constructors and assignment operators.
- **Inheritance & Polymorphism:**
  - `User` base class extended by `Student` and `CommissionMember`, stored via `std::unique_ptr<User>`.
  - Abstract `Menu` base class implementing the **Template Method** pattern (`OnInit`, `OnShowTitle`, `OnShowContent`, `Show`).
  - Polymorphic `Payload` hierarchy for passing screen context.
- **Mixins & Virtual Inheritance:** `HasListing<ListType, ErrorType>` and `HasApplicationFields` virtually inherit from `Menu` to share listing and form-editing behavior without duplication, backed by `EditableField` descriptors.
- **Type-Safe Payload Navigation (SFINAE):** `MenuManager` uses `std::enable_if_t` with `IHasPayload` / `HasPayload<T>` to enforce payload requirements at compile time.
- **Diagnostic Collection & RAII:** `DiagnosticCollector<T>` paired with `ScopeGuard<T>` and `DiagnosticMacro.h` safely scopes temporary error/warning collectors per request, supporting both batch validation (`TestResult`) and fail-fast exception throwing.
- **Command / Callback Pattern:** `Interaction`, `InteractionGroup`, and `InteractionManager` bind numbered CLI choices to `std::function<void()>` callbacks.
- **Compile-Time (`constexpr`) Utilities:** `QualificationRules.h` (`RoleList`), `Util.h` (ASCII helpers, `DeepCompare`, `IsBlank`), and `Convert` (`ApplicationStatusString.h`, `CodeToString.h`) perform lookups and conversions without runtime heap overhead.
- **Encapsulation & DTOs:** Domain entities (`InternshipApplication`, `InternshipTermination`, `InternshipReview`, `InternshipResult`) restrict construction to `friend class InternshipManager` and expose read-only DTOs to the menu layer.
- **Generic File I/O & Input Parsing:** Template-based `FileHandler` (rule-driven delimiter parsing) and `Menu::GetInputFromUser<T>()` specializations handle `bool`, `std::string`, `Date` (with custom `std::hash<Date>` and Zeller's congruence weekday calculation), and `PhoneNumber`.

---

## Project Structure

```text
internship-management-system/
├── CMakeLists.txt
├── README.md
├── src/
│   ├── main.cpp
│   ├── App/                        # Application entry loop and top-level error boundary
│   ├── DataGetter/                 # Session-gated student lookup and cache
│   ├── Date/                       # Date parsing, arithmetic, Zeller weekday, std::hash<Date>
│   ├── DiagnosticCollector/        # Generic error/warning collector and macros
│   ├── FileHandler/                # Rule-driven template flat-file reader/writer
│   ├── FilePath/                   # Centralized load/save path macros
│   ├── HasPayload/                 # Payload mixin interface and template
│   ├── Interaction/                # CLI menu action item
│   ├── InteractionGroup/           # Numbered prompt group and input loop
│   ├── InteractionManager/         # Named interaction group state machine
│   ├── InternshipApplication/      # Application entity and status enum
│   ├── InternshipManager/          # Core domain manager, DTOs, error/warning codes, converters
│   ├── InternshipResult/           # Final workday result entity
│   ├── InternshipResultCalculator/ # Weighted score and accepted workday calculator
│   ├── InternshipReview/           # Commission evaluation score entity
│   ├── InternshipTermination/      # Termination document entity
│   ├── Menu/                       # Base Menu, helpers (HasListing, HasApplicationFields), and all screens
│   ├── MenuManager/                # Stack-based menu router with SFINAE payload checks
│   ├── Payload/                    # Screen navigation payloads
│   ├── PhoneNumber/                # Turkish phone validation and normalization
│   ├── RoleHandler/                # Major-based qualified engineer title rules
│   ├── ScopeGuard/                 # RAII pointer restoration guard
│   ├── SemesterHandler/            # Lazy-loaded academic semester overlap checks
│   ├── SessionManager/             # Active student/commission session state
│   ├── Types/                      # Strong aliases (InternshipId, StudentId)
│   ├── User/                       # User base class, Student, CommissionMember
│   ├── Util/                       # constexpr ASCII string utilities
│   └── WorkdayCalculator/          # Workday counter with lazy-loaded holiday lookup
└── test_data/                      # Sample text datasets copied alongside the built executable
```

---

## Prerequisites

- **C++17** compatible compiler (GCC, Clang, or MSVC)
- **CMake** 3.15 or higher

---

## Build & Run

```bash
# 1. Clone the repository
git clone <repository-url>
cd internship-management-system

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

> **Optional Save Isolation:** By default, changes are saved back into `test_data/`. To redirect writes to a separate `test_saves/` folder during testing, uncomment `#define USE_DIFFERENT_SAVE_LOCATION` in `src/FilePath/FilePath.h` before building.

---

## Test Data & Sample Credentials

The `test_data/` directory includes sample records covering key validation, termination, and evaluation scenarios:

### Students (`test_data/ogrenciler.txt`)
| Student ID | Name | Department | Completed Semesters | Included Scenario |
| :--- | :--- | :--- | :---: | :--- |
| `123456` | Ali Yilmaz | Bilgisayar Muhendisligi | 4 | Evaluated internship `1001` (20 days, score `79.75`, 15 days accepted) and pending application `1003` (`sonlandirma_1003.txt` included for post-approval testing). |
| `123457` | Ayse Demir | Bilgisayar Muhendisligi | 6 | R&D internship `1002` in `SONLANDIRMA_BEKLIYOR` with `sonlandirma_1002.txt` ready for commission review and grading. |
| `123458` | Mehmet Kaya | Bilgisayar Muhendisligi | 2 | Only 2 completed semesters; new applications are blocked. |
| `123459` | Zeynep Celik | Bilgisayar Muhendisligi | 4 | Returned application `1004` (`BASVURU_IADE` due to missing engineer title), ready to edit and resubmit. |

### Commission Members (`test_data/komisyon.txt`)
| Username | Password | Name |
| :--- | :--- | :--- |
| `komisyon1` | `1234` | Ahmet Yildiz |
| `komisyon2` | `5678` | Selin Arslan |

### Data Files
- `ogrenciler.txt` — Student records (`ogrenciNo;ad;soyad;bolum;tamamlananYariyil`)
- `komisyon.txt` — Commission credentials (`kullaniciAdi;sifre;ad;soyad`)
- `basvurular.txt` — Internship applications stored as blank-line-separated `key=value` blocks
- `sonlandirma_<id>.txt` — External termination records (`sonlandirma_1001.txt`, `sonlandirma_1002.txt`, `sonlandirma_1003.txt`)
- `degerlendirmeler.txt` — Commission evaluation score records (`key=value` blocks)
- `staj_sonuclari.txt` — Final accepted workday results (`key=value` blocks)
- `donemler.txt` — Academic semester date ranges (`startDate;endDate`)
- `resmi_tatiller.txt` — Official public holidays (`GG.AA.YYYY`, one per line)

---

### Author's Note & Credits

[@aliosmansahin](https://github.com/aliosmansahin) - We wrote 7.5k lines of code for this project just because we wanted to, too detailed, it is. But it's ours.<br>

[@YigitMTH](https://github.com/YigitMTH) - 𐂃.

Thank you for reading (and grading us well).
