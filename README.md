# DSA-Project-Airline-Reservation-System-
# SkyLine- Airline Reservation System (C++)

## Description
SkyLine is a CLI-based Airline Reservation System developed in C++ using core Data Structures and Algorithms (DSA).
It simulates real-world airline operations with two main roles: **Admin** and **Passenger**, each with dedicated functionalities.

## Objectives
* Apply DSA concepts in a real-world scenario
* Strengthen Object-Oriented Programming (OOP) skills
* Implement file handling for data persistence
* Build a structured, menu-driven system

## Features

### User System
* Role-based login (Admin / Passenger)
* User registration with basic authentication
* 
### Admin Functionalities
* Add, update, and delete flight records
* Manage flight details:
  * Flight ID
  * Destination
  * Date & Time
  * Price
  * Seat Capacity
  * Status (On-Time / Delayed / Cancelled)
* Manage promo codes
* Create and manage travel packages
* View passenger records and booking history

### Passenger Functionalities
* Search flights (by destination, date, price)
* View sorted results using efficient algorithms
* Book flights with seat selection
* Apply promo codes
* View travel packages

### Booking System
* Enter personal details
* Seat selection
* Payment system
* Booking confirmation

###  Cancellation & Refund
* Cancel booking using Booking ID
* Refund amount
* Seat availability updated dynamically

###  Promo Code System
* Discount based on booking history:
  * 20% (5–10 bookings)
  * 35% (10+ bookings)

### Travel Packages
* Holiday Package → Flights + Meals + Entertainment
* Business Package → Flights + Wi-Fi + Lounge Access

### Flight Status Tracking
* Check status using Flight ID
* Status types:
  * On-Time
  * Delayed
  * Cancelled


##  Data Structures Used
* **Linked Lists** → Flight, promo codes, bookings & passenger records
* **Stacks** → Tracking status and notification system
* **2D Dynamic Array (Matrix)** → Represents seats
* **Merge Sort** → Sort flights
* **Binary Search Tree: Travel packages

## Technologies
* Language: **C++**
* Interface: **Command Line Interface (CLI)**
* Concepts: DSA + OOP + File Handling


