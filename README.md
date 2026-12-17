# Rented Car Records System

**Live demo:** https://rummansaqib.github.io/rented-car-records/  
**Tech:** C++ · File handling

A record-keeping system for a car rental business: manage the fleet, rent cars to customers, process returns with a printed receipt, and search the rental history.

## Features

- Add cars with plate, model, year and daily rate
- Rent a car and get an estimated bill
- Return a car with the real days used; extra days carry a 20% late fee
- Rental history and search by plate or customer
- Records saved in `cars.txt` and `rentals.txt`

## Run it

```bash
g++ -std=c++17 -O2 -o cars src/main.cpp
./cars
```

## Files

- `src/main.cpp` — the C++ program
- `index.html` — browser version

---

Built by **Rumman Saqib** — AI / ML & automation engineer · [rummansaqib.com](https://rummansaqib.com) · [LinkedIn](https://www.linkedin.com/in/rumman-saqib)
