# Indian-Railways-Reservation-System-PSPC-Internal-Project-
This is Indian Railway Reservation System implemented in C language. The project is a simplified version of an Indian Railways booking platform, enabling users to manage, bookings &amp; cancel tickets, &amp;order food on a train. It demonstrates core C programming concepts such as structures, arrays, file handling, functions, and random number generation.
Features

Train Management:

Add new train details: number, name, source, destination, seat availability, and fares.
Modify existing train information.
Display all available trains in a formatted table.

Ticket Booking & Cancellation:

Book tickets for Sleeper, AC, or Seater classes.
Automatic PNR generation and seat assignment.
Cancel tickets using PNR; seat availability is updated automatically.
Display passenger details including age, gender, train info, class, seat number, and fare.

Food Ordering & Delivery:

Passengers can order food using their PNR.
Food menu includes Veg Thali, Non-Veg Thali, Snacks Combo, and Tea/Coffee.
Track delivery status of food orders.
Display all food orders with status, fare, and delivery station.

Data Persistence:

All data (trains, passengers, food orders) is saved to binary files.
Data is loaded automatically when the program starts, ensuring persistent storage.

Technical Highlights:

Uses structs for trains, passengers, and food orders.
Implements dynamic seat allocation and PNR generation.
Demonstrates file I/O operations in C for persistent data.
Menu-driven console interface for user-friendly navigation.
Includes input validation and basic error handling
