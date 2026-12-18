# Bus Ticket Reservation System: Dry Run Outputs

Built with `g++ -std=c++11 -Wall -Wextra -pedantic`; compilation completed without warnings. The runs below used separate temporary folders so the existing `users.txt` and `bookings.txt` in the project were not changed. Input was redirected, so typed input is not echoed; prompts and program responses are shown as printed.

## Behaviors covered

- Registration, wallet, payment, seat grid, duplicate seat, passenger cancellation.
- Booking view confirms that a passenger sees their own ticket.
- Password recovery: wrong answer, successful reset, old password rejected, new password accepted.
- Administrator cancels a single booking by ID and refunds the passenger wallet.
- Cancellation within five hours: ticket cancelled with no refund.
- Admin views users and cancels a bus: full fare refunded when more than five hours away.
- Invalid text and out-of-range main-menu choices.

## Course concept coverage

- One-dimensional arrays hold destinations and fares; the 10 by 4 seat map is a two-dimensional array passed to functions.
- `countFreeSeats` uses recursion to count seats.
- `updateSeat(int*)` uses a pointer to mark a seat, and `choiceInput(int&)` uses a reference.
- Functions use arrays; file handling reads and writes users, bookings, and transaction records. The program also uses functions, value parameters, conditions, `switch`, and loops.
- The current roles are passenger and administrator. Wallet deposits are simulated locally; there is no bank or payment service.
- Booking records have no calendar date, so the refund check compares the departure time with the next occurrence of that daily time. Existing three-field user records still load; their recovery word defaults to the saved account name.

## Registration, wallet, payment, seat grid, duplicate seat, passenger cancellation

```text
=============================================================
  Bus Ticket Reservation System
=============================================================

1. Login
2. Register
3. Recover Password
0. Exit
Enter your choice: 
Enter your username (used to log in): Enter your password: Enter your full name: Enter a recovery word (one word you can remember): 
Registration successful. You can now log in with username 'bob'.

=============================================================
  Bus Ticket Reservation System
=============================================================

1. Login
2. Register
3. Recover Password
0. Exit
Enter your choice: 
Enter your username: Enter your password: 
Login successful. Welcome, Bob User.

=============================================================
  Passenger Menu
=============================================================

1. Book Ticket
2. View Bookings
3. Cancel Booking
4. Wallet
0. Logout
Enter your choice: 
Choose a destination:
1. Islamabad
2. Rawalpindi
3. Abbottabad
4. Peshawar
5. Hasan Abdal
Enter your choice: 
Choose bus type:
1. Economy (Rs 1000)
2. Executive (Rs 2000)
3. Business (Rs 3000)
Enter your choice: 
Choose departure:
1. 08:00
2. 13:00
3. 18:00
Enter your choice: 
Bus seating grid (XX means booked):
      A   B   C   D
Row 1  01  02  03  04 
Row 2  05  06  07  08 
Row 3  09  10  11  12 
Row 4  13  14  15  16 
Row 5  17  18  19  20 
Row 6  21  22  23  24 
Row 7  25  26  27  28 
Row 8  29  30  31  32 
Row 9  33  34  35  36 
Row 10  37  38  39  40 
Open seats: 40 / 40
Choose a seat number (1-40): 
Ticket fare: Rs 1250
Wallet balance: Rs 0
Payment failed: your wallet does not have enough funds.
Please add Rs 1250 or more and try again.

=============================================================
  Passenger Menu
=============================================================

1. Book Ticket
2. View Bookings
3. Cancel Booking
4. Wallet
0. Logout
Enter your choice: 
Wallet balance: Rs 0
1. Add funds
0. Back
Enter your choice: 
Amount to add (in rupees): 
Funds added. New wallet balance: Rs 5000

=============================================================
  Passenger Menu
=============================================================

1. Book Ticket
2. View Bookings
3. Cancel Booking
4. Wallet
0. Logout
Enter your choice: 
Choose a destination:
1. Islamabad
2. Rawalpindi
3. Abbottabad
4. Peshawar
5. Hasan Abdal
Enter your choice: 
Choose bus type:
1. Economy (Rs 1000)
2. Executive (Rs 2000)
3. Business (Rs 3000)
Enter your choice: 
Choose departure:
1. 08:00
2. 13:00
3. 18:00
Enter your choice: 
Bus seating grid (XX means booked):
      A   B   C   D
Row 1  01  02  03  04 
Row 2  05  06  07  08 
Row 3  09  10  11  12 
Row 4  13  14  15  16 
Row 5  17  18  19  20 
Row 6  21  22  23  24 
Row 7  25  26  27  28 
Row 8  29  30  31  32 
Row 9  33  34  35  36 
Row 10  37  38  39  40 
Open seats: 40 / 40
Choose a seat number (1-40): 
Ticket fare: Rs 1250
Wallet balance: Rs 5000

Payment successful. Ticket booked.
Booking ID: 1 | Fare: Rs 1250 | New wallet balance: Rs 3750

=============================================================
  Passenger Menu
=============================================================

1. Book Ticket
2. View Bookings
3. Cancel Booking
4. Wallet
0. Logout
Enter your choice: 
Your bookings:
ID  Bus  Destination  Seat  Class  Departure  Fare  Status
1   Bus1  Hasan Abdal  2  Economy  13:00  Rs 1250  Confirmed

=============================================================
  Passenger Menu
=============================================================

1. Book Ticket
2. View Bookings
3. Cancel Booking
4. Wallet
0. Logout
Enter your choice: 
Choose a destination:
1. Islamabad
2. Rawalpindi
3. Abbottabad
4. Peshawar
5. Hasan Abdal
Enter your choice: 
Choose bus type:
1. Economy (Rs 1000)
2. Executive (Rs 2000)
3. Business (Rs 3000)
Enter your choice: 
Choose departure:
1. 08:00
2. 13:00
3. 18:00
Enter your choice: 
Bus seating grid (XX means booked):
      A   B   C   D
Row 1  01  XX  03  04 
Row 2  05  06  07  08 
Row 3  09  10  11  12 
Row 4  13  14  15  16 
Row 5  17  18  19  20 
Row 6  21  22  23  24 
Row 7  25  26  27  28 
Row 8  29  30  31  32 
Row 9  33  34  35  36 
Row 10  37  38  39  40 
Open seats: 39 / 40
Choose a seat number (1-40): 
That seat is already booked for this departure. Please choose another seat.

=============================================================
  Passenger Menu
=============================================================

1. Book Ticket
2. View Bookings
3. Cancel Booking
4. Wallet
0. Logout
Enter your choice: 
Enter booking ID to cancel (0 to go back): Booking 1 cancelled. Rs 1250 refunded to bob.
=============================================================
  Passenger Menu
=============================================================

1. Book Ticket
2. View Bookings
3. Cancel Booking
4. Wallet
0. Logout
Enter your choice: 
Wallet balance: Rs 5000
1. Add funds
0. Back
Enter your choice: =============================================================
  Passenger Menu
=============================================================

1. Book Ticket
2. View Bookings
3. Cancel Booking
4. Wallet
0. Logout
Enter your choice: 
Logging out...

=============================================================
  Bus Ticket Reservation System
=============================================================

1. Login
2. Register
3. Recover Password
0. Exit
Enter your choice: 
Exiting program...
```

