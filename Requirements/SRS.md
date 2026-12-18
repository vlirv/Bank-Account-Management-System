# Software Requirements Specification (SRS)

## Bank Account Management System Using Singly Linked Lists

| Item | Value |
|---|---|
| Course | Data Structures and Algorithms (Mini Project) |
| Department | Software Engineering |
| Lecturer | Salem Elsadek Elferjani |
| Language | C++ |
| Project type | Individual practical project |
| SDLC phase | 1. Requirements analysis |
| Version | 1.0 |

---

## 1. Introduction

### 1.1 Purpose
This document describes what the Bank Account Management System must do. It is the first step of the project's SDLC. The design, code and tests that follow are checked against it.

### 1.2 Scope
The system is a small, console-based (text menu) C++ program. It manages bank accounts in memory using **two hand-written singly linked lists**:

1. A **main list** of bank accounts.
2. One **transaction list per account**, which stores that account's history.

The program has no graphical interface, no database and no file storage. All data is lost when the program exits.

### 1.3 Definitions

| Term | Meaning |
|---|---|
| Node | A dynamically created object that holds data and a `next` pointer to the following node. |
| Singly linked list (SLL) | A chain of nodes in which each node points only to the next one. The last node points to `nullptr`. |
| Head | Pointer to the first node of a list. |
| Account node | A node in the main list that represents one bank account. |
| Transaction node | A node in an account's transaction list that represents one deposit or withdrawal. |
| Traversal | Visiting each node from the head until `nullptr`. |

### 1.4 References
- *Bank Account Management System Using Singly Linked Lists*, mini project specification, DSA course.

---

## 2. Overall Description

### 2.1 Product Perspective
A standalone, single-user program that runs in a terminal. A menu is shown and the user picks operations until they choose **Exit**.

### 2.2 Product Functions (summary)
1. Open a new account
2. Deposit money
3. Withdraw money
4. Check account balance
5. Display account statement
6. Close an account
7. Display all accounts
8. Exit

### 2.3 Users
| User | Description |
|---|---|
| Operator (bank clerk / student) | One person who types menu choices and data at the keyboard. No login is needed. |

### 2.4 Operating Environment
- Any OS with a standard C++ compiler (g++, clang++ or MSVC), C++11 or later.
- Text console for input and output.

### 2.5 Design and Implementation Constraints
These come directly from the project specification and are **mandatory**:

| ID | Constraint |
|---|---|
| C-1 | Both linked lists must be implemented **manually** with node classes/structs and `next` pointers. |
| C-2 | Built-in containers or arrays (`[]`, `std::list`, `std::vector`, etc.) must **not** be used to store accounts. |
| C-3 | Built-in containers or arrays must **not** be used to store transactions. |
| C-4 | Each account must have its **own separate** transaction list. |
| C-5 | Insertion, search, traversal and deletion must be written by the student. |
| C-6 | Ordinary variables, functions, classes and basic C++ features are allowed. |
| C-7 | The program must be **menu-driven** and loop until the user chooses Exit. |
| C-8 | No GUI and no database are required. |

### 2.6 Assumptions
- Account numbers are positive integers.
- Amounts are entered as decimal numbers (`double`).
- Transaction dates are **optional**. This project will not record them, to keep it simple.
- The initial balance at account opening is not recorded as a transaction. (It can be recorded as a first "Deposit" if preferred; see FR-1.4.)

---

## 3. Data Requirements

### 3.1 Main Linked List – Account Node

| Attribute | Type (suggested) | Description |
|---|---|---|
| `accountNumber` | `int` | Unique account identifier |
| `customerName` | `string` | Account holder's name |
| `balance` | `double` | Current balance |
| `transHead` | `Transaction*` | Pointer to the first transaction node of this account |
| `next` | `Account*` | Pointer to the next account node |

### 3.2 Transaction Linked List – Transaction Node

