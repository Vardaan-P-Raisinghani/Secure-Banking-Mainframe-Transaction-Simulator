# Secure-Banking-Mainframe-Transaction-Simulator

A professional C++ simulation of a secure, multi-tier commercial banking core engine. Designed using modern Object-Oriented Programming (OOP) methodologies and strict SOLID design principles, this system showcases zero-trust architecture, robust input-stream validation, and secure access management routines.

## The Core Idea & Philosophy
Real-world enterprise systems are built around the concept of Zero-Trust. This project applies that exact blueprint to asset management. Instead of exposing financial accounts or customer KYC databases openly, the system completely encapsulates its underlying data structures. Subsystems can only talk to each other through secure adapters, and administrative interactions require validation using profile passwords and 4-digit transaction PIN checkpoints.

---

## Key Features & Subsystems

### 1. Central KYC Registry (`registrationDesk`)
* Acts as a secure database manager handling customer identity states
* Implements a custom 12-digit numeric Aadhaar constraint to prevent multiple registration fraud
* Shields private user identities using a closed encapsulation layout

### 2. Asset Provisioning Ledger (`bankLedger`)
* Serves as a transaction router and centralized processing suite
* Operates as an account factory that enforces minimum deposit controls upon creation
* Orchestrates high-frequency batch processing loops to calculate monthly compound interest and compliance fees simultaneously

### 3. Tiered Asset Portfolios
* **Savings Account:** Enforces target liquidity balances (INR 5,000 baseline) and protects depleted accounts from dropping into negative limits using defensive floor bounds
* **Current Account:** Models business credit lines, offering custom overdraft safety buffers down to a strict negative boundary (INR -50,000)
* **Fixed Deposit Certificate:** Implements a strict timeline lock-in engine, blocking top-up entries and freezing liquidation options completely until maturity constraints clear
* **Jan Dhan Account:** Integrates inclusive, capped baseline limits (INR 50,000 max capacity), automatically freezing incoming credits if user balances cross statutory parameters

---

## Object-Oriented Architecture (The 4 Pillars)

### Encapsulation
Data fields are strictly defended using targeted access controls. Properties across all 4 specific asset accounts are declared entirely under private access fields. They completely block public exposures, giving the bankLedger management authorization only via explicit class friendship grants.

### Abstraction
Exposed workflows interact purely with abstract contracts. The base bankAccount abstract class defines the pure virtual contracts (processMonthEnd, printMonthEndReport, printAccountDetails), hiding intricate calculations entirely away from the console driver loop.

### Inheritance
A clean, hierarchical framework is constructed where individual product classes (savingsAccount, currentAccount, fixedDepositAccount, janDhanAccount) all inherit directly from the generic parent bankAccount class.

### Polymorphism
* **Runtime Polymorphism:** Leveraged within batch operation loops. The engine iterates over a single collection of parent pointers (bankAccount*), yet resolves and executes unique interest/penalty algorithms at runtime via Vtable mapping.
* **Compile-Time Polymorphism:** Demonstrated by overloading the stream insertion operator (operator<<) inside the customer identity layer to gracefully format data outputs natively with system streams.

---

## SOLID Compliance Matrix

* **S - Single Responsibility Principle:** Subsystems maintain isolated execution contexts: asset logic belongs to the accounts, global registries manage identities, and input validation is kept completely separate from the main pipeline.
* **O - Open/Closed Principle:** The core ledger engine relies strictly on abstract base contracts. You can seamlessly scale out the system to support 20 new distinct account classes without having to rewrite or disrupt the central transaction routing modules.
* **L - Liskov Substitution Principle:** All specialized accounts inherit reliably from the parent baseline. They can replace generic bankAccount* pointers dynamically inside application arrays without corrupting processing logic or memory alignment.
* **I - Interface Segregation Principle:** Subclasses are not forced to maintain bloated dependencies. Clean, modular pure virtual declarations ensure that all child categories adhere strictly to traits that accurately reflect their product definitions.
* **D - Dependency Inversion Principle:** The console driver layer (main) is fully decoupled from operational backends. The interface hooks directly into abstract Singleton managers, meaning the terminal layout could be swapped for a GUI or web frontend without altering any underlying financial math.

---

## Applied Design Patterns

* **The Singleton Pattern:** Both registrationDesk and bankLedger leverage thread-safe, local static instances to guarantee complete instantiation isolation. Copy constructors and assignment operators are explicitly marked = delete to eliminate replication threats.
* **The Factory Method Pattern:** Direct creation paths to individual child classes are blocked. Instantiations are routed exclusively through ledger production adapters to enforce threshold compliance rules before allocating memory.

---

## Compilation & Getting Started

This codebase is clean, standard-compliant, and compiles with zero warnings under strict diagnostic flags:

```bash
# Compile using G++ with warning profiles enabled
g++ -Wall -Wextra -Wshadow -std=c++17 main.cpp -o BankingSystem

# Launch the secure core mainframe terminal
./BankingSystem