## Password recovery: wrong answer, successful reset, old password rejected, new password accepted

```text
=============================================================
  Bus Ticket Reservation System
=============================================================

1. Login
2. Register
3. Recover Password
0. Exit
Enter your choice: 
Enter your username (used to log in): Enter your password: Enter your full name: Enter a recovery word (one word you can remember): 
Registration successful. You can now log in with username 'shahzaib'.

=============================================================
  Bus Ticket Reservation System
=============================================================

1. Login
2. Register
3. Recover Password
0. Exit
Enter your choice: 
Password recovery
Enter your username: Enter your recovery word: 
The recovery word did not match. Your password was not changed.

=============================================================
  Bus Ticket Reservation System
=============================================================

1. Login
2. Register
3. Recover Password
0. Exit
Enter your choice: 
Password recovery
Enter your username: Enter your recovery word: Enter your new password: 
Password updated. You can now log in with your new password.

=============================================================
  Bus Ticket Reservation System
=============================================================

1. Login
2. Register
3. Recover Password
0. Exit
Enter your choice: 
Enter your username: Enter your password: 
Login failed: the username or password was incorrect.

1. Try again
2. Register
3. Recover password
0. Return to main menu
Enter your choice: 
Enter your username: Enter your password: 
Login successful. Welcome, Shahzaib Qureshi.

=============================================================
  Passenger Menu
=============================================================

1. Book Ticket
2. View Bookings
3. Cancel Booking
4. Wallet
0. Logout
Enter your choice: 
Logging out...

=============================================================
  Bus Ticket Reservation System
=============================================================

1. Login
2. Register
3. Recover Password
0. Exit
Enter your choice: 
Exiting program...
```

## Cancellation within five hours: ticket cancelled with no refund

