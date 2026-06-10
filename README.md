# Bank Management System in C

A console-based bank management application written in **pure C**, featuring
**LSB steganography** that hides every customer's account data inside their own
uploaded BMP photo.

---

## Features

| Area | What it does |
|---|---|
| **Admin panel** | Create / delete accounts, approve or reject loans, generate reports, backup all data |
| **Customer panel** | Deposit, withdraw, transfer money, apply for loans, view full transaction history |
| **LSB Steganography** | Each customer's `Account` struct is hidden bit-by-bit inside their BMP photo — invisible to the eye |
| **Photo store** | Uploaded photos are copied to `accounts/<customer_id>.bmp` automatically |
| **Animated intro** | Spinning ASCII-art donut — press **Enter** to skip |
| **Auto dummy data** | 3 test accounts seeded on first run — no manual setup needed |

---

## Project Structure

```
Bank-management/
├── main.c                  # Entry point, global file pointers, dummy-data seeder
├── declaration.h           # Structs, extern globals, all function prototypes
├── stegno.h                # LSB steganography engine  (lsb_embed / lsb_extract)
├── basic_fun.h             # Utility: remove_newline, clr, end, login
├── logo.h                  # Spinning donut animation
├── gen_fun.h               # All banking operations (CRUD, transactions, loans, reports)
├── core_fun.h              # Admin menu + Customer menu
├── New Bitmap Image.bmp    # Sample BMP for testing steganography
├── .gitignore
├── LICENSE
└── README.md
```

> **Runtime-generated (not in repo):** `Account.bin`, `Transaction.bin`,
> `Loans.bin`, `Bank.bin`, `accounts/`, `backup/`

### Include chain

```
main.c
 ├── core_fun.h
 │    └── gen_fun.h
 │         ├── stegno.h   → declaration.h
 │         └── basic_fun.h → declaration.h (guarded)
 └── logo.h → declaration.h (guarded)
```

---

## Prerequisites

- **Windows** (uses `<conio.h>`, `<windows.h>`, `Sleep()`)
- **GCC / MinGW** — recommended via [Code::Blocks](https://www.codeblocks.org/)
- C99 or later (`-std=c99`)

---

## Compilation

### Option A — Code::Blocks (recommended)

1. Open Code::Blocks → *File → New → Project → Empty project*
2. Add `main.c` to the project (*Project → Add files*)
3. Go to *Project → Build Options → Linker settings* and add `-lm`
4. Press **F9** (Build & Run)

### Option B — Command line (MinGW)

```bash
gcc main.c -o main.exe -lm -std=c99
./main.exe
```

---

## First Run

On the very first launch, dummy data is injected automatically:

```
Sample data loaded (3 accounts, 4 transactions, 1 loan).
```

The spinning donut plays next — press **Enter** to skip straight to the menu.

---

## Default Login Credentials

### Admin

```
Password:  admin123
```

### Test Customer Accounts

| ID | Name | Password | Balance | Type |
|---|---|---|---|---|
| 1001 | Ravi Kumar | `ravi123` | ₹13,000 | Saving |
| 1002 | Priya Sharma | `priya456` | ₹27,000 | Current |
| 1003 | Arjun Singh | `arjun789` | ₹8,500 | Saving |

**Pre-loaded transactions**

| Date | Type | From | To | Amount |
|---|---|---|---|---|
| 01/01/2025 | Deposit | — | 1001 | ₹15,000 |
| 15/02/2025 | Deposit | — | 1002 | ₹25,000 |
| 20/03/2025 | Deposit | — | 1003 | ₹8,500 |
| 10/04/2025 | Transfer | 1001 | 1002 | ₹2,000 |

**Pre-loaded loan** — Account 1001: ₹50,000 @ 8.5% for 12 months — *Approved*

---

## Steganography — How It Works

When creating a new account the user is asked for the path to a BMP photo.
The system then:

```
User supplies:  C:\Users\You\Pictures\photo.bmp
                        ↓
copy_file()  →  accounts\<account_id>.bmp       (original is untouched)
                        ↓
lsb_embed()  →  every bit of the Account struct is written into
                the Least Significant Bit of each pixel byte
                        ↓
acc.image_path  =  "accounts\<account_id>.bmp"  (stored in Account.bin)
```

Each pixel byte changes by at most **±1** — completely invisible.
The hidden data starts with a 4-byte magic marker `BANK` and a 4-byte
length field so it can be verified and extracted at any time with
`lsb_extract()`.

**Minimum image size required:** any BMP larger than roughly 40 × 40 pixels.
The included `New Bitmap Image.bmp` works as a ready-made test image.

---

## Data File Layout

| File | Record size | Contents |
|---|---|---|
| `Account.bin` | 544 bytes | One `Account` struct per record |
| `Transaction.bin` | 48 bytes | One `Transaction` struct per record |
| `Loans.bin` | 28 bytes | One `Loan` struct per record |
| `Bank.bin` | 24 bytes | Single `Bank` stats record |

---

## Known Limitations

- Windows-only (`conio.h`, `Sleep`, `system("cls")`)
- Steganography supports **24-bit uncompressed BMP** only
- No multi-user / network support — single-process, file-backed storage
- Admin password is hardcoded (`admin123`) — change `ADMIN_PASSWORD` in `declaration.h`

---

## License

[MIT](LICENSE)
