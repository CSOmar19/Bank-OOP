# Bank OOP — Console Banking System

A console banking system written in C++ to practice object-oriented programming.
It handles clients, users, deposits, withdrawals, transfers and a transfer log.

نظام بنكي على الكونسول مكتوب بـ C++ لتدريب الـOOP. بيدير العملاء والمستخدمين والإيداع والسحب والتحويلات وسجل التحويلات.

---

## What the project does

- Login screen for bank users, with a login register that records every login attempt.
- Client management: add, find, update, delete, list, total balances.
- Transactions: deposit, withdraw, transfer between accounts, transfer log.
- User management (system users): add, find, update, delete, list.
- Currency formatting, date utilities, input validation and string helpers.

## OOP concepts used

- **Encapsulation** — every class keeps its data private and exposes getters/setters (`clsPerson`, `clsBankClient`, `clsUser`).
- **Inheritance** — `clsPerson` is the base class; `clsBankClient` and `clsUser` inherit from it.
- **Composition** — screens are built from smaller pieces (`clsScreen` base for the UI, `clsInputValidate` and `clsUtil` used across screens).
- **Abstraction / separation of concerns** — one class per screen (`clsMainScreen`, `clsTransactionsScreen`, `clsManageUsers`, ...) keeps UI apart from data handling.
- **Static members** — the screen base class holds shared screen settings.
- **Reusable utilities** — `clsDate`, `clsString`, `clsUtil` are small self-contained helper classes.

## Project structure

All source files are in the repository root and are referenced directly by `BankOOP.vcxproj`, so do not move them without updating the project file.

| File | Role |
| --- | --- |
| `BankOOP.cpp` | Entry point (`main`), runs the login loop |
| `BankOOP.slnx` / `BankOOP.vcxproj` | Visual Studio solution and project |
| `clsScreen.h` | Base class for all screens |
| `clsPerson.h` | Base person data |
| `clsBankClient.h` / `clsUser.h` | Client and system user models |
| `cls*Screen.h`, `clsAddClient.h`, `clsUpdateClient.h` | Screen classes |
| `clsDate.h`, `clsString.h`, `clsUtil.h`, `clsInputValidate.h` | Helpers |

## How to build and run

1. Open `BankOOP.slnx` in Visual Studio 2022 (17.10 or newer, since it uses the new `.slnx` solution format).
2. Pick `x64` or `x86` and build the `BankOOP` project.
3. Run it from the project directory, so the data files are created next to the executable.

## Data

The program creates its data files at runtime in the working directory (`Clients.txt`, `Users.txt`, `LoginRegister.txt`, `TransfersRecord.txt`). These files are ignored by Git and are **not** part of the repository.

كل الداتا اللي البرنامج بيشتغل عليها بتتكريت وقت التشغيل، وهي داتا تجريبية للتدريب فقط. مفيش أي داتا حقيقية أو بيانات شخصية في الريبو.