```text
=============================================================
  Bus Ticket Reservation System
=============================================================

1. Login
2. Register
3. Recover Password
0. Exit
Enter your choice: 
Enter your username (used to log in): Enter your password: Enter your full name: Enter a recovery word (one word you can remember): 
Registration successful. You can now log in with username 'bob'.

=============================================================
  Bus Ticket Reservation System
=============================================================

1. Login
2. Register
3. Recover Password
0. Exit
Enter your choice: 
Enter your username: Enter your password: 
Login successful. Welcome, Bob User.

=============================================================
  Passenger Menu
=============================================================

1. Book Ticket
2. View Bookings
3. Cancel Booking
4. Wallet
0. Logout
Enter your choice: 
Wallet balance: Rs 0
1. Add funds
0. Back
Enter your choice: 
Amount to add (in rupees): 
Funds added. New wallet balance: Rs 3000

=============================================================
  Passenger Menu
=============================================================

1. Book Ticket
2. View Bookings
3. Cancel Booking
4. Wallet
0. Logout
Enter your choice: 
Choose a destination:
1. Islamabad
2. Rawalpindi
3. Abbottabad
4. Peshawar
5. Hasan Abdal
Enter your choice: 
Choose bus type:
1. Economy (Rs 1000)
2. Executive (Rs 2000)
3. Business (Rs 3000)
Enter your choice: 
Choose departure:
1. 08:00
2. 13:00
3. 18:00
Enter your choice: 
Bus seating grid (XX means booked):
      A   B   C   D
Row 1  01  02  03  04 
Row 2  05  06  07  08 
Row 3  09  10  11  12 
Row 4  13  14  15  16 
Row 5  17  18  19  20 
Row 6  21  22  23  24 
Row 7  25  26  27  28 
Row 8  29  30  31  32 
Row 9  33  34  35  36 
Row 10  37  38  39  40 
Open seats: 40 / 40
Choose a seat number (1-40): 
Ticket fare: Rs 1250
Wallet balance: Rs 3000

Payment successful. Ticket booked.
Booking ID: 1 | Fare: Rs 1250 | New wallet balance: Rs 1750

=============================================================
  Passenger Menu
=============================================================

1. Book Ticket
2. View Bookings
3. Cancel Booking
4. Wallet
0. Logout
Enter your choice: 
Enter booking ID to cancel (0 to go back): Booking 1 cancelled. Rs 0 refunded to bob (cancellation was less than 5 hours before departure).
=============================================================
  Passenger Menu
=============================================================

1. Book Ticket
2. View Bookings
3. Cancel Booking
4. Wallet
0. Logout
Enter your choice: 
Logging out...

=============================================================
  Bus Ticket Reservation System
=============================================================

1. Login
2. Register
3. Recover Password
0. Exit
Enter your choice: 
Exiting program...
```

## Admin views users and cancels a bus: full fare refunded when more than five hours away

```text
=============================================================
  Bus Ticket Reservation System
=============================================================

1. Login
2. Register
3. Recover Password
0. Exit
Enter your choice: 
Enter your username (used to log in): Enter your password: Enter your full name: Enter a recovery word (one word you can remember): 
Registration successful. You can now log in with username 'bob'.

=============================================================
  Bus Ticket Reservation System
=============================================================

1. Login
2. Register
3. Recover Password
0. Exit
Enter your choice: 
Enter your username: Enter your password: 
Login successful. Welcome, Bob User.

=============================================================
  Passenger Menu
=============================================================

1. Book Ticket
2. View Bookings
3. Cancel Booking
4. Wallet
0. Logout
Enter your choice: 
Wallet balance: Rs 0
1. Add funds
0. Back
Enter your choice: 
Amount to add (in rupees): 
Funds added. New wallet balance: Rs 3000

=============================================================
  Passenger Menu
=============================================================

1. Book Ticket
2. View Bookings
3. Cancel Booking
4. Wallet
0. Logout
Enter your choice: 
Choose a destination:
1. Islamabad
2. Rawalpindi
3. Abbottabad
4. Peshawar
5. Hasan Abdal
Enter your choice: 
Choose bus type:
1. Economy (Rs 1000)
2. Executive (Rs 2000)
3. Business (Rs 3000)
Enter your choice: 
Choose departure:
1. 08:00
2. 13:00
3. 18:00
Enter your choice: 
Bus seating grid (XX means booked):
      A   B   C   D
Row 1  01  02  03  04 
Row 2  05  06  07  08 
Row 3  09  10  11  12 
Row 4  13  14  15  16 
Row 5  17  18  19  20 
Row 6  21  22  23  24 
Row 7  25  26  27  28 
Row 8  29  30  31  32 
Row 9  33  34  35  36 
Row 10  37  38  39  40 
Open seats: 40 / 40
Choose a seat number (1-40): 
Ticket fare: Rs 1250
Wallet balance: Rs 3000

Payment successful. Ticket booked.
Booking ID: 1 | Fare: Rs 1250 | New wallet balance: Rs 1750

=============================================================
  Passenger Menu
=============================================================

1. Book Ticket
2. View Bookings
3. Cancel Booking
4. Wallet
0. Logout
Enter your choice: 
Logging out...

=============================================================
  Bus Ticket Reservation System
=============================================================

1. Login
2. Register
3. Recover Password
0. Exit
Enter your choice: 
Enter your username: Enter your password: 
Login successful. Welcome, Admin.

=============================================================
  Admin Menu
=============================================================

1. View Users
2. Cancel a Booking
3. Cancel a Bus
0. Logout
Enter your choice: 
Name                 Username
--------------------------------
Admin  admin
Bob User  bob

=============================================================
  Admin Menu
=============================================================

1. View Users
2. Cancel a Booking
3. Cancel a Bus
0. Logout
Enter your choice: 
Enter bus number to cancel (Bus1): Booking 1 cancelled. Rs 1250 refunded to bob.
=============================================================
  Admin Menu
=============================================================

1. View Users
2. Cancel a Booking
3. Cancel a Bus
0. Logout
Enter your choice: 
Logging out...

=============================================================
  Bus Ticket Reservation System
=============================================================

1. Login
2. Register
3. Recover Password
0. Exit
Enter your choice: 
Exiting program...
```

