# Design Document

## Bank Account Management System Using Singly Linked Lists

| Item | Value |
|---|---|
| SDLC phase | 2. Design |
| Based on | `docs/SRS.md` v1.0 |
| Version | 1.0 |

---

## 1. Design Overview

The program has **three classes** and a **menu loop** in `main()`:

| Class | Role | Linked list |
|---|---|---|
| `Transaction` | One deposit or withdrawal (node) | Node of the transaction list |
| `Account` | One bank account (node). Owns its own transaction list. | Node of the main list, and head of a transaction list |
| `Bank` | Holds the head of the main list and does every operation | Manages the main list |

Everything is kept in **one source file** (`main.cpp`) to keep the project small.

---

## 2. Class Diagram

```mermaid
classDiagram
    class Transaction {
        +string type
        +double amount
        +double balanceAfter
        +Transaction* next
        +Transaction(type, amount, balanceAfter)
    }

    class Account {
        +int accountNumber
        +string customerName
        +double balance
        +Transaction* transHead
        +Account* next
        +Account(number, name, balance)
        +addTransaction(type, amount)
        +printTransactions()
        +clearTransactions()
    }

    class Bank {
        -Account* head
        +Bank()
        +~Bank()
        +findAccount(number) Account*
        +openAccount()
        +deposit()
        +withdraw()
        +checkBalance()
        +displayStatement()
        +closeAccount()
        +displayAll()
    }

    Bank "1" --> "0..*" Account : head / next
    Account "1" --> "0..*" Transaction : transHead / next
```

Text version (if Mermaid is not shown):

```
+------------------+        +----------------------+        +--------------------+
|      Bank        |        |       Account        |        |    Transaction     |
+------------------+        +----------------------+        +--------------------+
| - head: Account* |------->| accountNumber: int   |------->| type: string       |
+------------------+  1..*  | customerName: string |  0..*  | amount: double     |
| findAccount()    |        | balance: double      |        | balanceAfter: dbl  |
| openAccount()    |        | transHead: Trans*    |        | next: Transaction* |
| deposit()        |        | next: Account*       |        +--------------------+
| withdraw()       |        +----------------------+
| checkBalance()   |        | addTransaction()     |
| displayStatement |        | printTransactions()  |
| closeAccount()   |        | clearTransactions()  |
| displayAll()     |        +----------------------+
+------------------+
```

---

## 3. Data Structure Design

### 3.1 Memory picture

```
Bank.head
   |
   v
+--------------+     +--------------+     +--------------+
| 101 | Ali    | --> | 102 | Sara   | --> | 103 | Omar   | --> nullptr
| bal: 70      |     | bal: 200     |     | bal: 50      |
| transHead    |     | transHead    |     | transHead    |
+------+-------+     +------+-------+     +------+-------+
       |                    |                    |
       v                    v                  nullptr
 +-----------+        +-----------+
 | Deposit   |        | Deposit   |
 | 100 / 150 |        | 50 / 200  |
 +-----+-----+        +-----+-----+
       |                    |
       v                  nullptr
 +-----------+
 | Withdraw  |
 | 80 / 70   |
 +-----+-----+
       |
     nullptr
```

### 3.2 Design decisions

| Decision | Choice | Reason |
|---|---|---|
| Where to insert accounts | At the **end** of the main list | "Display All" shows accounts in the order they were opened. |
| Where to insert transactions | At the **end** of the transaction list | The statement shows history in time order (oldest first). |
| Node type | `class` with public fields and a constructor | Simple to read and explain in the discussion. |
| Search | Linear search by `accountNumber` | Only way to search a singly linked list; O(n). |
| Memory clean-up | `clearTransactions()` on close; `~Bank()` on exit | Satisfies NFR-3 (no memory leaks). |
| Transaction date | Not stored | Optional per specification. |

---

## 4. Algorithms (Pseudocode)

