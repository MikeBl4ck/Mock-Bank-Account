# Mock-Bank-Account

## **Bank Account Program

Code Project: Console Banking System (User Interface Series)
Created: September 17th, 2024**

## Steps of Program

1. Program Start

2. UI Welcomes User and Prompts for Personal Information

3. User Inputs First Name, Last Name, and Initial Deposit

4. Input Validation Ensures No Crashes Occur From Bad Input

5. Account Object is Created With Provided Information

6. Menu Loop Begins (Deposit, Withdraw, Balance Check, Exit)

7. User Selects a Menu Option

8. Input Validation Prevents Errors

9. Menu Executes Requested Action

10. Account Updates Balance According to User Choice

11. Program Continues Loop Until User Selects “Exit”

12. UI Displays Goodbye Message and Program Ends

## Class Breakdown
### Class: Account

Handles all data related to the user’s bank account.

- Variables

String firstName – Stores the user’s first name.

String lastName – Stores the user’s last name.

double balance – Holds the user’s current bank balance.

- Methods

deposit(amount) – Adds funds to the balance.

withdraw(amount) – Removes funds if enough balance exists.

getBalance() – Returns current balance.

getFullName() – Returns full name as a single string.

### Class: Menu

Handles the menu options and action selection.

- Variables

Account account – The user’s account object passed in for updates.

Scanner input – Reads all menu choices and numeric entries.

- Methods

showMainMenu() – Displays the list of menu options.

handleMenuSelection() – Uses a loop and error handling to process user choices.

handleDeposit() – Prompts the user, validates input, and deposits a value.

handleWithdraw() – Prompts the user, validates input, and withdraws a value.

handleBalance() – Shows current balance.

### Class: UI

Controls user-facing messages and initial setup.

- Variables

Scanner input – Reads user info (first name, last name, deposit).

- Methods

start() – Welcomes user, collects info with validation, creates the Account object, and launches the Menu.

promptString(message) – Ensures safe string input.

promptDouble(message) – Ensures safe numeric input, prevents crashes.

## Variable Breakdown
- (String) firstName

Stores the user’s first name.
Used when creating the account and displaying messages.

- (String) lastName

Stores the user’s last name.
Combined with firstName to form full account identity.

- (double) balance

Stores the user’s total money in their account.
Updated through deposits and withdrawals.

- (Scanner) input

Primary input handler.
Used in UI and Menu for reading all user choices.
Contains error handling to prevent crashes from invalid entries.

- (int) choice

Menu selection variable.
1 = Deposit
2 = Withdraw
3 = View Balance
4 = Exit Program

Validated inside a try-catch to stop program failures.

- (double) amount

Temporary variable used for BOTH deposit and withdrawal input.
Always validated to prevent negative numbers or invalid symbols.

- (boolean) running

Controls the entire menu loop.
true = keep showing menu
false = user has selected Exit

## Error Handling Summary

. Every numeric input (deposit, withdraw, initial deposit, menu choice) is wrapped in try–catch blocks.

. Program WILL NOT crash if user enters:
“abc”, “$50”, “-20”, “five”, empty input, etc.

. Instead, UI prints a friendly message and reprompts the user.