| Attribute | Type (suggested) | Description |
|---|---|---|
| `type` | `string` | `"Deposit"` or `"Withdrawal"` |
| `amount` | `double` | Transaction amount |
| `balanceAfter` | `double` | Account balance after this transaction |
| `date` | `string` | *Optional*, not used in this version |
| `next` | `Transaction*` | Pointer to the next transaction node |

### 3.3 Structure Diagram

```
accountsHead
    |
    v
+-----------+     +-----------+     +-----------+
| Acc 101   | --> | Acc 102   | --> | Acc 103   | --> nullptr
| transHead |     | transHead |     | transHead |
+-----+-----+     +-----+-----+     +-----+-----+
      |                 |                 |
      v                 v               nullptr
 [Dep 50] -> [Wd 20] -> nullptr
                   [Dep 100] -> nullptr
```

---

## 4. Functional Requirements

### FR-0 Main Menu
| ID | Requirement |
|---|---|
| FR-0.1 | The system shall display this menu:<br>`1. Open a New Account`<br>`2. Deposit Money`<br>`3. Withdraw Money`<br>`4. Check Account Balance`<br>`5. Display Account Statement`<br>`6. Close a Bank Account`<br>`7. Display All Accounts`<br>`8. Exit` |
| FR-0.2 | The system shall repeat the menu after each operation until option 8 is chosen. |
| FR-0.3 | The system shall show an error message for a choice outside 1–8 and display the menu again. |

### FR-1 Open a New Account
| ID | Requirement |
|---|---|
| FR-1.1 | The system shall ask for account number, customer name and initial balance. |
| FR-1.2 | The system shall reject an account number that already exists in the main list. |
| FR-1.3 | The system shall reject a negative initial balance. |
| FR-1.4 | The system shall create a new account node with an empty transaction list (`transHead = nullptr`) and insert it into the main list (at the end). |
| FR-1.5 | The system shall confirm that the account was created. |

### FR-2 Deposit Money
| ID | Requirement |
|---|---|
| FR-2.1 | The system shall ask for an account number and search the main list for it. |
| FR-2.2 | If the account is not found, the system shall show "Account not found". |
| FR-2.3 | The system shall ask for the deposit amount and reject amounts ≤ 0. |
| FR-2.4 | The system shall add the amount to the balance. |
| FR-2.5 | The system shall insert a transaction node (`Deposit`, amount, new balance) at the end of that account's transaction list. |

### FR-3 Withdraw Money
| ID | Requirement |
|---|---|
| FR-3.1 | The system shall ask for an account number and search for it (show "Account not found" if missing). |
| FR-3.2 | The system shall ask for the amount and reject amounts ≤ 0. |
| FR-3.3 | If the amount is greater than the balance, the system shall show "Insufficient balance" and change nothing. |
| FR-3.4 | Otherwise, the system shall subtract the amount from the balance. |
| FR-3.5 | The system shall insert a transaction node (`Withdrawal`, amount, new balance) at the end of the account's transaction list. |

### FR-4 Check Account Balance
| ID | Requirement |
|---|---|
| FR-4.1 | The system shall search for an account by account number. |
| FR-4.2 | The system shall display the account number, customer name and current balance, or "Account not found". |

### FR-5 Display Account Statement
| ID | Requirement |
|---|---|
| FR-5.1 | The system shall search for an account by account number. |
| FR-5.2 | The system shall display the account information (number, name, balance). |
| FR-5.3 | The system shall traverse the account's transaction list and display, for each transaction: type, amount and balance after the transaction. |
| FR-5.4 | If the transaction list is empty, the system shall show "No transactions". |

