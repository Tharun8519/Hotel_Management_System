# Bill and booking test cases

Bill = nights x price per night. Use "Rs." in the console: the rupee sign often shows as ? in a Windows terminal.

| Case | Expected |
|---|---|
| Room 101 (Standard), 3 nights | 3 x 1,800 = Rs. 5,400 |
| Room 110 (Deluxe), 1 night | 1 x 2,600 = Rs. 2,600 |
| Room 207 (Suite), 4 nights | 4 x 4,200 = Rs. 16,800 |
| Room 104 (Standard), 30 nights | 30 x 1,800 = Rs. 54,000 |
| Room 203 (Deluxe), 0 nights | refused when booking: nights must be at least 1 |
| Room 204 (Deluxe), -2 nights | refused when booking |
| Room 103 (already booked) | refused: the room is booked until check-out |
| Room 305 | refused: no such room |

If you add taxes or discounts, show each one as a separate line on the bill and add test cases for them.
