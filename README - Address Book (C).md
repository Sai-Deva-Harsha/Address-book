# Address Book (C)

A command-line address book written in C that works much like the contacts app on a phone. It lets you save and manage people's names, phone numbers and email IDs, and keeps them between runs in a CSV file.

## Features

- Create a new contact (name, phone number, email)
- Search for a contact
- Edit an existing contact
- Delete a contact
- List all contacts
- Validation of phone numbers and email IDs before saving, to prevent incorrect or spam entries
- Automatic saving to `contacts.csv` when you exit

## C Concepts Used

- Loops (`for`, `while`, `do-while`)
- Conditional statements (`if-else`)
- `switch` cases
- Strings
- Arrays
- Structures
- Functions
- File handling
- Pointers

## Project Structure

| File | Purpose |
| --- | --- |
| `main.c` | Program entry point and the main menu loop |
| `contact.c` | Contact operations: create, search, edit, delete, list, initialize |
| `contact.h` | `Contact` and `AddressBook` structures and function declarations |
| `file.c` / `file.h` | Saving contacts to, and loading them from, `contacts.csv` |
| `populate.c` / `populate.h` | Dummy contact data for testing |
| `contacts.csv` | Created automatically on first save |

## Data Model

Each contact stores:

- Name (up to 49 characters)
- Phone number (up to 19 characters)
- Email (up to 49 characters)

The address book holds up to 100 contacts.

## Build and Run

You need a C compiler such as GCC.

```bash
gcc main.c contact.c file.c populate.c -o addressbook
./addressbook
```

On Windows with MinGW, run `addressbook.exe` instead of `./addressbook`.

## Usage

When the program starts you will see this menu:

```
Address Book Menu:
1. Create contact
2. Search contact
3. Edit contact
4. Delete contact
5. List all contacts
6. Exit
Enter your choice:
```

Type the number of the option you want and press Enter. Choose **6** to save your contacts to `contacts.csv` and exit. Contacts are saved only when you exit through option 6, so avoid closing the terminal window directly.

## File Format

Contacts are stored in `contacts.csv`, one per line, in this format:

```
1,John Doe,1234567890,john@example.com
2,Alice Smith,0987654321,alice@example.com
```

The first column is a serial number, followed by name, phone and email.

## Known Limitations

- Names and emails containing commas will break the CSV format.
- The address book is limited to 100 contacts.
- Non-numeric input at the main menu is not handled.

## Author

Sai Deva Harsha P
