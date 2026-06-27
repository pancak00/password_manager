# Password Manager

A simple command-line password manager written in C++. It allows you to save, view, and delete passwords for different sites. Passwords are stored locally in a plain text file.

## Features

- Add a password for a site
- View all saved passwords
- Delete a password by site name

## Requirements

- A C++ compiler (g++ recommended)

## Build

```bash
g++ password_manager.cpp -o passwordmanager
```

## Usage

```bash
./passwordmanager
```

You will be presented with a menu:

```
---- Password Manager 1.0 ----
1 - Add new password
2 - View saved passwords
3 - Delete a password
4 - Exit
```

## Notes

- Passwords are stored in plain text in a file called `passwords.txt` in the same directory as the executable. This is not secure and should not be used for sensitive or real passwords.
