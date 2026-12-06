# 📇 Address Book (C)

A command-line address book written in C, much like the contacts app on a phone.

## How it works

- Run the program and a simple menu appears: type a number to create, search, edit, delete or list contacts.
- Each contact stores a name, a phone number and an email ID.
- Phone numbers and emails are validated before saving, so wrong or spam entries are rejected.
- While running, contacts are held in memory using an array of structures.
- When you choose Exit, they are saved to a CSV file and loaded back next time.

## Concepts used

Loops, switch cases, strings, arrays, structures, pointers, functions and file handling.

## Run it

    gcc main.c contact.c file.c populate.c -o addressbook
    ./addressbook