### 4.1 Find account (search) — used by most operations
```
FUNCTION findAccount(number)
    current ← head
    WHILE current ≠ null
        IF current.accountNumber = number THEN
            RETURN current
        current ← current.next
    RETURN null
```

### 4.2 Open account (insert at end of main list) — FR-1
```
PROCEDURE openAccount()
    READ number, name, initialBalance
    IF findAccount(number) ≠ null THEN
        PRINT "Account number already exists"; RETURN
    IF initialBalance < 0 THEN
        PRINT "Initial balance cannot be negative"; RETURN

    newNode ← new Account(number, name, initialBalance)   // transHead = null, next = null

    IF head = null THEN
        head ← newNode
    ELSE
        current ← head
        WHILE current.next ≠ null
            current ← current.next
        current.next ← newNode
    PRINT "Account created successfully"
```

### 4.3 Add transaction (insert at end of transaction list)
```
PROCEDURE Account.addTransaction(type, amount)
    newT ← new Transaction(type, amount, balance)   // balance already updated
    IF transHead = null THEN
        transHead ← newT
    ELSE
        t ← transHead
        WHILE t.next ≠ null
            t ← t.next
        t.next ← newT
```

### 4.4 Deposit — FR-2
```
PROCEDURE deposit()
    READ number
    acc ← findAccount(number)
    IF acc = null THEN PRINT "Account not found"; RETURN
    READ amount
    IF amount ≤ 0 THEN PRINT "Invalid amount"; RETURN
    acc.balance ← acc.balance + amount
    acc.addTransaction("Deposit", amount)
    PRINT "Deposit successful. New balance:", acc.balance
```

### 4.5 Withdraw — FR-3
```
PROCEDURE withdraw()
    READ number
    acc ← findAccount(number)
    IF acc = null THEN PRINT "Account not found"; RETURN
    READ amount
    IF amount ≤ 0 THEN PRINT "Invalid amount"; RETURN
    IF amount > acc.balance THEN PRINT "Insufficient balance"; RETURN
    acc.balance ← acc.balance - amount
    acc.addTransaction("Withdrawal", amount)
    PRINT "Withdrawal successful. New balance:", acc.balance
```

### 4.6 Check balance — FR-4
```
PROCEDURE checkBalance()
    READ number
    acc ← findAccount(number)
    IF acc = null THEN PRINT "Account not found"; RETURN
    PRINT acc.accountNumber, acc.customerName, acc.balance
```

### 4.7 Display statement (traverse transaction list) — FR-5
```
PROCEDURE displayStatement()
    READ number
    acc ← findAccount(number)
    IF acc = null THEN PRINT "Account not found"; RETURN
    PRINT acc.accountNumber, acc.customerName, acc.balance
    IF acc.transHead = null THEN PRINT "No transactions"; RETURN
    t ← acc.transHead
    WHILE t ≠ null
        PRINT t.type, t.amount, t.balanceAfter
        t ← t.next
```

### 4.8 Close account (delete node: first / middle / last) — FR-6
```
PROCEDURE closeAccount()
    READ number
    IF head = null THEN PRINT "No accounts"; RETURN

    // Case 1: first node
    IF head.accountNumber = number THEN
        temp ← head
        head ← head.next
        temp.clearTransactions()
        DELETE temp
        PRINT "Account closed"; RETURN

    // Case 2 and 3: middle or last node
    prev ← head
    current ← head.next
    WHILE current ≠ null AND current.accountNumber ≠ number
        prev ← current
        current ← current.next

    IF current = null THEN PRINT "Account not found"; RETURN

    prev.next ← current.next      // middle: skips the node
                                  // last:   current.next is null, so prev.next becomes null
    current.clearTransactions()
    DELETE current
    PRINT "Account closed"
```

Visual explanation of the three cases:

```
First:   head -> [A] -> [B] -> [C]      =>  head -> [B] -> [C]
Middle:  head -> [A] -> [B] -> [C]      =>  head -> [A] -----> [C]
Last:    head -> [A] -> [B] -> [C]      =>  head -> [A] -> [B] -> null
```