### FR-6 Close a Bank Account
| ID | Requirement |
|---|---|
| FR-6.1 | The system shall ask for an account number and search for it (show "Account not found" if missing). |
| FR-6.2 | The system shall delete the node correctly when it is the **first** node (move `head` to `head->next`). |
| FR-6.3 | The system shall delete the node correctly when it is a **middle** node (link the previous node to the next node). |
| FR-6.4 | The system shall delete the node correctly when it is the **last** node (set the previous node's `next` to `nullptr`). |
| FR-6.5 | Before deleting the account node, the system shall delete all of its transaction nodes to free memory. |
| FR-6.6 | The system shall confirm that the account was closed. |

### FR-7 Display All Accounts
| ID | Requirement |
|---|---|
| FR-7.1 | The system shall traverse the main list from head to end and display each account's number, name and balance. |
| FR-7.2 | If the list is empty, the system shall show "No accounts found". |

### FR-8 Exit
| ID | Requirement |
|---|---|
| FR-8.1 | The system shall free all account and transaction nodes, then end the program. |

---

## 5. Non-Functional Requirements

| ID | Category | Requirement |
|---|---|---|
| NFR-1 | Usability | Prompts and messages shall be clear and in plain English. |
| NFR-2 | Reliability | Invalid input (letters where a number is expected, negative amounts) shall not crash the program. |
| NFR-3 | Memory | Every node created with `new` shall be released with `delete` when it is removed or when the program exits. |
| NFR-4 | Maintainability | Code shall be split into classes/functions (for example `Transaction`, `Account`, `Bank`) with meaningful names and short comments. |
| NFR-5 | Performance | Search, insert and delete are linear time, O(n). This is acceptable for the small number of accounts expected. |
| NFR-6 | Portability | The code shall compile with a standard C++ compiler without extra libraries. |

---

## 6. Acceptance Test Cases (from the specification)

| TC | Name | Steps | Expected Result |
|---|---|---|---|
| TC-1 | Account creation | Create three accounts (e.g. 101, 102, 103). Choose "Display All Accounts". | All three accounts are listed in order. |
| TC-2 | Deposit and withdrawal | On account 101: deposit 100, then withdraw 30. Check balance. | Balance updates correctly; two transaction nodes are added. |
| TC-3 | Transaction history | Make several deposits and withdrawals on one account. Display its statement. | Every transaction is shown in order with type, amount and balance after. |
| TC-4a | Delete first node | Close account 101 (first). Display all. | 102 and 103 remain and are accessible. |
| TC-4b | Delete middle node | With 3+ accounts, close a middle one. Display all. | Remaining accounts are linked correctly. |
| TC-4c | Delete last node | Close the last account. Display all. | Remaining accounts are still listed. |
| TC-5 | Insufficient balance | Withdraw more than the balance. | "Insufficient balance"; balance unchanged; no transaction added. |
| TC-6 | Duplicate account | Open an account with an existing number. | Rejected with an error message. |
| TC-7 | Account not found | Deposit to a non-existent account number. | "Account not found". |

---

## 7. Project Deliverables

1. **C++ source code**: a complete, working program with classes, functions and both linked lists written by hand.
2. **PowerPoint presentation**: introduction and objectives, SLL structure, accounts list, transaction list, explanation of operations, screenshots.
3. **Printed report**: title and introduction, objectives and design, linked list implementation, banking operations, test cases and results, screenshots and conclusion.

---

## 8. Requirements Traceability (to the marking scheme)

| Marking criterion | Marks | Covered by |
|---|---|---|
| Main SLL for accounts | 2 | §3.1, FR-1, FR-7, C-1, C-2 |
| Transaction history SLL | 2 | §3.2, FR-2.5, FR-3.5, FR-5, C-3, C-4 |
| Banking operations (Open, Deposit, Withdraw, Balance, Close) | 2 | FR-1 to FR-4, FR-6 |
| Deletion cases (first, middle, last) | 1 | FR-6.2 to FR-6.4, TC-4a to TC-4c |
| Testing, validation, correctness | 1 | §6, NFR-2 |
| Presentation and report | 1 | §7 |
| Discussion and understanding | 1 | Whole project |
| **Total** | **10** | |

---

## 9. Next SDLC Phases

1. **Requirements (this document)**
2. **Design**: class diagram (`Transaction`, `Account`, `Bank`), pseudocode for insert, search and delete, menu flowchart.
3. **Implementation**: C++ code.
4. **Testing**: run TC-1 to TC-7 and record the results with screenshots.
5. **Deployment and documentation**: report and presentation.
