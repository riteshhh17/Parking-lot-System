# Parking Lot Management System

A simple **Parking Lot Management System** built using C++ and Object-Oriented Programming (OOP) concepts.

## Features
- Supports Bikes, Cars, and Trucks.
- Allocates parking slots based on vehicle size.
- Generates unique parking tickets.
- Tracks available and occupied slots.
- Prevents duplicate vehicle parking.
- Calculates parking fees based on vehicle type and duration.
- Handles invalid tickets and full parking lots.

## OOP Concepts Used
- **Inheritance** – Bike, Car, and Truck inherit from Vehicle.
- **Abstraction** – Abstract Vehicle class.
- **Encapsulation** – Private data members.
- **Polymorphism** – Virtual functions and base-class pointers.

## Technologies
- C++
- STL (`vector`, `unordered_map`, `unordered_set`)
- Smart Pointers (`unique_ptr`)

## Run Locally

Compile:

```bash
g++ -std=c++17 main.cpp -o parking
```

Run:

```bash
./parking
```

## Project Purpose

Built to practice C++ fundamentals, OOP principles, and basic Low-Level Design (LLD) through a real-world parking management problem.