### 4.9 Free a transaction list
```
PROCEDURE Account.clearTransactions()
    WHILE transHead ≠ null
        temp ← transHead
        transHead ← transHead.next
        DELETE temp
```

### 4.10 Display all accounts (traverse main list) — FR-7
```
PROCEDURE displayAll()
    IF head = null THEN PRINT "No accounts found"; RETURN
    current ← head
    WHILE current ≠ null
        PRINT current.accountNumber, current.customerName, current.balance
        current ← current.next
```

### 4.11 Destructor (on exit) — FR-8
```
PROCEDURE ~Bank()
    WHILE head ≠ null
        temp ← head
        head ← head.next
        temp.clearTransactions()
        DELETE temp
```

---

## 5. Menu Flow

```mermaid
flowchart TD
    A([Start]) --> B[Show menu]
    B --> C[/Read choice/]
    C --> D{choice?}
    D -->|1| E1[openAccount]
    D -->|2| E2[deposit]
    D -->|3| E3[withdraw]
    D -->|4| E4[checkBalance]
    D -->|5| E5[displayStatement]
    D -->|6| E6[closeAccount]
    D -->|7| E7[displayAll]
    D -->|8| X[Free memory] --> Z([End])
    D -->|other| ERR[Print 'Invalid choice']
    E1 & E2 & E3 & E4 & E5 & E6 & E7 & ERR --> B
```

Pseudocode:
```
bank ← new Bank
REPEAT
    PRINT menu
    READ choice
    IF input is not a number THEN clear input; choice ← 0
    SWITCH choice
        1: bank.openAccount()
        2: bank.deposit()
        3: bank.withdraw()
        4: bank.checkBalance()
        5: bank.displayStatement()
        6: bank.closeAccount()
        7: bank.displayAll()
        8: PRINT "Goodbye"
        default: PRINT "Invalid choice"
UNTIL choice = 8
// Bank destructor frees all nodes
```

---

## 6. Input Validation Design (NFR-2)

| Input | Rule | On failure |
|---|---|---|
| Menu choice | Integer 1–8 | Clear input (`cin.clear()` + `cin.ignore()`), print "Invalid choice" |
| Account number | Positive integer | "Invalid account number" |
| Customer name | Not empty; read with `getline` so spaces are allowed | "Name cannot be empty" |
| Initial balance | Number ≥ 0 | "Initial balance cannot be negative" |
| Deposit / withdrawal amount | Number > 0 | "Invalid amount" |

A small helper such as `readInt(prompt)` and `readDouble(prompt)` will repeat the prompt until a valid number is typed.

---

## 7. Complexity

| Operation | Time | Reason |
|---|---|---|
| Find account | O(n) | Linear search of the main list |
| Open account | O(n) | Duplicate check + walk to the end |
| Deposit / Withdraw | O(n + t) | Find account + walk to end of its t transactions |
| Check balance | O(n) | Find account |
| Display statement | O(n + t) | Find account + traverse transactions |
| Close account | O(n + t) | Find node + free its transactions |
| Display all | O(n) | Traverse main list |

*n = number of accounts, t = number of transactions in one account.*

---

## 8. Requirements Traceability

| SRS requirement | Design element |
|---|---|
| §3.1 Account node | `Account` class |
| §3.2 Transaction node | `Transaction` class |
| FR-0 Menu | §5 Menu flow |
| FR-1 Open | §4.2 |
| FR-2 Deposit | §4.3, §4.4 |
| FR-3 Withdraw | §4.3, §4.5 |
| FR-4 Balance | §4.6 |
| FR-5 Statement | §4.7 |
| FR-6 Close (first/middle/last) | §4.8, §4.9 |
| FR-7 Display all | §4.10 |
| FR-8 Exit | §4.11 |
| NFR-2 Validation | §6 |
| NFR-3 Memory | §4.9, §4.11 |

---

## 9. Next Phase

**Implementation**: write `main.cpp` following the classes and pseudocode above.