## Invalid text and out-of-range main-menu choices

```text
=============================================================
  Bus Ticket Reservation System
=============================================================

1. Login
2. Register
3. Recover Password
0. Exit
Enter your choice: 
Invalid input. Please enter a number.

Enter your choice: 
Invalid choice. Please choose 0 to 3.

=============================================================
  Bus Ticket Reservation System
=============================================================

1. Login
2. Register
3. Recover Password
0. Exit
Enter your choice: 
Exiting program...
```


## Administrator cancels a single ticket by ID

```text
=============================================================
  Bus Ticket Reservation System
=============================================================

1. Login
2. Register
3. Recover Password
0. Exit
Enter your choice: 
Enter your username (used to log in): Enter your password: Enter your full name: Enter a recovery word (one word you can remember): 
Registration successful. You can now log in with username 'bob'.

=============================================================
  Bus Ticket Reservation System
=============================================================

1. Login
2. Register
3. Recover Password
0. Exit
Enter your choice: 
Enter your username: Enter your password: 
Login successful. Welcome, Bob User.

=============================================================
  Passenger Menu
=============================================================

1. Book Ticket
2. View Bookings
3. Cancel Booking
4. Wallet
0. Logout
Enter your choice: 
Wallet balance: Rs 0
1. Add funds
0. Back
Enter your choice: 
Amount to add (in rupees): 
Funds added. New wallet balance: Rs 3000

=============================================================
  Passenger Menu
=============================================================

1. Book Ticket
2. View Bookings
3. Cancel Booking
4. Wallet
0. Logout
Enter your choice: 
Choose a destination:
1. Islamabad
2. Rawalpindi
3. Abbottabad
4. Peshawar
5. Hasan Abdal
Enter your choice: 
Choose bus type:
1. Economy (Rs 1000)
2. Executive (Rs 2000)
3. Business (Rs 3000)
Enter your choice: 
Choose departure:
1. 08:00
2. 13:00
3. 18:00
Enter your choice: 
Bus seating grid (XX means booked):
      A   B   C   D
Row 1  01  02  03  04 
Row 2  05  06  07  08 
Row 3  09  10  11  12 
Row 4  13  14  15  16 
Row 5  17  18  19  20 
Row 6  21  22  23  24 
Row 7  25  26  27  28 
Row 8  29  30  31  32 
Row 9  33  34  35  36 
Row 10  37  38  39  40 
Open seats: 40 / 40
Choose a seat number (1-40): 
Ticket fare: Rs 1250
Wallet balance: Rs 3000

Payment successful. Ticket booked.
Booking ID: 1 | Fare: Rs 1250 | New wallet balance: Rs 1750

=============================================================
  Passenger Menu
=============================================================

1. Book Ticket
2. View Bookings
3. Cancel Booking
4. Wallet
0. Logout
Enter your choice: 
Logging out...

=============================================================
  Bus Ticket Reservation System
=============================================================

1. Login
2. Register
3. Recover Password
0. Exit
Enter your choice: 
Enter your username: Enter your password: 
Login successful. Welcome, Admin.

=============================================================
  Admin Menu
=============================================================

1. View Users
2. Cancel a Booking
3. Cancel a Bus
0. Logout
Enter your choice: 
Enter booking ID to cancel (0 to go back): Booking 1 cancelled. Rs 1250 refunded to bob.
=============================================================
  Admin Menu
=============================================================

1. View Users
2. Cancel a Booking
3. Cancel a Bus
0. Logout
Enter your choice: 
Logging out...

=============================================================
  Bus Ticket Reservation System
=============================================================

1. Login
2. Register
3. Recover Password
0. Exit
Enter your choice: 
Exiting program...
```
