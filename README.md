# DS Ferries

A console booking system for ferry routes to 13 Dodecanese islands, written in C.
First-year project for the C Programming course, Department of Digital Systems, University of Piraeus (January 2026).

## What it does

**Administrator**
- Register new clients (name, age, card, student status, username, password)
- Change a client's password

**Client**
- Log in (three attempts)
- View the 13 routes and their fares
- Book a one-way or return trip: deck, airline seat or cabin, optional car
- Return leg at 75% of the outbound fare, 50% discount for university students
- Get a unique trip ID for every booking
- Pay pending bookings and list confirmed trips

## Structure

```
main.c          menus and program flow
user/user.c/.h  clients: registration, login, passwords, payment
trip/trip.c/.h  routes, dates, booking, trip IDs
documentation.pdf  user manual (in Greek)
```

## Build and run

```bash
gcc main.c user/user.c trip/trip.c -o ds_ferries
./ds_ferries
```

The interface text is in Greek. The demo administrator login is `admin` / `admin123`.

## Known limitations

This is a first-year assignment, kept as it was submitted. Things I would change in a real system:

- Passwords are stored in plain text and the admin login is hard-coded. A real system would hash passwords (for example with Argon2 or bcrypt) and keep credentials out of the source.
- Card numbers are stored in memory as plain text. Real payments belong with a payment provider, never in the app's own data.
- Input is read with `scanf("%s")` into fixed-size buffers, so very long input can overflow them. Bounded reads such as `fgets` with length checks would fix this.
- Data lives only in memory and is lost when the program exits.

## Author

Athanasios Raftis, [athanasiosraftis-commits.github.io](https://athanasiosraftis-commits.github.io)
